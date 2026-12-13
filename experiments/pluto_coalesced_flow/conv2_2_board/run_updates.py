#!/usr/bin/env python3
"""Prepare or resume the standalone Momentum SGD tasks using worker_coroni."""

import argparse
from contextlib import contextmanager
import fcntl
import json
from pathlib import Path
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory

import build
import run_baselines as baselines
import run_unrolls as unrolls
import worker_coroni as worker


TAGS = tuple(unrolls.VLEN)


def checked_sources(src, task):
    for name, sha in task['hashes'].items():
        if build.sha(src / name) != sha:
            raise RuntimeError('update source changed since staging: ' + name)


def make_image(src, task, work, expected=None):
    checked_sources(src, task)
    source = src / task['source']
    harness = src / task['harness'] if 'harness' in task else source.parent / 'harness/check.c'
    flags = build.flags(False)
    obj = work / 'k.o'
    check = work / 'h.o'
    build.run([build.CC] + flags + ['-c', source, '-o', obj], work / 'kernel.log')
    options = ['-DDATASETS=1', '-DVARIANT="%s"' % task['variant']]
    if expected is not None:
        options.append('-DHOST_EXPECTED')
    build.run([build.CC] + flags + options + ['-c', harness, '-o', check], work / 'harness.log')
    elf, binary = work / 'study.elf', work / 'study.bin'
    objects = [obj, check]
    if expected is not None:
        objects.append(build.blob_obj(expected, work, False))
    build.link(objects, elf, False, work / 'link.log')
    symbols = subprocess.check_output([str(build.NM), '-n', str(elf)], universal_newlines=True)
    addresses = {fields[-1]: int(fields[0], 16) for fields in (line.split() for line in symbols.splitlines())
                 if len(fields) == 3}
    if addresses.get('_stack_top') != 0x5ff00000 or addresses.get('timer', 0x4e000000) >= 0x4e000000:
        raise RuntimeError('unsafe update image layout for ' + task['cell'])
    build.run([build.OBJCOPY, '-O', 'binary', elf, binary], work / 'copy.log')
    return binary, dict(binary_bytes=binary.stat().st_size, binary_sha256=build.sha(binary),
                        binary_md5=build.md5(binary))


@contextmanager
def temporary_image(root, src, out, task, expected=None):
    unrolls.check_space(root)
    with TemporaryDirectory(prefix='update_image_', dir=str(out)) as temp:
        work = Path(temp)
        try:
            yield make_image(src, task, work, expected)
        except BaseException:
            log = out / 'build_errors' / (task['layer'] + '.log')
            unrolls.save_build_error(work, log)
            raise


def prepare(root, src, out):
    tasks = []
    sources = json.loads((src / 'sources.json').read_text())
    if not sources or len({task['cell'] for task in sources}) != len(sources):
        raise RuntimeError('missing or duplicate update cells')
    for tag in TAGS:
        filename, expected = worker.BITSTREAMS[tag]
        if build.sha(worker.BITS / filename) != expected:
            raise RuntimeError('bitstream digest changed: ' + tag)
    for task in sources:
        with temporary_image(root, src, out, task) as (binary, image):
            package = binary.with_name('package.tar.gz')
            with tarfile.open(str(package), 'w:gz') as archive:
                archive.add(str(binary), arcname='study.bin')
            package_bytes = package.stat().st_size
            if package_bytes >= 12 << 20:
                raise RuntimeError('update image exceeds the worker transfer limit: ' + task['cell'])
            tasks.extend(dict(task, **image, bitstream=tag, board_check=True, flow='pluto_coalesced_flow',
                              timing_scope='second_update', vlen=unrolls.VLEN[tag],
                              preflight_package_bytes=package_bytes) for tag in TAGS)
        print('%s: image checked for %d tasks' % (task['cell'], len(TAGS)), flush=True)
    worker.save(out / 'tasks.json', tasks)


def run_worker(root, src, out, runs, session, timeout, execute, expected_for=None):
    board_type = worker.Board

    class UpdateBoard(board_type):
        def cleanup(self):
            context = getattr(self, 'image_context', None)
            if context is not None:
                self.image_context = None
                context.__exit__(None, None, None)

        def stage(self, task, directory):
            self.cleanup()
            stable = {key: task[key] for key in ('binary_bytes', 'binary_sha256', 'binary_md5')
                      if 'binary_sha256' in task}
            try:
                expected = expected_for(task) if expected_for is not None else None
                context = temporary_image(root, src, out, task, expected)
                binary, image = context.__enter__()
                self.image_context = context
                if stable and image != stable:
                    raise RuntimeError('rebuilt image differs from the prepared update task: ' + task['cell'])
                task.update(image)
                return super().stage(dict(task, binary=str(binary)), directory)
            except BaseException:
                self.cleanup()
                raise
            finally:
                baselines.reclaim(directory, {'payload.bin', 'package.tar.gz'})

        def run(self, task, binary, directory, seconds):
            try:
                result = super().run(task, binary, directory, seconds)
                if 'total' not in result and 'kernel' in result:
                    result['total'] = result['kernel'] + result.get('packing', 0)
                return result
            finally:
                self.cleanup()

    args = ['worker_coroni.py', '--build', str(out), '--runs', str(runs), '--session', session,
            '--tags', ','.join(TAGS), '--timeout', str(timeout)]
    saved = sys.argv
    try:
        sys.argv = args + (['--execute'] if execute else [])
        if execute:
            tasks = json.loads((out / 'tasks.json').read_text())
            files = {}
            for task in tasks:
                for name, sha in task['hashes'].items():
                    if files.setdefault(name, sha) != sha:
                        raise RuntimeError('conflicting source hashes: ' + name)
            checked_sources(src, {'hashes': files})
            worker.Board = UpdateBoard
            with (root / 'runs' / 'baseline_driver.lock').open('a') as lock:
                fcntl.flock(lock, fcntl.LOCK_EX)
                worker.main()
        else:
            worker.main()
    finally:
        sys.argv, worker.Board = saved, board_type


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--prepare', action='store_true', help='build-check the images, write the task list and dry-run')
    mode.add_argument('--execute', action='store_true', help='run the prepared tasks once the board is free')
    parser.add_argument('--timeout', type=int, default=45)
    args = parser.parse_args()
    root = args.root.resolve()
    src, out, runs = (root / directory / 'updates' for directory in ('src', 'out', 'runs'))
    out.mkdir(parents=True, exist_ok=True)
    unrolls.file_limit()
    if args.prepare:
        prepare(root, src, out)
    run_worker(root, src, out, runs, args.session, args.timeout, args.execute)


if __name__ == '__main__':
    main()
