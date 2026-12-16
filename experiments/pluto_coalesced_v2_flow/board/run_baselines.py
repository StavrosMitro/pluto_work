#!/usr/bin/env python3
"""Resume the audited coalesced baselines on coroni and consume their images."""

import argparse
import fcntl
import json
from pathlib import Path
import subprocess
import sys
import time


LAYERS = ('conv2_2', 'conv2_1', 'conv1_2', 'conv1_1')
REDUCTIONS = ('dWeights_reduction_NCHW', 'dWeights_reduction_flat')
TAGS = 'L2_V1024,L4_V2048'
LIMIT = 10_000_000_000
# The worker stages two files per attempt and can archive retries before writing status.json.
TRANSFER_RESERVE = 2 * (12 << 20) * 32


def result_path(runs, task):
    return runs / task['bitstream'] / (task['cell'].replace('/', '__') + '__' + task['variant']) / 'status.json'


def reclaim(path, names):
    for file in path.rglob('*'):
        if file.name in names and file.is_file() and not file.is_symlink():
            file.unlink()


def check_space(root):
    size = 0
    for directory in (root / 'out', root / 'runs'):
        for file in directory.rglob('*'):
            if file.is_file():
                try:
                    size += file.stat().st_size
                except FileNotFoundError:
                    pass  # the worker may move an attempt into its recovery directory
    if size + TRANSFER_RESERVE >= LIMIT:
        raise RuntimeError('storage limit: %d bytes in out/ and runs/, %d reserved for transfers' %
                           (size, TRANSFER_RESERVE))
    return size


class Layer:
    def __init__(self, root, name):
        self.out = root / 'out' / name
        self.runs = root / 'runs' / name
        self.pending = {}
        self.images = {}
        for task in json.loads((self.out / 'tasks.json').read_text()):
            if task['variant'] != 'simple' or task['bitstream'] not in TAGS.split(','):
                continue
            binary = Path(task['binary']).resolve()
            expected = self.out / 'images' / task['cell'].replace('/', '__') / 'simple' / 'study.bin'
            if binary != expected or task.get('flow') != 'pluto_coalesced_flow' or task.get('layer') != name:
                raise ValueError('unexpected image in %s: %s' % (name, binary))
            self.images[binary] = binary.parent
            self.pending[result_path(self.runs, task)] = (binary, task['binary_sha256'])
        self.total = len(self.pending)
        self.reap()
        for binary, _ in self.pending.values():
            if not binary.is_file():
                raise FileNotFoundError(str(binary))

    def reap(self):
        for status, (binary, digest) in list(self.pending.items()):
            if not status.exists():
                continue
            if json.loads(status.read_text())['task']['binary_sha256'] != digest:
                raise ValueError('status refers to another image: %s' % status)
            reclaim(status.parent, {'payload.bin', 'package.tar.gz'})
            del self.pending[status]
        live = {binary for binary, _ in self.pending.values()}
        for binary in self.images.keys() - live:
            reclaim(self.images.pop(binary), {'study.bin', 'study.bin.gz', 'study.elf', 'h.o', 'k.o', 'r.o', 'blob.o'})
            print('released', binary, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    args = parser.parse_args()
    root = args.root.resolve()
    worker = root / 'scripts' / 'worker_coroni.py'
    if not worker.is_file() or not (worker.parent / 'memread').is_file():
        raise FileNotFoundError('worker and memread must be present in %s' % worker.parent)
    with (root / 'runs' / 'baseline_driver.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        print('initial storage bytes', check_space(root), flush=True)
        layers = {name: Layer(root, name) for name in LAYERS}
        for name, layer in layers.items():
            print('%s: %d/%d pending' % (name, len(layer.pending), layer.total), flush=True)
            for kind, selection, timeout in (
                ('main', '--exclude-cells', '90'), ('reduction', '--cells', '300')
            ):
                reduction = kind == 'reduction'
                if not any((path.parent.name.rsplit('__', 1)[0] in REDUCTIONS) == reduction
                           for path in layer.pending):
                    continue
                check_space(root)
                command = [sys.executable, '-u', str(worker), '--build', str(layer.out), '--runs', str(layer.runs),
                           '--session', args.session, '--tags', TAGS, '--variants', 'simple', '--timeout', timeout,
                           selection, ','.join(REDUCTIONS), '--execute']
                logfile = root / 'out' / ('stream_%s_%s.log' % (name, kind))
                print('starting', name, kind, logfile, flush=True)
                with logfile.open('a') as log:
                    proc = subprocess.Popen(command, cwd=str(root), stdout=log, stderr=subprocess.STDOUT)
                    try:
                        while proc.poll() is None:
                            layer.reap()
                            check_space(root)
                            time.sleep(3)
                    except BaseException:
                        # The worker finishes the current attempt and leaves the board in reset.
                        (layer.runs / 'STOP').touch()
                        proc.wait()
                        raise
                layer.reap()
                print('%s %s exit %d, storage %d bytes' % (name, kind, proc.returncode, check_space(root)), flush=True)
                if proc.returncode:
                    return proc.returncode
                if (layer.runs / 'STOP').exists():
                    return 0
            if layer.pending:
                raise RuntimeError('%s has unfinished tasks after the worker exited' % name)
        print('DONE', flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
