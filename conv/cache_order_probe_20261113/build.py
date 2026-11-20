#!/usr/bin/env python3
"""Build/check one four-invocation cache-order probe; never accesses a board."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = next(p for p in HERE.parents if (p / '.workspace-root').exists())
sys.path.insert(0, str(ROOT / 'conv/minivggnet/_shared/measurement_suite'))
from prepare import call, flags, runtime, save, sha, table


def build_mode(mode, args, selection):
    directory = args.probe_dir / 'build' / mode
    directory.mkdir(parents=True, exist_ok=True)
    row = selection['original_row']
    rows = [dict(row, repetition_index=i) for i in range(4)]
    table(directory / 'table.c', rows)
    assembly = directory / 'reference.S'
    assembly.write_text('.section .rodata\n.balign 64\n.global expected\nexpected:\n.incbin "' +
                        str(args.probe_dir / 'expected.bin') + '"\n')
    host, spike = mode == 'host', mode == 'spike'
    options = (['-O3', '-fno-fast-math', '-ffp-contract=off', '-DHOST_CHECK=1', '-std=gnu99']
               if host else flags(args, spike))
    compiler = 'gcc' if host else args.cc
    objects = []
    for source, stem, extra in [
        (args.probe_dir / 'driver.c', 'driver', []),
        (assembly, 'reference', []),
        (directory / 'table.c', 'table', ['-fno-jump-tables']),
        (args.probe_dir / ('host.c' if host else 'kernel.c'), 'kernel',
         ['-Dkernel=compute_' + row['rvv_sha256'][:20], '-DO=' + selection.get('output_alias', 'B')]),
    ]:
        obj = directory / (stem + '.o')
        call([compiler, *options, *extra, '-c', source, '-o', obj], directory / (stem + '.log'))
        objects.append(obj)
    # Exactly one kernel object is linked, although kernel_count is four.
    elf = directory / ('check' if host else 'study.elf')
    if host:
        link = ['gcc', *options, *objects, '-lm', '-o', elf]
    else:
        rt, ld, libm = runtime(args, spike)
        libraries = (['-L' + str(args.ara_root / 'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'), '-lm']
                     if spike else [libm, args.fpga_runtime / 'resource-dir/lib/libclang_rt.builtins-riscv64.a'])
        link = [compiler, *options, '-fuse-ld=lld', *rt, *objects, '-static', '-nostartfiles',
                '-nostdlib', '-T' + str(ld), '-Wl,--gc-sections', *libraries, '-o', elf]
    call(link, directory / 'link.log')
    if host or spike:
        command = ([elf] if host else [args.ara_root / 'install/riscv-isa-sim/bin/spike', '-m128',
                   '--isa=rv64gcv_zfh', '--varch=vlen:%d,elen:64' % row['vlen'], elf])
        call(command, directory / 'result.log', 1800)
        output = (directory / 'result.log').read_text().replace('\r', '')
        results = re.findall(r'^RESULT kernel=(\d+) data=0 total=\d+ outputs=(\d+) bad=(\d+)$', output, re.M)
        assert len(results) == 4 and [int(r[0]) for r in results] == list(range(4))
        expected_outputs = selection.get('expected_outputs', 1048576)
        assert all(int(r[1]) == expected_outputs and r[2] == '0' for r in results)
        assert 'CHECK PASS' in output
        return dict(mode=mode, invocations=4, checked_outputs_per_invocation=expected_outputs,
                    pass_check=True, elf_sha256=sha(elf), log='build/' + mode + '/result.log')
    symbols = subprocess.check_output([args.llvm / 'llvm-nm', '-n', '-S', elf], text=True)
    (directory / 'symbols.txt').write_text(symbols)
    symbol_name = 'compute_' + row['rvv_sha256'][:20]
    definitions = [s.split() for s in symbols.splitlines() if s.split() and s.split()[-1] == symbol_name]
    assert len(definitions) == 1 and definitions[0][-2].lower() == 't'
    addresses = {s[-1]: int(s[0], 16) for line in symbols.splitlines() if len(s := line.split()) in (3, 4)}
    assert addresses['_stack_top'] == 0x5ff00000 and addresses['timer'] < 0x4e000000
    disassembly = subprocess.check_output([args.llvm / 'llvm-objdump', '--disassemble-symbols=run_case', elf], text=True)
    (directory / 'run_case.disasm.txt').write_text(disassembly)
    binary = directory / 'study.bin'
    call([args.llvm / 'llvm-objcopy', '-O', 'binary', elf, binary], directory / 'copy.log')
    assert binary.stat().st_size < 0x0e000000
    with binary.open('rb') as src, gzip.open(directory / 'study.bin.gz', 'wb', compresslevel=3) as dst:
        shutil.copyfileobj(src, dst)
    metadata = dict(group=dict(name='repeat4', bitstream=row['bitstream'], case=row['case'], rows=rows),
        experiment='same kernel, same buffers, initialize/poison/prepare before each of four calls',
        source_sha256=sha(args.probe_dir / 'kernel.c'), driver_sha256=sha(args.probe_dir / 'driver.c'),
        expected_sha256=sha(args.probe_dir / 'expected.bin'), binary_sha256=sha(binary),
        binary_md5=hashlib.md5(binary.read_bytes()).hexdigest(), binary_bytes=binary.stat().st_size,
        compressed_sha256=sha(directory / 'study.bin.gz'), compiler_sha256=sha(args.cc), flags=options,
        runtime={str(p): sha(p) for p in [*rt, ld, libm, args.fpga_runtime / 'resource-dir/lib/libclang_rt.builtins-riscv64.a']},
        kernel_text_symbol=symbol_name, kernel_text_address=addresses[symbol_name],
        linked_kernel_definitions=1, memory_symbols=addresses, fpga_executed=False, fpga_pass=False)
    save(directory / 'manifest.json', metadata)
    image = dict(group='repeat4', case=row['case'], bitstream=row['bitstream'],
                 binary='build/fpga/study.bin.gz', manifest='build/fpga/manifest.json',
                 binary_sha256=metadata['binary_sha256'], binary_bytes=metadata['binary_bytes'])
    save(args.probe_dir / 'images.json', [image])
    return dict(mode=mode, linked=True, linked_kernel_definitions=1, binary=image['binary'], fpga_executed=False)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--probe-dir', type=Path, default=HERE)
    ap.add_argument('--ara-root', type=Path, required=True)
    ap.add_argument('--fpga-runtime', type=Path, default=ROOT / 'conv/tilemind_prepared_20261113/runtime')
    ap.add_argument('--spike-runtime', type=Path, required=True)
    args = ap.parse_args()
    for key in ('ara_root', 'fpga_runtime', 'spike_runtime', 'probe_dir'):
        setattr(args, key, getattr(args, key).resolve())
    args.llvm = args.ara_root / 'install/riscv-llvm/bin'
    args.cc = args.llvm / 'clang'
    os.environ['PATH'] = str(args.ara_root / 'install/riscv-isa-sim/bin') + os.pathsep + os.environ.get('PATH', '')
    selection = json.loads((args.probe_dir / 'selection.json').read_text())
    for path, field in [('kernel.c', 'source_sha256'), ('host.c', 'host_source_sha256'), ('driver.c', 'driver_sha256')]:
        assert sha(args.probe_dir / path) == selection[field]
    if not (args.probe_dir / 'expected.bin').exists():
        shutil.copyfile(ROOT / selection['prepared_suite'] / 'cases' / selection['original_row']['case'] / 'expected.bin', args.probe_dir / 'expected.bin')
    assert sha(args.probe_dir / 'expected.bin') == selection['expected_sha256']
    with ThreadPoolExecutor(max_workers=3) as executor:
        checked = list(executor.map(lambda mode: build_mode(mode, args, selection), ['host', 'spike', 'fpga']))
    save(args.probe_dir / 'READY.json', dict(bitstream=selection['original_row']['bitstream'], invocations=4, code_copies=1,
        original_kernel_id=selection['original_row']['id'], same_code_address=True, same_buffer_addresses=True,
        unchanged_prepared_driver=True, results=checked, fpga_executed=False, fpga_pass=False))
    print('READY: one FPGA binary; same kernel four times; host/Spike PASS; no FPGA execution')


if __name__ == '__main__':
    main()
