#!/usr/bin/env python3
"""vfredusum cost on the board (2026-12-15, user request): timing-only twins of the best conv1_2 horizontal dW kernels.

_nop: every "vfredusum.vs vD, vACC, vSEED" becomes one 4-byte nop (.insn, so it is neither compressed to c.nop nor
      counted as several statements by LLVM's inline-asm size estimate, which relaxed a branch in a first try).
      The following vfmv.f.s still reads vD, which no longer depends on the accumulators: lower bound.
_dep: the same nop, and vfmv.f.s reads the accumulator vACC directly, so the wait for the last vfmacc and the
      CVA6 round trip stay; only the reduction itself is gone. T(3-cycle reduction) ~ T_dep + 2 * (reductions).
Both write wrong dW values (NO_CHECK). Sources are written next to the originals' names into OUT; --check compiles
original and twins with CLANG and the FPGA flags and asserts that the dWeights function has the same size and the
same instruction at every address except the replaced words.
"""
import argparse, re, subprocess, sys, tempfile
from pathlib import Path

CELL = Path(__file__).resolve().parents[2] / 'minivggnet/conv1_2/dWeights_reduction_flat'
BASES = ('m2_uk1_uc2_ur2_us3_uv1_grouped_alt_lean',   # best at L4_V2048
         'm2_uk1_uc2_ur3_us2_uv1_grouped_alt_lean')   # best at L2_V1024
PAT = re.compile(r'"vfredusum\.vs (v\d+), (v\d+), (v\d+)\\n\\t"(\s*)"vfmv\.f\.s %0, \1"')
NOP = r'".insn i 0x13, 0, x0, x0, 0\n\t"'
FLAGS = ('--target=riscv64-unknown-elf -march=rv64imafc_zve64f -mabi=lp64 -mno-relax -fno-vectorize -fno-slp-vectorize '
         '-mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 -mno-implicit-float -mcmodel=medany -O3 '
         '-fno-fast-math -ffp-contract=off -fcommon -fno-unroll-loops -ffunction-sections -fdata-sections -std=gnu99 '
         '-DFPGA=1').split()


def twins(src):
    n = len(PAT.findall(src))
    assert n and n == src.count('vfredusum'), 'not every vfredusum is followed by vfmv.f.s of its result'
    nop = PAT.sub(lambda m: NOP + m[4] + '"vfmv.f.s %0, ' + m[1] + '"', src)
    dep = PAT.sub(lambda m: NOP + m[4] + '"vfmv.f.s %0, ' + m[2] + '"', src)
    return n, nop, dep


def disasm(clang, c_file, tmp):
    obj = Path(tmp) / (c_file.stem + '.o')
    subprocess.run([clang, *FLAGS, '--sysroot=' + str(Path(clang).parents[1] / 'riscv64-unknown-elf'),
                    '-I' + str(CELL / 'rvv'), '-c', str(c_file), '-o', str(obj)], check=True)
    text = subprocess.run([str(Path(clang).parent / 'llvm-objdump'), '-d', '--no-show-raw-insn', str(obj)],
                          check=True, stdout=subprocess.PIPE, universal_newlines=True).stdout   # Python 3.6 on coroni
    out = []
    for line in text.split('<dWeights_FLAT>:')[1].splitlines():
        if line.startswith('Disassembly of section') or re.match(r'[0-9a-f]+ <(?!\.L)', line):
            break                                       # next function (local .L labels stay inside)
        m = re.match(r'\s*([0-9a-f]+):\s*(.*)', line)
        if m:
            out.append((m[1], re.sub(r'\s+', ' ', m[2].split('<')[0]).strip()))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--check', metavar='CLANG')
    ap.add_argument('--cell', type=Path, help='cell directory (default: this flow, conv1_2/dWeights_reduction_flat)')
    a = ap.parse_args()
    global CELL
    CELL = a.cell.resolve() if a.cell else CELL
    a.out.mkdir(parents=True, exist_ok=True)
    for base in BASES:
        src = (CELL / 'rvv' / (base + '.c')).read_text()
        n, nop, dep = twins(src)
        for tag, text in (('nop', nop), ('dep', dep)):
            (a.out / f'{base}_{tag}.c').write_text(text)
        print(f'{base}: {n} vfredusum in the source')
        if not a.check:
            continue
        with tempfile.TemporaryDirectory() as tmp:
            # compile from the cell's rvv/ so "../../memcpy_vec.h" resolves
            orig = disasm(a.check, CELL / 'rvv' / (base + '.c'), tmp)
            for tag in ('nop', 'dep'):
                tw = Path(tmp) / f'{base}_{tag}.c'
                tw.write_text((a.out / tw.name).read_text().replace('"../../', '"' + str(CELL.parents[0]) + '/'))
                other = disasm(a.check, tw, tmp)
                assert [x[0] for x in orig] == [x[0] for x in other], f'{tag}: addresses differ'
                diff = [(o, t) for (_, o), (_, t) in zip(orig, other) if o != t]
                red = [d for d in diff if d[0].startswith('vfredusum') and d[1] == 'nop']
                mv = [d for d in diff if d[0].startswith('vfmv.f.s') and d[1].startswith('vfmv.f.s')]
                assert len(red) + (len(mv) if tag == 'dep' else 0) == len(diff), f'{tag}: other changes {diff[:5]}'
                assert tag == 'nop' or len(mv) == len(red)
                print(f'  {tag}: {len(orig)} instructions, same addresses, {len(red)} vfredusum -> nop'
                      + (f', {len(mv)} vfmv.f.s now read the accumulator' if tag == 'dep' else ''))


if __name__ == '__main__':
    sys.exit(main())
