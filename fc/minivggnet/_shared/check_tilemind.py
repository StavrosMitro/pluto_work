#!/usr/bin/env python3
"""Offline FC scalar/host/Spike validation and FPGA-ABI object compilation.

No board, deployment or FPGA execution path. Large artifacts belong on coroni.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = next(p for p in Path(__file__).resolve().parents if (p / '.workspace-root').exists())
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / 'conv/minivggnet/_shared/measurement_suite'))
from prepare import flags, runtime


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def save(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=2) + '\n')


def call(command, log, timeout=1200):
    log.parent.mkdir(parents=True, exist_ok=True)
    with log.open('w') as output:
        subprocess.run(['prlimit', '--as=2147483648', '--', *map(str, command)],
                       stdout=output, stderr=subprocess.STDOUT, check=True, timeout=timeout)


def parallel(items, function, jobs):
    with ThreadPoolExecutor(max_workers=jobs) as executor:
        return list(executor.map(function, items))


def options(args, mode, operation):
    base = (['-O3', '-fno-fast-math', '-ffp-contract=off', '-std=gnu99']
            if mode == 'host' else flags(args, mode == 'spike'))
    batch, inputs, outputs = args.shapes[operation]
    return [*base, '-DFC_DW=%d' % (operation == 'dweights'),
            '-DFC_BATCH=%d' % batch, '-DFC_IN=%d' % inputs, '-DFC_OUT=%d' % outputs,
            '-DFC_LABEL="%s"' % args.layer.upper(),
            '-I' + str(args.source / operation / 'unrolls')]


def shape(args, operation):
    header = (args.source / operation / 'unrolls/arrays.h').read_text()
    arrays = {name: tuple(map(int, re.findall(r'\d+', dimensions)))
              for name, dimensions in re.findall(r'extern\s+float\s+(\w+)((?:\[\d+\])+);', header)}
    if operation == 'fwd':
        batch, inputs = arrays['a']; inputs2, outputs = arrays['b']
        assert inputs == inputs2 and arrays['c'] == (batch, outputs) and arrays['bias'] == (outputs,)
    elif operation == 'dweights':
        batch, inputs = arrays['input']; batch2, outputs = arrays['d_output']
        assert batch == batch2 and arrays['d_weights'] == (inputs, outputs)
    return batch, inputs, outputs


def output_count(args, operation):
    batch, inputs, outputs = args.shapes[operation]
    return (batch if operation == 'fwd' else inputs) * outputs


def reference(args, operation):
    directory = args.out_dir / 'references' / operation
    directory.mkdir(parents=True, exist_ok=True)
    opts = options(args, 'host', operation)
    call(['gcc', *opts, '-DFC_REFERENCE=1', HERE / 'check_driver.c', '-o', directory / 'reference'], directory / 'native_build.log')
    with (directory / 'expected.bin').open('wb') as output:
        subprocess.run([directory / 'reference'], stdout=output, check=True, timeout=600)
    outputs = output_count(args, operation)
    assert (directory / 'expected.bin').stat().st_size == 2 * outputs * 4
    assembly = directory / 'reference.S'
    assembly.write_text('.section .rodata\n.balign 128\n.global expected\nexpected:\n.incbin "' +
                        str(directory / 'expected.bin') + '"\n')
    for mode in ('host', 'spike'):
        cc = 'gcc' if mode == 'host' else args.cc
        call([cc, *options(args, mode, operation), '-c', assembly, '-o', directory / ('reference_' + mode + '.o')],
             directory / (mode + '_assembly.log'))
    info = dict(operation=operation, datasets=2, outputs_per_dataset=outputs,
                reference_sha256=sha(directory / 'expected.bin'), driver_sha256=sha(HERE / 'check_driver.c'))
    save(directory / 'info.json', info)
    print('REFERENCE_READY', operation, outputs, flush=True)
    return info


def inspect_result(args, directory, operation, mode, row=None):
    output = (directory / 'result.log').read_text().replace('\r', '')
    records = re.findall(r'^' + args.layer.upper() + r'_CHECK data=(\d+) outputs=(\d+) bad=(\d+)$', output, re.M)
    outputs = output_count(args, operation)
    assert records == [('0', str(outputs), '0'), ('1', str(outputs), '0')], directory
    assert args.layer.upper() + ' CHECK PASS' in output
    report = dict(operation=operation, mode=mode, datasets=2, outputs_per_dataset=outputs,
                  pass_check=True, log=str((directory / 'result.log').relative_to(args.out_dir)), board_run=False)
    if row:
        report.update(name=row['name'], vlen=row['vlen'], lmul=row['lmul'], factors=row['factors'])
    save(directory / 'info.json', report)
    return report


def scalar(args, operation):
    flow = json.loads((args.source / operation / 'flow/result.json').read_text())
    row = next(r for r in flow['variants'] if r['status'] == 'selected')
    source = args.source / operation / 'flow/scalar' / ('tiles_' + '_'.join(map(str, row['tiles']))) / 'out.c'
    assert sha(source) == row['scalar_sha256']
    directory = args.out_dir / 'scalar' / operation
    directory.mkdir(parents=True, exist_ok=True)
    opts = options(args, 'host', operation)
    call(['gcc', *opts, '-Dmain=fc_original_unused_main', '-c', source, '-o', directory / 'kernel.o'], directory / 'kernel.log')
    entry = args.functions[operation]
    call(['gcc', *opts, '-DFC_EXTERNAL_ARRAYS=1', '-DFC_SCALAR=1', '-DFC_ENTRY=' + entry,
          HERE / 'check_driver.c', directory / 'kernel.o',
          args.out_dir / 'references' / operation / 'reference_host.o', '-o', directory / 'check'], directory / 'link.log')
    call([directory / 'check'], directory / 'result.log')
    result = inspect_result(args, directory, operation, 'scalar')
    print('SCALAR_PASS', operation, flush=True)
    return result


def kernel_object(args, operation, row, mode):
    root = args.source / operation / 'unrolls'
    source = root / row['source']
    assert sha(source) == row['rvv_sha256']
    directory = args.out_dir / 'objects' / mode / operation
    directory.mkdir(parents=True, exist_ok=True)
    obj = directory / (row['name'] + '.o')
    call([args.cc, *options(args, mode, operation), '-c', source, '-o', obj], obj.with_suffix('.log'))
    info = dict(operation=operation, name=row['name'], mode=mode,
                source_sha256=sha(source), header_sha256=sha(root / 'arrays.h'), object_sha256=sha(obj),
                compiler_sha256=args.compiler_sha256, flags=options(args, mode, operation), board_run=False)
    if mode == 'fpga':
        text = directory / (row['name'] + '.text.bin')
        call([args.llvm / 'llvm-objcopy', '--dump-section', '.text.' + row['entry'] + '=' + str(text), obj],
             directory / (row['name'] + '.text.log'))
        assert text.stat().st_size > 0
        info['text_sha256'] = sha(text)
    save(obj.with_suffix('.json'), info)
    return info


def numerical(args, operation, index, row, mode):
    root = args.source / operation / 'unrolls'
    directory = args.out_dir / mode / operation / ('r%03d' % index)
    directory.mkdir(parents=True, exist_ok=True)
    opts = options(args, mode, operation)
    compiler = 'gcc' if mode == 'host' else args.cc
    if mode == 'host':
        source = root / row['host']
        assert sha(source) == row['host_sha256']
        obj = directory / 'kernel.o'
        call([compiler, *opts, '-DFC_VLEN=%d' % row['vlen'], '-c', source, '-o', obj], directory / 'kernel.log')
    else:
        obj = args.out_dir / 'objects/spike' / operation / (row['name'] + '.o')
        assert obj.exists()
    driver = directory / 'driver.o'
    call([compiler, *opts, '-DFC_ENTRY=' + row['entry'], '-c', HERE / 'check_driver.c', '-o', driver], directory / 'driver.log')
    expected = args.out_dir / 'references' / operation / ('reference_' + mode + '.o')
    exe = directory / ('check' if mode == 'host' else 'study.elf')
    if mode == 'host':
        command = [compiler, *opts, driver, obj, expected, '-o', exe]
    else:
        rt, ld, _ = runtime(args, True)
        command = [compiler, *opts, '-fuse-ld=lld', *rt, driver, obj, expected,
                   '-static', '-nostartfiles', '-nostdlib', '-T' + str(ld),
                   '-L' + str(args.ara_root / 'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'), '-lm', '-o', exe]
    call(command, directory / 'link.log')
    command = ([exe] if mode == 'host' else [args.ara_root / 'install/riscv-isa-sim/bin/spike', '-m128',
               '--isa=rv64gcv_zfh', '--varch=vlen:%d,elen:64' % row['vlen'], exe])
    call(command, directory / 'result.log')
    return inspect_result(args, directory, operation, mode, row)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, default=ROOT / 'experiments/tilemind/fc1_20261114')
    ap.add_argument('--layer', choices=['fc1', 'fc2'], default='fc1')
    ap.add_argument('--operation', choices=['fwd', 'dweights'])
    ap.add_argument('--out-dir', type=Path, required=True)
    ap.add_argument('--ara-root', type=Path, required=True)
    ap.add_argument('--fpga-runtime', type=Path, default=ROOT / 'conv/tilemind_prepared_20261113/runtime')
    ap.add_argument('--spike-runtime', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=30)
    ap.add_argument('--stage', choices=['all', 'references', 'scalar', 'objects', 'host', 'spike'], default='all')
    args = ap.parse_args()
    assert 1 <= args.jobs <= 30
    for key in ('source', 'out_dir', 'ara_root', 'fpga_runtime', 'spike_runtime'):
        setattr(args, key, getattr(args, key).resolve())
    args.llvm = args.ara_root / 'install/riscv-llvm/bin'
    args.cc = args.llvm / 'clang'
    args.compiler_sha256 = sha(args.cc)
    os.environ['PATH'] = str(args.ara_root / 'install/riscv-isa-sim/bin') + os.pathsep + os.environ.get('PATH', '')
    args.out_dir.mkdir(parents=True, exist_ok=True)
    operations = (args.operation,) if args.operation else ('fwd', 'dweights')
    manifests = {op: json.loads((args.source / op / 'unrolls/manifest.json').read_text())
                 for op in operations if (args.source / op / 'unrolls/manifest.json').is_file()}
    assert manifests, 'No FC operation manifests found'
    args.shapes = {op: shape(args, op) for op in manifests}
    assert len(set(args.shapes.values())) == 1, 'Forward/dWeights shape mismatch'
    args.functions = {op: json.loads((args.source / op / 'flow/tilemind/model.json').read_text())['function'] for op in manifests}
    architecture = [(op, i, row) for op, manifest in manifests.items() for i, row in enumerate(manifest['variants'])]
    unique = {(op, row['name']): row for op, _, row in architecture}
    if args.stage in ('all', 'references'):
        save(args.out_dir / 'references.json', parallel(list(manifests), lambda op: reference(args, op), 2))
    if args.stage in ('all', 'scalar'):
        save(args.out_dir / 'scalar.json', parallel(list(manifests), lambda op: scalar(args, op), 2))
    if args.stage in ('all', 'objects'):
        tasks = [(op, row, mode) for (op, _), row in unique.items() for mode in ('fpga', 'spike')]
        objects = parallel(tasks, lambda task: kernel_object(args, *task), args.jobs)
        save(args.out_dir / 'objects.json', objects)
        # Compare the actual function text per architecture/case, not symbol names.
        lookup = {(r['operation'], r['name']): r['text_sha256'] for r in objects if r['mode'] == 'fpga'}
        seen = {}
        for op, _, row in architecture:
            key = (op, row['vlen'], lookup[(op, row['name'])])
            assert key not in seen, ('Duplicate FPGA function text', seen.get(key), row['name'])
            seen[key] = row['name']
        print('OBJECTS_PASS', len(objects), 'ABI objects; no duplicate text per case/bitstream', flush=True)
    for mode in ('host', 'spike'):
        if args.stage in ('all', mode):
            results = parallel(architecture, lambda task: numerical(args, *task, mode), args.jobs)
            save(args.out_dir / (mode + '.json'), results)
            print(mode.upper() + '_PASS', len(results), 'architecture entries, two full-output datasets each', flush=True)
    if args.stage == 'all':
        save(args.out_dir / 'READY.json', dict(physical_kernels=len(unique), architecture_entries=len(architecture),
             scalar_pass=2, host_pass=len(architecture), spike_pass=len(architecture), datasets_per_check=2,
             fpga_abi_objects=len(unique), compiler_sha256=args.compiler_sha256,
             fpga_images_built=False, fpga_executed=False, generator_sha256=sha(HERE / 'unroll.py')))
        print(args.layer.upper() + '_READY; NO FPGA EXECUTION', flush=True)


if __name__ == '__main__':
    main()
