#!/usr/bin/env python3
"""Prepare or run FC and operator tasks, with top-40 replay on the extra bitstreams."""

import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import subprocess
import tarfile
from tempfile import TemporaryDirectory

import build
import run_baselines as baselines
import run_unrolls as unrolls
import run_updates as update_driver
import worker_coroni as worker


def supports(task, tag):
    return task['variant'] == 'simple' or unrolls.VLEN[tag] in task['maximal_vlens']


def offline_reference(task):
    return not task['layer'].startswith('relu')


def reference_path(out, task):
    if offline_reference(task):
        return out / 'expected' / task['cell'].replace('/', '__') / (task['reference_key'] + '.bin')
    return None


def expected_key(task):
    files = [task['harness'], '%s/%s/scalar.c' % (task['family'], task['cell'])]
    files.extend(sorted(name for name in task['hashes'] if name.endswith('.h')))
    return hashlib.sha256(''.join(task['hashes'][path] for path in files).encode('ascii')).hexdigest()


def build_reference(root, src, out, task):
    path = reference_path(out, task)
    if path is None:
        return None
    update_driver.checked_sources(src, task)
    if path.is_file() and path.stat().st_size and path.stat().st_size % 4 == 0:
        return path
    path.parent.mkdir(parents=True, exist_ok=True)
    unrolls.check_space(root)
    with TemporaryDirectory(prefix='reference_', dir=str(out)) as temp:
        work = Path(temp)
        exe = work / 'dump'
        contraction = 'fast' if task['family'] == 'fc' else 'off'
        build.run(['cc', '-O2', '-fcommon', '-fno-fast-math', '-ffp-contract=' + contraction,
                   '-DDUMP_EXPECTED', '-DDATASETS=1', src / task['harness'],
                   src / task['family'] / task['cell'] / 'scalar.c', '-lm', '-o', exe], work / 'build.log')
        lines = subprocess.check_output([str(exe)], universal_newlines=True, timeout=180).splitlines()
        if 'DUMP DONE' not in lines:
            raise RuntimeError('reference failed for ' + task['cell'])
        data = bytes.fromhex(''.join(line[2:].strip() for line in lines if line.startswith('X ')))
        if not data or len(data) % 4:
            raise RuntimeError('bad reference size for ' + task['cell'])
        pending = work / 'expected.bin'
        pending.write_bytes(data)
        pending.replace(path)
    return path


def prepare(root, src, out):
    references, main, extra = {}, [], []
    sources = json.loads((src / 'sources.json').read_text())
    for tag in unrolls.VLEN:
        filename, expected = worker.BITSTREAMS[tag]
        if build.sha(worker.BITS / filename) != expected:
            raise RuntimeError('bitstream digest changed: ' + tag)
    for task in sources:
        main_tags = [tag for tag in unrolls.MAIN if supports(task, tag)]
        if not main_tags:
            continue
        if offline_reference(task):
            task['reference_key'] = expected_key(task)
        cell = task['cell']
        if cell not in references:
            references[cell] = build_reference(root, src, out, task)
        reference = references[cell]
        if reference is not None:
            task['expected_sha256'] = build.sha(reference)
        fields = dict(task, board_check=True, flow='pluto_coalesced_flow', binary_bytes='on demand')
        if task['variant'] == 'simple':
            with update_driver.temporary_image(root, src, out, task, reference) as (binary, image):
                package = binary.with_name('package.tar.gz')
                with tarfile.open(str(package), 'w:gz') as archive:
                    archive.add(str(binary), arcname='study.bin')
                if package.stat().st_size >= 12 << 20:
                    raise RuntimeError('transfer package too large for ' + cell)
                fields.update(image, preflight_package_bytes=package.stat().st_size)
            print('%s: baseline FPGA image checked' % cell, flush=True)
        main.extend(dict(fields, bitstream=tag) for tag in main_tags)
        extra.extend(dict(fields, bitstream=tag) for tag in unrolls.EXTRA if supports(task, tag))
    if not main:
        raise RuntimeError('empty non-convolution plan')
    worker.save(out / 'qualifying/tasks.json', main)
    worker.save(out / 'extra_candidates/tasks.json', extra)
    print('Prepared %d qualifying tasks and %d candidates for top-%d replay' %
          (len(main), len(extra), unrolls.TOP), flush=True)


def select_extra(out, runs):
    main = json.loads((out / 'qualifying/tasks.json').read_text())
    candidates = json.loads((out / 'extra_candidates/tasks.json').read_text())
    ranks, selected, images = defaultdict(list), set(), {}
    for task in main:
        path = baselines.result_path(runs, task)
        result = json.loads(path.read_text())
        measured = result['task']
        if measured['hashes'] != task['hashes'] or measured.get('expected_sha256') != task.get('expected_sha256'):
            raise RuntimeError('qualifying FPGA sources differ: ' + str(path))
        if result['result'] != 'PASS':
            continue
        key = task['cell'], task['variant']
        image = {key: measured[key] for key in ('binary_bytes', 'binary_md5', 'binary_sha256')}
        if images.setdefault(key, image) != image or (
                'binary_sha256' in task and task['binary_sha256'] != image['binary_sha256']):
            raise RuntimeError('qualifying FPGA image differs: ' + str(path))
        if task['variant'] == 'simple':
            selected.add(key)
        elif result.get('total'):
            ranks[task['cell'], task['bitstream']].append((result['total'], task['variant']))
    for (cell, _), measured in ranks.items():
        selected.update((cell, variant) for _, variant in sorted(measured)[:unrolls.TOP])
    replay = []
    for task in candidates:
        key = task['cell'], task['variant']
        if key in selected:
            replay.append(dict(task, **images[key]))
    worker.save(out / 'extra/tasks.json', replay)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    options = parser.add_mutually_exclusive_group()
    options.add_argument('--prepare', action='store_true')
    options.add_argument('--execute', action='store_true')
    parser.add_argument('--timeout', type=int, default=90)
    args = parser.parse_args()
    root = args.root.resolve()
    src, out, runs = (root / part / 'nonconv' for part in ('src', 'out', 'runs'))
    out.mkdir(parents=True, exist_ok=True)
    unrolls.file_limit()
    if args.prepare:
        prepare(root, src, out)

    def expected_for(task):
        path = reference_path(out, task)
        if path is not None and build.sha(path) != task['expected_sha256']:
            raise RuntimeError('reference changed for ' + task['cell'])
        return path

    def phase(name):
        update_driver.run_worker(root, src, out / name, runs, args.session, args.timeout, args.execute, expected_for)

    phase('qualifying')
    if args.execute:
        if (runs / 'STOP').exists():
            return
        select_extra(out, runs)
        phase('extra')
    else:
        phase('extra_candidates')


if __name__ == '__main__':
    main()
