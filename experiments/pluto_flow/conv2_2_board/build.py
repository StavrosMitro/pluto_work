#!/usr/bin/env python3
"""Build the conv2_2 pluto_flow kernels for the board (and a Spike sample). Runs on coroni, Python 3.6.

    python3 build.py --src SRC --out OUT [--layer conv2_2|conv2_1|conv1_2|conv1_1] [--jobs 15] [--stage expected|fpga|spike|all] [--sample 0.03]

SRC is a copy of conv/pluto_flow/minivggnet/<layer> (default conv2_2; conv2_1 added 2026-12-04, conv1_2 and conv1_1
(no dInput cells) on 2026-12-05 with the same flags, harness and rules, only the channel counts and the image size differ). One binary per kernel (variant); the same binary runs on
every bitstream of its maximal_vlens. Board binaries use HOST_EXPECTED and DATASETS=1: the dataset-0 reference
is made ONCE per cell on Spike (DUMP_EXPECTED, same ISA and the same reference flags as the cell README), and is
linked as a blob. Timed scope and kernels are unchanged.

Flags follow the previous board measurements (measurement_suite/prepare.py): -O3 -fno-fast-math
-ffp-contract=off, rv64imafc_zve64f / lp64 for the FPGA, rv64gcv / lp64d for Spike, plus -fcommon (the kernel and
the scalar reference share the arrays, as in the cell README) and -fno-unroll-loops (unrolls are explicit in the
sources). The scalar reference object uses -ffp-contract=fast, as documented per cell.
"""
import argparse, csv, gzip, hashlib, json, os, random, re, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ARA = Path.home() / 'ara_alnet/install'
CC = ARA / 'riscv-llvm/bin/clang'
OBJCOPY = ARA / 'riscv-llvm/bin/llvm-objcopy'
NM = ARA / 'riscv-llvm/bin/llvm-nm'
SPIKE = ARA / 'riscv-isa-sim/bin/spike'
FPGA_RT = Path.home() / 'pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113/runtime'
SPIKE_RT = Path.home() / 'pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime'
TAG = {512: 'L4_V512', 1024: 'L2_V1024', 2048: 'L4_V2048', 4096: 'L2_V4096'}

# layer -> (input channels C, output channels K, output height = width H); batch 32, 3 x 3 kernel in all
LAYERS = {'conv2_2': (64, 64, 16), 'conv2_1': (32, 64, 16), 'conv1_2': (32, 32, 32), 'conv1_1': (3, 32, 32)}


def cell_table(C, K, H):
    """cell -> scalar-reference renames (from each cell README, the same in all layers) and output size in bytes"""
    out, din, dw = 32 * K * H * H * 4, 32 * C * H * H * 4, K * C * 3 * 3 * 4
    return {
        'fwd/NCHW': (['-Dfwd_NCHW=reference'], out),
        'fwd/FLAT': (['-Dfwd_FLAT=reference_mac'], out),
        'fwd/NHWC': (['-Dforward_relu=reference'], out),
        'dInput/NCHW': (['-DdInput_NCHW=reference_mac', '-Dpad_dO_NCHW=reference_pad'], din),
        'dInput/FLAT': (['-DdInput_FLAT=reference_mac', '-Dpad_dO_FLAT=reference_pad'], din),
        'dInput/NHWC': (['-DdInput_NHWC=reference_mac', '-Dpad_dO_NHWC=reference_pad'], din),
        'dWeights_pluto_order/NCHW': (['-DdWeights_NCHW=reference'], dw),
        'dWeights_pluto_order/NHWC': (['-DdWeights_NHWC=reference'], dw),
        'dWeights_reduction_NCHW': (['-DdWeights_NCHW=reference_mac'], dw),
        'dWeights_reduction_flat': (['-DdWeights_FLAT=reference_mac', '-Dpad_dWeights_FLAT=reference_pad'], dw),
        'fwd_fused_conv_relu/NHWC': (['-Dforward_relu=reference'], 2 * out),
    }


CELLS = cell_table(*LAYERS['conv2_2'])   # main() switches it with --layer


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def md5(p):
    return hashlib.md5(Path(p).read_bytes()).hexdigest()


ENV = dict(os.environ, PATH=str(SPIKE.parent) + os.pathsep + os.environ.get('PATH', ''))   # spike needs its dtc


def run(cmd, log, timeout=1200):
    log = Path(log); log.parent.mkdir(parents=True, exist_ok=True)
    with log.open('w') as f:
        r = subprocess.run(['prlimit', '--as=4294967296', '--'] + [str(c) for c in cmd], stdout=f,
                           stderr=subprocess.STDOUT, timeout=timeout, env=ENV)
    if r.returncode:
        raise RuntimeError('failed (%d): %s, see %s' % (r.returncode, ' '.join(map(str, cmd[:3])), log))


def flags(spike):
    f = ['--target=riscv64-unknown-elf', '-march=rv64gcv_zfh_zvfh' if spike else '-march=rv64imafc_zve64f',
         '-mabi=lp64d' if spike else '-mabi=lp64', '-mno-relax', '--sysroot=' + str(ARA / 'riscv-llvm/riscv64-unknown-elf'),
         '-fno-vectorize', '-fno-slp-vectorize', '-mllvm', '-scalable-vectorization=off', '-mllvm',
         '-riscv-v-vector-bits-min=0', '-mno-implicit-float', '-mcmodel=medany', '-O3', '-fno-fast-math',
         '-ffp-contract=off', '-fcommon', '-fno-unroll-loops', '-fno-builtin-printf', '-ffunction-sections',
         '-fdata-sections', '-std=gnu99', '-Wno-unused-command-line-argument',
         '-I' + str(FPGA_RT / 'include'), '-DSPIKE=1' if spike else '-DFPGA=1']
    if not spike:
        f.append('-resource-dir=' + str(FPGA_RT / 'resource-dir'))
    return f


def link(objs, elf, spike, log):
    if spike:
        rt = [SPIKE_RT / n for n in ('crt.S.o.spike', 'syscalls.c.o.spike', 'util.c.o.spike', 'printf.c.o.spike', 'serial.c.o.spike')]
        ld, libs = SPIKE_RT / 'test.ld', ['-L' + str(ARA / 'riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'), '-lm']
    else:
        rt = [FPGA_RT / n for n in ('crt0.S.o.fpga16', 'printf.c.o.fpga16', 'string.c.o.fpga16', 'serial.c.o.fpga16', 'util.c.o.fpga16')]
        ld, libs = FPGA_RT / 'link.fpga.ld', [FPGA_RT / 'libm.a', FPGA_RT / 'resource-dir/lib/libclang_rt.builtins-riscv64.a']
    run([CC] + flags(spike) + ['-fuse-ld=lld'] + rt + list(objs) + ['-static', '-nostartfiles', '-nostdlib',
        '-T' + str(ld), '-Wl,--gc-sections'] + libs + ['-o', elf], log)


def rows(src, cell):
    # one row per variant: collect.py writes one row per variant x measured bitstream, and building the same
    # variant twice at once in one directory broke a link (2026-12-03)
    seen, out = set(), []
    for r in csv.DictReader((src / cell / 'measurements.csv').open()):
        if r['variant'] not in seen:
            seen.add(r['variant']); out.append(r)
    return out


def objects(src, cell, kernel, mode, out, extra=()):
    """harness + kernel + scalar reference objects for one build."""
    d = src / cell; fl = flags(mode == 'spike'); objs = []
    harness = d / 'harness/check.c'
    ho = out / 'h.o'; run([CC] + fl + list(extra) + ['-c', harness, '-o', ho], out / 'h.log'); objs.append(ho)
    ko = out / 'k.o'; run([CC] + fl + ['-c', d / kernel, '-o', ko], out / 'k.log'); objs.append(ko)
    ro = out / 'r.o'
    rf = [x for x in fl if x != '-ffp-contract=off'] + ['-ffp-contract=fast'] + CELLS[cell][0]
    run([CC] + rf + ['-c', d / 'scalar.c', '-o', ro], out / 'r.log'); objs.append(ro)
    return objs


def blob_obj(expected, out, spike):
    s = out / 'blob.S'
    s.write_text('.section .rodata.host_expected,"a"\n.balign 64\n.globl host_expected\nhost_expected:\n.incbin "%s"\n' % expected)
    o = out / 'blob.o'; run([CC] + flags(spike) + ['-c', s, '-o', o], out / 'blob.log'); return o


def make_expected(src, out, cell):
    d = out / 'expected' / cell.replace('/', '__'); d.mkdir(parents=True, exist_ok=True)
    exp = d / 'expected.bin'
    if exp.exists() and (d / 'expected.json').exists():
        return exp
    objs = objects(src, cell, 'simple.c', 'spike', d, ['-DDUMP_EXPECTED', '-DDATASETS=1'])
    elf = d / 'dump.elf'; link(objs, elf, True, d / 'link.log')
    run([SPIKE, '-m512', '--isa=rv64gcv_zfh', '--varch=vlen:512,elen:64', elf], d / 'spike.log', 7200)
    text = (d / 'spike.log').read_text()
    assert 'DUMP DONE' in text, d
    data = bytes.fromhex(''.join(l[2:].strip() for l in text.splitlines() if l.startswith('X ')))
    assert len(data) == CELLS[cell][1], (cell, len(data))
    exp.write_bytes(data)
    (d / 'expected.json').write_text(json.dumps(dict(cell=cell, bytes=len(data), sha256=sha(exp),
        made_by='Spike, scalar.c with ' + ' '.join(CELLS[cell][0]) + ' -ffp-contract=fast, dataset 0'), indent=1))
    return exp


# 2026-12-03 (user): in the reduction cells only simple.c is compared on the board; the other variants are built with
# NO_CHECK (cycles only) and compared on Spike (spike_all.py). The board error bound cost ~100 s per run.
NO_CHECK_CELLS = {'dWeights_reduction_NCHW', 'dWeights_reduction_flat'}


def fpga_image(src, out, cell, row, expected):
    v = row['variant']; d = out / 'images' / cell.replace('/', '__') / v
    meta = d / 'image.json'
    kernel = row['source']
    sources = [src / cell / kernel, src / cell / 'scalar.c', src / cell / 'harness/check.c']
    sources.extend(sorted(src.glob('*.h')))
    sources.extend(sorted((src / 'harness').glob('*.h')))
    # Preparation changes in shared headers must also invalidate cached images.
    bundle = hashlib.sha256(''.join(sha(path) for path in sources).encode('ascii')).hexdigest()
    if meta.exists():
        previous = json.loads(meta.read_text())
        if previous.get('source_bundle_sha256') == bundle and previous.get('expected_sha256') == sha(expected):
            return previous
    d.mkdir(parents=True, exist_ok=True)
    no_check = cell in NO_CHECK_CELLS and v != 'simple'
    objs = objects(src, cell, kernel, 'fpga', d, ['-DHOST_EXPECTED', '-DDATASETS=1', '-DVARIANT="%s"' % v]
                   + (['-DNO_CHECK'] if no_check else []))
    objs.append(blob_obj(expected, d, False))
    elf = d / 'study.elf'; link(objs, elf, False, d / 'link.log')
    sym = {}
    for line in subprocess.check_output([str(NM), '-n', '-S', str(elf)], universal_newlines=True).splitlines():
        x = line.split()
        if len(x) in (3, 4):
            sym[x[-1]] = int(x[0], 16)
    assert sym.get('_stack_top') == 0x5ff00000 and sym['timer'] < 0x4e000000, d
    binary = d / 'study.bin'; run([OBJCOPY, '-O', 'binary', elf, binary], d / 'copy.log')
    with binary.open('rb') as a, gzip.open(str(d / 'study.bin.gz'), 'wb', compresslevel=3) as b:
        shutil.copyfileobj(a, b)
    vl = [int(x) for x in (row.get('maximal_vlens') or '').split()] or [512, 1024, 2048, 4096]
    m = dict(cell=cell, variant=v, lmul=row.get('lmul'), source=kernel, source_sha256=sha(src / cell / kernel), source_bundle_sha256=bundle,
             harness_sha256=sha(src / cell / 'harness/check.c'), expected_sha256=sha(expected),
             bitstreams=[TAG[x] for x in vl if x in TAG], binary=str(binary), binary_sha256=sha(binary),
             binary_md5=md5(binary), binary_bytes=binary.stat().st_size, gzip=str(d / 'study.bin.gz'),
             gzip_sha256=sha(d / 'study.bin.gz'), elf_sha256=sha(elf), board_check=not no_check)
    meta.write_text(json.dumps(m, indent=1)); return m


def spike_check(src, out, cell, row, expected, vlen):
    v = row['variant']; d = out / 'spike_sample' / cell.replace('/', '__') / ('%s_v%d' % (v, vlen))
    d.mkdir(parents=True, exist_ok=True)
    objs = objects(src, cell, row['source'], 'spike', d, ['-DHOST_EXPECTED', '-DDATASETS=1', '-DVARIANT="%s"' % v])
    objs.append(blob_obj(expected, d, True))
    elf = d / 'check.elf'; link(objs, elf, True, d / 'link.log')
    t = time.time()
    run([SPIKE, '-m512', '--isa=rv64gcv_zfh', '--varch=vlen:%d,elen:64' % vlen, elf], d / 'spike.log', 7200)
    text = (d / 'spike.log').read_text()
    res = re.findall(r'^RESULT variant=\S+ data=0 .*?bad(?:_O)?=(\d+)', text, re.M)
    return dict(cell=cell, variant=v, vlen=vlen, bad=res[0] if res else None, check='CHECK PASS' in text,
                seconds=round(time.time() - t, 1), log=str(d / 'spike.log'))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--src', type=Path, required=True); ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=15); ap.add_argument('--stage', default='all')
    ap.add_argument('--sample', type=float, default=0.03); ap.add_argument('--cells', default='')
    ap.add_argument('--layer', default='conv2_2', choices=sorted(LAYERS))
    a = ap.parse_args(); a.out.mkdir(parents=True, exist_ok=True)
    CELLS.update(cell_table(*LAYERS[a.layer]))
    cells = [c for c in CELLS if not a.cells or c in a.cells.split(',')]
    pool = ThreadPoolExecutor(max_workers=a.jobs)
    expected = dict(zip(cells, pool.map(lambda c: make_expected(a.src, a.out, c), cells)))
    print('expected:', {c: str(p) for c, p in expected.items()}, flush=True)
    if a.stage in ('fpga', 'all'):
        jobs = [(c, r) for c in cells for r in rows(a.src, c)]
        done = 0; images = []
        futs = [pool.submit(fpga_image, a.src, a.out, c, r, expected[c]) for c, r in jobs]
        for f in futs:
            images.append(f.result()); done += 1
            if done % 100 == 0:
                print('images %d/%d' % (done, len(jobs)), flush=True)
        (a.out / 'images.json').write_text(json.dumps(images, indent=1))
        tasks = [dict(i, bitstream=b) for i in images for b in i['bitstreams']]
        (a.out / 'tasks.json').write_text(json.dumps(tasks, indent=1))
        print('images', len(images), 'board tasks', len(tasks), flush=True)
    if a.stage in ('spike', 'all'):
        rnd = random.Random(20261203); pick = []
        for c in cells:
            rs = rows(a.src, c); k = max(1, round(len(rs) * a.sample))
            for r in rnd.sample(rs, k):
                vl = [int(x) for x in (r.get('maximal_vlens') or '').split()] or [512, 1024, 2048, 4096]
                pick.append((c, r, rnd.choice(vl)))
        res = list(pool.map(lambda t: spike_check(a.src, a.out, t[0], t[1], expected[t[0]], t[2]), pick))
        (a.out / 'spike_sample.json').write_text(json.dumps(res, indent=1))
        ok = sum(1 for r in res if r['check'] and r['bad'] == '0')
        print('spike sample: %d/%d PASS' % (ok, len(res)), flush=True)


if __name__ == '__main__':
    main()
