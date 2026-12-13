#!/usr/bin/env python3
"""Validate and run the paired full-reduction fwd/FLAT experiment on coroni."""

import argparse
import fcntl
import json
from pathlib import Path
from tempfile import TemporaryDirectory

import build
import run_baselines as baselines
import run_unrolls as unrolls
import worker_coroni as worker


CELL = 'fwd/FLAT'
BRANCH = 'flat_full_reduction'
LAYERS = ('conv1_2', 'conv2_2', 'conv2_1')


class FlatSweep(unrolls.Sweep):
    def __init__(self, root, session, layer):
        self.root, self.session, self.layer = root, session, layer
        self.src = root / 'src' / BRANCH / layer
        self.out = root / 'out' / BRANCH / layer
        self.runs = root / 'runs' / BRANCH / layer
        self.work = self.out / 'unroll_sweep'
        self.work.mkdir(parents=True, exist_ok=True)
        self.worker_init = worker.Board
        build.CELLS = {CELL: build.cell_table(*build.LAYERS[layer])[CELL]}
        build.LAYER[0] = layer
        self.rows = {(CELL, row['variant']): row for row in build.rows(self.src, CELL)}
        self.expected = {}

    def validate(self):
        expected = self.reference(CELL)
        archived = self.root / 'out' / self.layer / 'expected' / CELL.replace('/', '__')
        original = {build.sha(path) for path in archived.glob('*/expected.bin')}
        if build.sha(expected) not in original:
            raise RuntimeError('full reduction reference differs from original for ' + self.layer)
        # Retain the expected blob and provenance. The dump program has already produced the reference.
        baselines.reclaim(expected.parent, {'dump.elf', 'h.o', 'k.o', 'r.o'})
        validation = []
        for tag in unrolls.VLEN:
            validation.append(self.spike(CELL, self.rows[CELL, 'simple'], tag))
        for mode in ('plain', 'sc', 'sp'):
            candidates = [row for (_, variant), row in self.rows.items()
                          if variant != 'simple' and row['schedule'] == mode]
            for tag in unrolls.MAIN:
                available = [row for row in candidates if unrolls.supports(row, tag)]
                row = max(available, key=lambda row: (int(row['lmul']), row['variant']))
                validation.append(self.spike(CELL, row, tag))
        with TemporaryDirectory(prefix='fpga_check_', dir=str(self.work)) as tmp:
            unrolls.check_space(self.root)
            image = build.fpga_image(self.src, Path(tmp), CELL, self.rows[CELL, 'simple'], expected)
        worker.save(self.work / 'validation.json', dict(spike=validation, binary_sha256=image['binary_sha256']))
        print('%s: original reference matches, %d Spike PASS, FPGA image verified'
              % (self.layer, len(validation)), flush=True)

    def run(self):
        simple = [dict(cell=CELL, variant='simple', bitstream=tag) for tag in unrolls.MAIN]
        self.execute('full_reduction_simple', simple, 45)
        for task in simple:
            status = json.loads(baselines.result_path(self.runs, task).read_text())
            if status['result'] != 'PASS':
                raise RuntimeError('%s baseline %s: %s' % (self.layer, task['bitstream'], status['result']))
            task['binary_md5'] = status['task']['binary_md5']
        worker.save(self.out / 'tasks.json', simple)
        qualifiers = self.qualifying_tasks()
        self.execute('qualifying_main', qualifiers, 45)
        selected = self.selected_tasks(qualifiers)
        worker.save(self.work / 'selection.json', selected)
        self.execute('extra_main', selected, 45)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    parser.add_argument('--execute', action='store_true', help='queue board runs after validation')
    args = parser.parse_args()
    root = args.root.resolve()
    unrolls.file_limit()
    for layer in LAYERS:
        FlatSweep(root, args.session, layer).validate()
    if args.execute:
        print('Validated all layers. Waiting for the existing sweep lock.', flush=True)
        with (root / 'runs' / 'baseline_driver.lock').open('a') as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            for layer in LAYERS:
                if (root / 'runs' / layer / 'STOP').exists():
                    raise RuntimeError('FPGA sweep was paused with STOP')
            for layer in LAYERS:
                FlatSweep(root, args.session, layer).run()
        print('DONE', flush=True)


if __name__ == '__main__':
    main()
