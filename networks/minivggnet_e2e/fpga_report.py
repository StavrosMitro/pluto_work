#!/usr/bin/env python3
"""FPGA flavor report (build only, nothing was run on the board): images, code comparison, timeout estimate, board eligibility.
  python3 fpga_report.py   -> FPGA_BUILD.md
Inputs: build/bin/fpga_images.txt, build/measured/code_compare_<net>.json, selection.json, build/logs/<net>.log (Spike)."""
import json, re, math
from pathlib import Path

HERE = Path(__file__).resolve().parent
sel = json.loads((HERE / 'selection.json').read_text())
MHZ = 50.0           # board clock: tools/fpga measurements_total.csv, cycles / milliseconds = 50 000
CALLS = {'bn1,bn2.fwd': 2, 'bn3,bn4.fwd': 2, 'bn1,bn2.bwd': 2, 'bn3,bn4.bwd': 2}   # one measured kernel call per layer, the net has two layers
SLOTOPS = None
imgs = {}
for l in (HERE / 'build/bin/fpga_images.txt').read_text().splitlines():
    m = re.match(r'IMAGE (\S+): (\d+) bytes, image end (0x[0-9A-F]+) .* md5 (\w+)', l)
    if m:
        imgs[m.group(1)] = (int(m.group(2)), m.group(3), m.group(4))


def spike(net):
    f = HERE / 'build/logs' / f'{net}.log'
    ops = []
    for l in f.read_text(errors='replace').splitlines():
        m = re.match(r'E2E_OP \d+ (\S.*) (\d) (\d+)$', l)
        if m:
            ops.append((m.group(1), int(m.group(2)), int(m.group(3))))
    return ops


src = (HERE / "report.py").read_text().split("def parse(")[0]
ns = {}
exec(compile(src, "report_head", "exec"), {"__file__": str(HERE / "report.py"), "__name__": "rep"}, ns)
OPS = ns["OPS"]
slotops = {n for v in OPS.values() for n in v}

md = ['# FPGA flavor of the end-to-end MiniVGGNet: build, code comparison, timeout (nothing was run on the board)', '',
      'Build: `FLAVORS=fpga ./build.sh <net>` -> `build/bin/e2e_<net>_fpga.{elf,fpga.bin}`. Kernels are compiled with the flags of their '
      'measured builds (`-O3 -fno-fast-math -ffp-contract=off`, `-march=rv64imafc_zve64f`, plus `-fno-unroll-loops` for dense_sources, BN and pooling, '
      '`-fno-math-errno` for BN); the network sources (main, timing) with the flags of `tools/fpga/build_fpga.sh`. '
      'Checks in `build.sh`: no double-precision instruction, no int64<->float conversion, image end < `0x4E000000`, every NOBITS section inside '
      '`[__bss_start, timer)` (cleared by `main()` with vector stores), `.bin` ends at `__bss_start`. '
      'Done flag `0x5FFFF020 = 0x600DF00D` is written at the end of `main()` (also when a comparison failed: the console says PASS/FAIL).', '',
      '## Images', '', '| net | .fpga.bin | image end | margin to 0x4E000000 | md5 |', '|---|---|---|---|---|']
for net, (size, end, md5) in imgs.items():
    margin = (0x4E000000 - int(end, 16)) / 2**20
    md.append(f'| {net} | {size/2**20:.2f} MiB | {end} | {margin:.1f} MiB | {md5} |')
md += ['', 'The `.bin` embeds 9 MB of host reference (`ref.bin`) next to the 1.2 MB of images: deploy in 16 MB chunks as `networks/pluto_unroll_flow/minivggnet/board.py` does.', '',
       '## Code comparison with the measured ELF (normalized, `compare_code.py`)', '',
       'IDENTICAL = same instruction sequence after normalizing addresses, branch targets and auipc/%lo pairs. DIFFERENT (n) = n instructions differ; '
       'no measured ELF = the image of the measurement is not on this machine or on coroni (searched `~/pluto_work_runs`).', '',
       '| slot | ' + ' | '.join(imgs) + ' |', '|---|' + '---|' * len(imgs)]
cmp_ = {n: {r['slot']: r for r in json.loads((HERE / f'build/measured/code_compare_{n}.json').read_text())} for n in imgs if (HERE / f'build/measured/code_compare_{n}.json').exists()}
slots = list(next(iter(sel.values())))
for s in slots:
    row = []
    for n in imgs:
        r = cmp_.get(n, {}).get(s, {})
        st = r.get('status', '')
        row.append('IDENTICAL' if st == 'IDENTICAL' else st.replace('measured ELF has no comparable function', 'no comparable function').replace('no measured ELF found', 'no ELF') if st else '-')
    md.append(f'| {s} | ' + ' | '.join(row) + ' |')
tot = {n: sum(1 for r in cmp_.get(n, {}).values() if r.get('status') == 'IDENTICAL') for n in imgs}
md.append('| **identical** | ' + ' | '.join(f'**{tot[n]}/28**' for n in imgs) + ' |')
md += ['', 'Differences found, with the reason as far as it is known:',
       '- `conv1_1.fwd` / `conv2_1.fwd` (dense_sources 39, 57, ...): 1 instruction resp. a different stack frame. The harness arrays `input`/`D` became pointers to the network tensors, so the compiler addresses neighbouring data (`bias`) from a different base symbol.',
       '- pooling `simple.c` and `pool2.fwd`: the measured harness compiled the kernel in the translation unit of its timed `kernel()` wrapper (operators/maxpool_*/prepare_fpga.py); including it the same way matched worse for the unrolled `pool1.fwd` (identical as a separate unit) and did not change the `simple` ones, so the exact flag/TU recipe of those images is not reproduced yet.',
       '- No comparable image: tilemind (conv1_1/conv2_1 dIn/dW, conv2_1 fwd NHWC), dense N=32 legacy twins (2009...), softmax, BN training bn1/bn2 and the NCHW-backward BN of bn1..bn4: the ELF of their measurement is not in `~/pluto_work_runs` or has no function of that size.', '']
md += ['## Timeout estimate for the board', '',
       f'Board clock {MHZ:.0f} MHz. kernels = sum of the isolated board cycles of the selected slots (bn1,bn2 and bn3,bn4: ×2, one measured call per layer); '
       'glue = Spike instructions of the glue ops (ReLU, dropout apply, bias gradients, copies in/out of kernel globals) taken as 1x..3x cycles; '
       'init+prep = Spike instructions of `init` (He init, hash) and `prep` (weight packing, masks) at 1x..3x. Stand-ins have no board measurement and are listed apart.', '',
       '| net | kernels (M cycles) | glue (M) | init+prep (M) | stand-ins | total low (s) | total high (s) | **suggested board timeout** |', '|---|---|---|---|---|---|---|---|']
elig = {}
for net, e in sel.items():
    kern = sum(v.get('cycles', 0) * CALLS.get(s, 1) for s, v in e.items() if 'cycles' in v)
    ops = spike(net)
    glue = sum(c for n, p, c in ops if p < 2 and n not in slotops and 'standin' not in n)
    pre = sum(c for n, p, c in ops if p == 2)
    sin = [s for s, v in e.items() if v.get('standin')]
    lo = (kern + glue + pre) / (MHZ * 1e6)
    hi = (kern + 3 * glue + 3 * pre) / (MHZ * 1e6)
    bn_bwd_standin = any(s.startswith('bn') and s.endswith('.bwd') for s in sin)
    elig[net] = (not bn_bwd_standin, sin)
    to = math.ceil(2 * hi / 10) * 10
    md.append(f"| {net} | {kern/1e6:.0f} | {glue/1e6:.1f} | {pre/1e6:.1f} | {', '.join(sin)} | {lo:.1f} | {hi:.1f} | {to} s{' (+ the TIMEOUT stand-in, unbounded)' if bn_bwd_standin else ''} |")
md += ['', 'The suggested timeout is twice the high estimate rounded up to 10 s. The board timeout so far was 10 s for single kernels (`timeout origin: GPIO reset release`): it has to be raised.', '',
       '## Which networks can go to the board', '',
       '| net | can go to the board? | why |', '|---|---|---|']
for net, (ok, sin) in elig.items():
    if ok:
        md.append(f'| {net} | **yes, after** the fc2 dIn stand-in is checked alone | all kernels completed on the board of this bitstream (`board` column of RESULTS.md); fc2 dIn is a plain RVV loop with no board measurement (plan §10: run it alone first). The numerical-FAIL kernels are known (RESULTS.md notes) |')
    else:
        md.append(f'| {net} | **no** | the BN NHWC backward stand-in is the simple kernel that TIMED OUT on the board (register sweep, both bitstreams): it needs the new BN NHWC (G1) first |')
(HERE / 'FPGA_BUILD.md').write_text('\n'.join(md) + '\n')
print('FPGA_BUILD.md written')
