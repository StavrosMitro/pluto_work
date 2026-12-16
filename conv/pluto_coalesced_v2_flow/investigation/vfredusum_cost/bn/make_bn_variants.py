#!/usr/bin/env python3
"""vfredusum cost in the best BatchNorm NCHW kernels (2026-12-15, user request, same method as ../make_variants.py).

The RVV variants of operators/pluto_flow and operators/pluto_coalesced_flow are byte-identical, and bn1_bn2 (conv1_1,
conv1_2) and bn3_bn4 (conv2_1, conv2_2) share one kernel each, so every kernel is measured once.

In these kernels every vfredusum is its own asm statement. A channel's reductions form a chain into one register
(fwd: banks v0, v8, v16 or v0..v24 into v24 (m8) / v28 (m4); bwd: one bank per quantity into v16), closed by one
"vfmv.f.s %0, vD".
_nop: every vfredusum becomes one 4-byte nop (.insn: no c.nop, one statement for LLVM's inline-asm size estimate).
_dep: the same nops, and the closing vfmv.f.s reads the chain's first bank (v0 in fwd, the quantity's bank in bwd).
      In fwd v0 is the bank written last: every case has a tail iteration on v0 (bn1_bn2 m8: 8192 = 10*768 + 512 at
      VLEN 1024, 5*1536 + 512 at 2048; bn3_bn4 m8 L2: 2048 = 2*768 + 512; bn3_bn4 m4 L4: 2048 = 1792 + 256), and Ara
      runs the bank updates in order, so the wait for the accumulators stays.
Both give wrong outputs by design (board: NUMERICAL_FAIL, cycles still recorded). --check compiles original and twins
with CLANG and the FPGA flags and asserts the same size and instruction at every address except the replaced words.
"""
import argparse, re, subprocess, sys, tempfile
from pathlib import Path

OPS = Path(__file__).resolve().parents[5] / 'operators/pluto_coalesced_flow/minivggnet'
KERNELS = ('bn1_bn2/fwd/NCHW/rvv/m8_banks3.c', 'bn1_bn2/bwd/NCHW/rvv/m4_banks1.c',
           'bn3_bn4/fwd/NCHW/rvv/m8_banks3.c', 'bn3_bn4/fwd/NCHW/rvv/m4_banks7.c', 'bn3_bn4/bwd/NCHW/rvv/m4_banks1.c')
RED = re.compile(r'"vfredusum\.vs (v\d+), (v\d+), (v\d+)"')
MV = re.compile(r'"vfmv\.f\.s %0, (v\d+)"')
NOP = '".insn i 0x13, 0, x0, x0, 0"'
FLAGS = ('--target=riscv64-unknown-elf -march=rv64imafc_zve64f -mabi=lp64 -mno-relax -fno-vectorize -fno-slp-vectorize '
         '-mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 -mno-implicit-float -mcmodel=medany -O3 '
         '-fno-fast-math -ffp-contract=off -fcommon -fno-unroll-loops -ffunction-sections -fdata-sections -std=gnu99 '
         '-DFPGA=1').split()


def twins(src):
    nop, dep, chain, n = [], [], None, 0
    for line in src.splitlines(keepends=True):
        r, m = RED.search(line), MV.search(line)
        if r:
            d, acc, seed = r.groups()
            assert d == seed and (chain is None or chain[0] == d), line
            chain = chain or (d, acc)
            n += 1
            line = line.replace(r[0], NOP); nop.append(line); dep.append(line)
        elif m and chain:
            assert m[1] == chain[0], line
            nop.append(line); dep.append(line.replace(m[0], '"vfmv.f.s %%0, %s"' % chain[1]))
            chain = None
        else:
            assert 'vfredusum' not in line, line
            nop.append(line); dep.append(line)
    assert chain is None and n
    return n, ''.join(nop), ''.join(dep)


def disasm(clang, c_file, tmp):
    obj = Path(tmp) / (c_file.stem + '.o')
    subprocess.run([clang, *FLAGS, '--sysroot=' + str(Path(clang).parents[1] / 'riscv64-unknown-elf'),
                    '-c', str(c_file), '-o', str(obj)], check=True)
    text = subprocess.run([str(Path(clang).parent / 'llvm-objdump'), '-d', '--no-show-raw-insn', str(obj)],
                          check=True, stdout=subprocess.PIPE, universal_newlines=True).stdout
    out = []
    for line in text.split('<kernel>:')[1].splitlines():
        if line.startswith('Disassembly of section') or re.match(r'[0-9a-f]+ <(?!\.L)', line):
            break
        m = re.match(r'\s*([0-9a-f]+):\s*(.*)', line)
        if m:
            out.append((m[1], re.sub(r'\s+', ' ', m[2].split('<')[0]).strip()))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--ops', type=Path, default=OPS, help='directory holding bn1_bn2/ and bn3_bn4/')
    ap.add_argument('--out', type=Path, required=True, help='twins go to OUT/<same relative path>')
    ap.add_argument('--check', metavar='CLANG')
    a = ap.parse_args()
    for rel in KERNELS:
        orig = a.ops / rel
        n, nop, dep = twins(orig.read_text())
        for tag, text in (('nop', nop), ('dep', dep)):
            t = a.out / rel.replace('.c', '_%s.c' % tag); t.parent.mkdir(parents=True, exist_ok=True); t.write_text(text)
        print('%s: %d vfredusum in the source' % (rel, n))
        if not a.check:
            continue
        with tempfile.TemporaryDirectory() as tmp:
            base = disasm(a.check, orig, tmp)
            for tag in ('nop', 'dep'):
                other = disasm(a.check, a.out / rel.replace('.c', '_%s.c' % tag), tmp)
                assert [x[0] for x in base] == [x[0] for x in other], tag + ': addresses differ'
                diff = [(o, t) for (_, o), (_, t) in zip(base, other) if o != t]
                red = [d for d in diff if d[0].startswith('vfredusum') and d[1] == 'nop']
                mv = [d for d in diff if d[0].startswith('vfmv.f.s') and d[1].startswith('vfmv.f.s')]
                assert len(red) + (len(mv) if tag == 'dep' else 0) == len(diff), '%s: other changes %s' % (tag, diff[:5])
                print('  %s: %d instructions, same addresses, %d vfredusum -> nop%s' % (
                    tag, len(base), len(red), ', %d vfmv.f.s read the bank' % len(mv) if tag == 'dep' else ''))


if __name__ == '__main__':
    sys.exit(main())
