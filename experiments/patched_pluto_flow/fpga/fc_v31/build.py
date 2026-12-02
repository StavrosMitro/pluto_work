#!/usr/bin/env python3
"""FC board images with the v3.1 tile sizes AND 128-byte aligned arrays (no deploy, no board run).

Kernels: fc/fwd_v31_pet, fc/dw_v31_pet, fc/dw_v31_rar. Each is the matching
fc/*_auto_* run with tile.sizes from the v3.1 model (tss/tools/tile_sizes.py)
instead of --determine-tile-size, stock Pluto, and the same unroll.py (db, all
U per LMUL). Flags, runtime, linker script and main.c (fc_initial/main.c with
__attribute__((aligned(128))) on the arrays) are the same as fc_aligned/build.py.
The only other change: NV of dW rar is 512 (the v3.1 tile keeps the vector loop
i whole; the stock tile cut it to 32).

After linking, every array's address in the final ELF must satisfy
address % 128 == 0 (the attribute asks for it; the linker decides). The
check is written to ALIGNMENT.txt and the build fails if it does not hold.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/patched_pluto_flow/fpga/fc_v31'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib, json, re, resource, sys; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'experiments/fpga/fc_v31')
FPGA = _ws.resource(_workspace_root / 'tools/fpga')
FC = _ws.resource(_workspace_root / 'fc/minivggnet/_shared')
ARA = _ws.resource(Path('/home/stavros/ara')); A = _ws.resource(ARA / 'apps'); LLVM = _ws.resource(ARA / 'install/riscv-llvm/bin')
ARRAYS = ['a', 'b', 'c', 'bias', 'input', 'd_output', 'd_weights', 'w', 'v', 'ref']
GROUPS = [  # (group, KIND_DW, NV, main.c)
    ('fwd_v31_pet', 0, 512, _ws.resource(_workspace_root / 'experiments/fpga/fc_initial/main.c')),
    ('dw_v31_pet', 1, 512, _ws.resource(_workspace_root / 'experiments/fpga/fc_initial/main.c')),
    ('dw_v31_rar', 1, 512, _ws.resource(_workspace_root / 'experiments/fpga/fc_initial/main.c')),
]
FLAGS = ['-march=rv64imafc_zve64f', '-mabi=lp64', '-mno-relax', '-fuse-ld=lld',
         '--sysroot=' + str(_ws.resource(ARA / 'install/riscv-llvm/riscv64-unknown-elf')),
         '-resource-dir=' + str(_ws.resource(ARA / 'install/riscv-llvm-fp16only-rt/resource-dir')),
         '-L' + str(_ws.resource(ARA / 'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imac/lp64')),
         '-fno-vectorize', '-mllvm', '-scalable-vectorization=off', '-mllvm', '-riscv-v-vector-bits-min=0',
         '-mno-implicit-float', '-mcmodel=medany', '-O3', '-g', '-ffast-math', '-fno-common',
         '-fno-builtin-printf', '-Wno-unused-command-line-argument', '-DFPGA=1',
         '-ffunction-sections', '-fdata-sections', '-std=gnu99',
         '-I' + str(_ws.resource(A / 'common')), '-I' + str(_ws.resource(FC / 'simple')), '-I' + str(_ws.resource(FC / 'unrolled_test'))]
RT = [_ws.resource(_ws.resource(A / 'common') / x) for x in ['crt0.S.o.fpga16', 'printf.c.o.fpga16', 'string.c.o.fpga16',
                                 'serial.c.o.fpga16', 'util.c.o.fpga16']]
DECL = re.compile(r'^((?:static\s+)?(?:float|int16_t|int32_t)\s+(%s)\s*(?:\[[^\]]+\])+)\s*;' % '|'.join(ARRAYS), re.M)


def call(args, log):
    def limit():
        resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))
    with open(log, 'w') as f:
        subprocess.run(list(map(str, args)), stdout=f, stderr=subprocess.STDOUT, check=True, timeout=300,
                       preexec_fn=limit)


def aligned_main(src_path, out_path):
    src = src_path.read_text()
    new, n = DECL.subn(r'\1 __attribute__((aligned(128)));', src)
    if n == 0:
        sys.exit(f'no array declarations found in {src_path}')
    out_path.write_text(new)
    return n


def main():
    report, images = [], {}
    for group, dw, nv, main_src in GROUPS:
        obj = _ws.resource(_ws.resource(_workspace_root / 'experiments/patched_pluto_flow/fpga/fc_v31/obj') / group)
        obj.mkdir(parents=True, exist_ok=True)
        main_c = _ws.resource(obj / 'main.c')
        n = aligned_main(main_src, main_c)
        sources = [main_c, *sorted(_ws.glob_paths(_ws.resource(_ws.resource(FC / group) / 'unrolled'), '*.c'))]
        objects = []
        for s in sources:
            o = _ws.resource(obj / (s.stem + '.o'))
            objects.append(o)
            call([_ws.resource(LLVM / 'clang'), *FLAGS, f'-DKIND_DW={dw}', f'-DNV={nv}', '-c', s, '-o', o], _ws.resource(obj / (s.stem + '.log')))
        elf, binary = _ws.resource(HERE / (group + '.elf')), _ws.resource(HERE / (group + '.bin'))
        call([_ws.resource(LLVM / 'clang'), *FLAGS, '-o', elf, *RT, *objects, '-static', '-nostartfiles',
              _ws.resource(ARA / 'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imac/lp64/libm.a'),
              '-Wl,--gc-sections', '-T' + str(_ws.resource(_workspace_root / 'tools/fpga/link.fpga.ld'))], _ws.resource(obj / 'link.log'))
        call([_ws.resource(LLVM / 'llvm-objcopy'), '-O', 'binary', elf, binary], _ws.resource(obj / 'copy.log'))
        nm = subprocess.check_output([_ws.resource(LLVM / 'llvm-nm'), '-n', '-S', elf], text=True)
        sym = {}
        for line in nm.splitlines():
            p = line.split()
            if len(p) == 4:
                sym[p[3]] = (int(p[0], 16), int(p[1], 16))
        assert sym['_stack_top'][0] == 0x5ff00000 if '_stack_top' in sym else True
        rows = [(name, addr, size) for name, (addr, size) in sym.items() if name in ARRAYS]
        bad = [r for r in rows if r[1] % 128]
        report.append(f'{group}: {n} declarations aligned; ' + ', '.join(
            f'{name}=0x{addr:x} (mod 128 = {addr % 128})' for name, addr, size in sorted(rows, key=lambda r: r[1])))
        if bad:
            report.append(f'  FAIL: not 128-byte aligned: {bad}')
        images[group] = dict(file=str(binary), md5=hashlib.md5(binary.read_bytes()).hexdigest(),
                             bytes=binary.stat().st_size,
                             arrays={name: hex(addr) for name, addr, _ in rows},
                             sources={str(s): hashlib.sha256(s.read_bytes()).hexdigest() for s in sources})
        print('BUILT', group, binary.stat().st_size, 'aligned' if not bad else 'NOT ALIGNED', flush=True)
    (_ws.resource(_workspace_root / 'experiments/fpga/fc_v31/images.json')).write_text(json.dumps(images, indent=2) + '\n')
    (_ws.resource(_workspace_root / 'experiments/fpga/fc_v31/ALIGNMENT.txt')).write_text('\n'.join(report) + '\n')
    print('\n'.join(report))
    sys.exit(1 if any('FAIL' in r for r in report) else 0)


if __name__ == '__main__':
    main()
