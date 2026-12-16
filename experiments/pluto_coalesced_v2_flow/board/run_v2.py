#!/usr/bin/env python3
"""Board runs of pluto_coalesced_v2_flow on coroni (plan: ~/pluto_work/todo/coalesced_v2). Python 3.6 (coroni).

    python3 -Bu scripts/run_v2.py --root RUN_ROOT --session 36487.pts-2.coroni --tasks RUN_ROOT/tasks_v2.json [--execute]

Same build, Spike, worker and timed scope as the v1 sweep (experiments/pluto_coalesced_flow/conv2_2_board:
build.py, run_unrolls.Sweep, worker_coroni.py; unchanged copies in scripts/). Only the task list differs: it is
written on the workstation by make_tasks.py, one row per (layer, cell, variant, bitstream, stage).

Stages, in order:
  slide_test  a few horizontal dWeights grouped_alt kernels with vfslide1down under tu (75 s). If one of them does not
              finish, runs/SLIDE_HANG is written and the reduction stage keeps only the variants with us = 1 (no slides).
  main        fwd / dInput / dW NHWC selections (30 s)
  flat        fwd/FLAT one reduction pass (45 s)
  reduction   all horizontal dWeights grouped_alt variants (35 s, then every TIMEOUT once more with 75 s)
--retry-timeouts SECONDS reruns, once, only the TIMEOUT tasks of the given list (used for the L4 NCHW main timeouts).
Every horizontal dWeights kernel is checked on Spike (same source, same VLEN) before it runs (NO_CHECK on the board),
as in v1. Results: runs/<layer>/<bitstream>/<cell>__<variant>/status.json (packing and total_with_packing included).
"""

import argparse
import fcntl
import json
from pathlib import Path

import build
import run_baselines as baselines
import run_unrolls as unrolls
import worker_coroni as worker

STAGES = (('slide_test', 75), ('main', 30), ('flat', 45), ('reduction', 35))


class V2Sweep(unrolls.Sweep):
    def __init__(self, root, session, layer):
        self.root, self.session, self.layer = root, session, layer
        self.src = root / 'src' / layer
        self.out = root / 'out' / layer
        self.runs = root / 'runs' / layer
        self.work = self.out / 'v2'
        self.work.mkdir(parents=True, exist_ok=True)
        self.worker_init = worker.Board
        build.check_layer(self.src, layer)
        build.CELLS = {c: v for c, v in build.cell_table(*build.LAYERS[layer]).items()
                       if (self.src / c / 'measurements.csv').is_file()}
        build.LAYER[0] = layer
        self.rows = {(c, r['variant']): r for c in build.CELLS for r in build.rows(self.src, c)}
        self.expected = {}

    def check(self, tasks):
        for task in tasks:
            row = self.rows.get((task['cell'], task['variant']))
            if row is None:
                raise RuntimeError('%s: no %s / %s in measurements.csv' % (self.layer, task['cell'], task['variant']))
            if not unrolls.supports(row, task['bitstream']):
                raise RuntimeError('%s: %s / %s does not run at %s' % (self.layer, task['cell'], task['variant'],
                                                                         task['bitstream']))

    def status(self, task):
        path = baselines.result_path(self.runs, task)
        return json.loads(path.read_text())['result'] if path.is_file() else None

    def retry_timeouts(self, label, tasks, seconds):
        archive = self.runs / (label + '_first_timeout')
        again = []
        for task in tasks:
            path = baselines.result_path(self.runs, task)
            if path.is_file() and json.loads(path.read_text())['result'] == 'TIMEOUT':
                dest = archive / path.relative_to(self.runs).parent
                dest.parent.mkdir(parents=True, exist_ok=True)
                path.parent.rename(dest)
                again.append(task)
            elif not path.is_file() and (archive / path.relative_to(self.runs)).is_file():
                again.append(task)   # archived by an earlier retry that stopped before running it (2026-12-15 13:36)
        self.execute(label + '_rerun%d' % seconds, again, seconds)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    parser.add_argument('--tasks', required=True, type=Path)
    parser.add_argument('--execute', action='store_true')
    parser.add_argument('--retry-timeouts', type=int, metavar='SECONDS',
                        help='only rerun, once, the tasks of the list whose status.json says TIMEOUT (first result '
                             'archived under runs/<layer>/retry_first_timeout)')
    args = parser.parse_args()
    root = args.root.resolve()
    unrolls.file_limit()
    tasks = json.loads(args.tasks.read_text())
    layers = sorted({t['layer'] for t in tasks})
    for layer in layers:
        V2Sweep(root, args.session, layer).check([t for t in tasks if t['layer'] == layer])
    counts = {}
    for t in tasks:
        counts[t['stage']] = counts.get(t['stage'], 0) + 1
    print('tasks: %s' % ', '.join('%s %d' % (s, counts.get(s, 0)) for s, _ in STAGES), flush=True)
    if not args.execute:
        return
    (root / 'runs').mkdir(exist_ok=True)
    with (root / 'runs' / 'v2_driver.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if args.retry_timeouts:
            for layer in layers:
                selected = [dict(cell=t['cell'], variant=t['variant'], bitstream=t['bitstream'])
                            for t in tasks if t['layer'] == layer]
                V2Sweep(root, args.session, layer).retry_timeouts('retry', selected, args.retry_timeouts)
            print('DONE', flush=True)
            return
        for stage, seconds in STAGES:
            for layer in layers:
                selected = [dict(cell=t['cell'], variant=t['variant'], bitstream=t['bitstream'])
                            for t in tasks if t['layer'] == layer and t['stage'] == stage]
                if stage == 'reduction' and (root / 'runs' / 'SLIDE_HANG').exists():
                    sweep = V2Sweep(root, args.session, layer)
                    selected = [t for t in selected if sweep.rows[t['cell'], t['variant']]['us'] == '1']
                if not selected:
                    continue
                sweep = V2Sweep(root, args.session, layer)
                sweep.execute(stage, selected, seconds)
                if stage == 'reduction':
                    sweep.retry_timeouts(stage, selected, 75)
                if stage == 'slide_test':
                    hung = [t for t in selected if sweep.status(t) != 'NO_CHECK']
                    if hung:
                        (root / 'runs' / 'SLIDE_HANG').write_text(json.dumps(hung, indent=1) + '\n')
                        print('SLIDE_HANG: %s' % hung, flush=True)
            print('stage %s done' % stage, flush=True)
    print('DONE', flush=True)


if __name__ == '__main__':
    main()
