#!/usr/bin/env python3
"""Build and run FC1 dInput images with the shared FC FPGA board driver."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import fcntl
import gzip
import json
from pathlib import Path
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'fpga_single_sweep'))
import worker

BIN = Path.home() / 'ara/install/riscv-llvm/bin'
RUNTIME = worker.ROOT / 'conv/tilemind_prepared_20261113/runtime'
TAGS = dict(zip((512, 1024, 2048, 4096), worker.TAGS))
FLAGS = ['-march=rv64imafc_zve64f', '-mabi=lp64', '-mno-relax', '-mcmodel=medany',
         '-mno-implicit-float', '-fno-vectorize', '-fno-slp-vectorize',
         '-O3', '-ffunction-sections', '-fdata-sections', '-fno-builtin-printf',
         '-I' + str(RUNTIME / 'include')]


class Board(worker.Board):
    def call(self, command, log, timeout=180):
        if command[:2] == ['rsync', '-az']:
            shutil.copyfile(command[2].removeprefix('coroni:'), command[3])
            return
        return super().call(command, log, timeout)


def jobs():
    for layout in ('nontransposed', 'transposed'):
        folder = HERE / layout
        manifest = json.loads((folder / 'unrolls/manifest.json').read_text())
        kernels = {k['source']: k for k in manifest['kernels']}
        for vlen, tag in TAGS.items():
            yield layout, tag, 'simple', None
            for profile, sources in manifest['architecture_profiles'].items():
                if profile.split('_')[0] == f'v{vlen}':
                    for source in sources:
                        yield layout, tag, Path(source).stem, kernels[source]


def build(folder, layout, name, kernel):
    source = HERE / layout
    folder.mkdir(parents=True, exist_ok=True)
    cmd = [BIN / 'clang', *FLAGS, '-DTRANSPOSED=' + str(int(layout == 'transposed'))]
    inputs = [source / 'simple.c', HERE / 'fpga_driver.c', folder.parent / 'expected.c']
    if kernel:
        cmd += [f'-DFC1_DINPUT_{layout.upper()}_KERNEL={kernel["function"]}']
        inputs.append(source / 'unrolls' / kernel['source'])
    elf = folder / 'study.elf'
    objects = sorted(RUNTIME.glob('*.o.fpga16'))
    with (folder / 'build.log').open('w') as log:
        subprocess.run([*cmd, *inputs, *objects, '-fuse-ld=lld', '-nostdlib', '-static',
                        '-Wl,--gc-sections', '-T' + str(RUNTIME / 'link.fpga.ld'),
                        '-o', elf, BIN.parent.parent / 'riscv-llvm-fp16only-rt/lib/linux/libclang_rt.builtins-riscv64.a'], check=True, stdout=log, stderr=subprocess.STDOUT)
        binary = folder / 'image.bin'
        subprocess.run([BIN / 'llvm-objcopy', '-O', 'binary', elf, binary], check=True,
                       stdout=log, stderr=subprocess.STDOUT)
    compressed = folder / 'image.bin.gz'
    with binary.open('rb') as src, gzip.open(compressed, 'wb', compresslevel=3) as dst:
        shutil.copyfileobj(src, dst)
    return dict(compressed_binary=str(compressed), binary_sha256=worker.sha(binary),
                gzip_sha256=worker.sha(compressed))


def reference(path):
    rows = []
    weights = [[(k * 5 + j * 7) % 17 - 8 for j in range(512)] for k in range(17)]
    for i in range(32):
        grad = [(i * 7 + j * 3) % 13 - 6 if (i * 5 + j * 2) % 11 > 5 else 0
                for j in range(512)]
        sums = [sum(a * b for a, b in zip(grad, w)) for w in weights]
        rows.append('{' + ','.join(str(sums[k % 17]) for k in range(4096)) + '}')
    path.write_text('const float expected[32][4096] = {\n' + ',\n'.join(rows) + '\n};\n')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--execute', action='store_true')
    parser.add_argument('--tag', choices=worker.TAGS)
    parser.add_argument('--transposed-row-sweep', action='store_true',
                        help='Measure LMUL1 row factors 25–29 on L4_V2048')
    parser.add_argument("--row-factors", type=int, nargs="+", choices=range(2, 31))
    args = parser.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    tasks = sorted((j for j in jobs() if args.tag is None or j[1] == args.tag),
                   key=lambda j: (worker.TAGS.index(j[1]), j[0], j[2]))
    if args.transposed_row_sweep:
        from generate_unrolls import LAYOUTS, emit_kernel
        layout = 'transposed'
        cfg = LAYOUTS[layout]
        report = json.loads((HERE / layout / 'gemm_profiles.json').read_text())
        cfg['tile_j'] = report['tile_sizes'][1]
        folder = HERE / layout / 'tuning'
        tasks = []
        for rows in args.row_factors or range(29, 24, -1):
            name = f'm1_uk{rows}_uvi1_uj2_db'
            entry = f'fc1_dinput_transposed_{name}'
            source = folder / (name + '.c')
            if not args.execute:
                folder.mkdir(exist_ok=True)
                source.write_text('#include <stddef.h>\n#include "../../arrays.h"\n\n'
                                  + emit_kernel(layout, entry, 1, rows, 1) + '\n')
            tasks.append((layout, 'L4_V2048', name, dict(source=str(source), function=entry)))
    if not args.execute:
        reference(out / 'expected.c')
        unique = {(l,n): k for l,_,n,k in tasks}
        def compile_one(item):
            (layout, name), kernel = item
            return layout + '_' + name, build(out / (layout + '_' + name), layout, name, kernel)
        with ThreadPoolExecutor(max_workers=6) as pool:
            images = dict(pool.map(compile_one, unique.items()))
        worker.save(out / 'images.json', images)
        print(f'Built {len(images)} images for {len(tasks)} runs', flush=True)
        return
    images = json.loads((out / 'images.json').read_text())
    worker.outputs = lambda row: 32 * 4096
    with (worker.ROOT/'results/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        board = Board(out)
        board.initialize()
        timeout_streak = 0
        for layout, tag, name, _ in tasks:
            if (out / 'STOP').exists():
                break
            image = images[layout + '_' + name]
            task = dict(image, row=dict(bitstream=tag, layer='fc1', operation='dinput'))
            directory = out / 'runs' / tag / layout / name
            directory.mkdir(parents=True, exist_ok=True)
            status = directory / 'status.json'
            if status.exists() and json.loads(status.read_text())['result'] != 'INCOMPLETE':
                continue
            binary, remote = board.stage(task, directory)
            result = board.attempt(task, binary, remote, directory,
                                   force_program=timeout_streak >= 5 and board.current_tag == tag)
            if result['programmed_pl'] or result['result'] != 'TIMEOUT':
                timeout_streak = 0
            timeout_streak += result['result'] == 'TIMEOUT'
            print(tag, layout, name, result['result'], result['records'], flush=True)
            if result['result'] == 'INCOMPLETE':
                raise RuntimeError(f'Incomplete FPGA run: {directory}')


if __name__ == '__main__':
    main()
