#!/usr/bin/env python3
"""Measure coalesced unrolls, then replay each cell's top 40 on the two extra bitstreams."""

import fcntl
import json
from pathlib import Path
import re
import resource
import sys
from tempfile import TemporaryDirectory

import build
import run_baselines as baselines
import worker_coroni as worker


MAIN = {'L2_V1024': 1024, 'L4_V2048': 2048}
EXTRA = {'L2_V2048': 2048, 'L4_V4096': 4096}
VLEN = dict(MAIN, **EXTRA)
HEAVY = 'dWeights_pluto_order/NCHW'
TOP = 40
FILE_LIMIT = 128 << 20
BUILD_RESERVE = 8 * FILE_LIMIT


def supports(row, tag):
    return str(VLEN[tag]) in (row['maximal_vlens'] or '512 1024 2048 4096').split()


def file_limit():
    _, hard = resource.getrlimit(resource.RLIMIT_FSIZE)
    resource.setrlimit(resource.RLIMIT_FSIZE, (FILE_LIMIT, hard))


def check_space(root):
    if baselines.check_space(root) + BUILD_RESERVE + baselines.TRANSFER_RESERVE >= baselines.LIMIT:
        raise RuntimeError('not enough of the 10 GB sweep budget for one build and its transfers')


def save_build_error(work, target):
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open('w') as stream:
        for log in sorted(Path(work).rglob('*.log')):
            if log.stat().st_size:
                stream.write('%s\n%s\n' % (log.relative_to(work), log.read_text(errors='replace')[-6000:]))


class Sweep:
    def __init__(self, root, session, layer):
        self.root, self.session, self.layer = root, session, layer
        self.src = root / 'src' / layer
        self.out = root / 'out' / layer
        self.runs = root / 'runs' / layer
        self.work = self.out / 'unroll_sweep'
        self.work.mkdir(exist_ok=True)
        self.worker_init = worker.Board
        build.check_layer(self.src, layer)
        build.CELLS = {c: v for c, v in build.cell_table(*build.LAYERS[layer]).items()
                       if (self.src / c / 'measurements.csv').is_file()}
        build.LAYER[0] = layer
        self.rows = {(c, r['variant']): r for c in build.CELLS if not c.startswith('fwd_fused')
                     for r in build.rows(self.src, c)
                     if c not in baselines.REDUCTIONS or r['variant'] == 'simple' or r['schedule'] == 'grouped_sp'}
        self.expected = {}

    def reference(self, cell):
        if cell not in self.expected:
            check_space(self.root)
            self.expected[cell] = build.make_expected(self.src, self.out, cell)
        return self.expected[cell]

    def spike(self, cell, row, tag):
        expected = self.reference(cell)
        _, bundle = build.source_bundle(self.src, cell, row['source'])
        key = build.expected_meta(expected)['expected_key']
        variant, vlen = row['variant'], VLEN[tag]
        cache = self.work / 'spike' / cell.replace('/', '__') / (variant + '_v%d.json' % vlen)
        if cache.exists():
            result = json.loads(cache.read_text())
            if result['source_bundle_sha256'] == bundle and result['expected_key'] == key:
                return result
        check_space(self.root)
        with TemporaryDirectory(prefix='verify_', dir=str(self.work)) as tmp:
            try:
                result = build.spike_check(self.src, Path(tmp), cell, row, expected, vlen)
            except Exception:
                save_build_error(tmp, cache.with_suffix('.log'))
                raise
            log = Path(result.pop('log')).read_text()
            match = re.search(r'^RESULT .*?\bcounter=(\d+)', log, re.M)
            if not (result['check'] and result['bad'] == '0' and match):
                raise RuntimeError('Spike failed for %s / %s / %s: %s' % (cell, variant, tag, log[-1200:]))
            result['counter'] = int(match[1])
            worker.save(cache, result)
        return result

    def baseline_results(self):
        audited = json.loads((self.out / 'tasks.json').read_text())
        for task in audited:
            if task['bitstream'] in MAIN:
                p = baselines.result_path(self.runs, task)
                if not p.is_file():
                    raise RuntimeError('baseline sweep has not finished: ' + str(p))
                result = json.loads(p.read_text())
                if result['task']['binary_sha256'] != task['binary_sha256']:
                    raise RuntimeError('baseline image differs: ' + str(p))

    def qualifying_tasks(self):
        tasks = [dict(cell=c, variant=v, bitstream=tag) for (c, v), row in self.rows.items() if v != 'simple'
                 for tag in MAIN if supports(row, tag)]
        for tag in MAIN:
            heavy = [t for t in tasks if t['cell'] == HEAVY and t['bitstream'] == tag]
            if len(heavy) > 10:
                heavy.sort(key=lambda t: (self.spike(HEAVY, self.rows[HEAVY, t['variant']], tag)['counter'],
                                          t['variant']))
                rejected = {t['variant'] for t in heavy[10:]}
                tasks = [t for t in tasks if not (t['cell'] == HEAVY and t['bitstream'] == tag
                                                  and t['variant'] in rejected)]
        return tasks

    def selected_tasks(self, qualifying):
        ranked = {}
        for t in qualifying:
            result = json.loads(baselines.result_path(self.runs, t).read_text())
            cell, variant, tag = t['cell'], t['variant'], t['bitstream']
            if result['result'] not in ('PASS', 'NO_CHECK') or not result.get('total'):
                continue
            measured = result['task']
            source = self.rows[cell, variant]['source']
            _, bundle = build.source_bundle(self.src, cell, source)
            if measured['source_bundle_sha256'] != bundle:
                raise RuntimeError('qualifying source changed since its FPGA measurement: %s / %s' % (cell, variant))
            ranked.setdefault((cell, tag), []).append((result['total'], variant, measured['binary_md5']))
        picks = {}
        for (cell, tag), results in sorted(ranked.items()):
            for rank, (_, variant, md5) in enumerate(sorted(results)[:TOP], 1):
                chosen = picks.setdefault((cell, variant), dict(md5=md5, ranks=[]))
                if chosen['md5'] != md5:
                    raise RuntimeError('variant had different binaries on the qualifying bitstreams')
                chosen['ranks'].append('%s#%d' % (tag, rank))
        for task in json.loads((self.out / 'tasks.json').read_text()):
            cell = task['cell']
            if task['bitstream'] in MAIN and (cell, 'simple') in self.rows:
                saved = json.loads(baselines.result_path(self.runs, task).read_text())
                if saved['result'] == 'PASS':
                    picks.setdefault((cell, 'simple'), dict(md5=task['binary_md5'], ranks=['baseline']))
        return [dict(cell=c, variant=v, bitstream=tag, measured_md5=x['md5'], rank=x['ranks'])
                for (c, v), x in sorted(picks.items()) for tag in EXTRA if supports(self.rows[c, v], tag)]

    def execute(self, label, tasks, timeout):
        if not tasks:
            return
        directory = self.work / label
        worker.save(directory / 'tasks.json', tasks)
        missing = [t for t in tasks if not baselines.result_path(self.runs, t).is_file()]
        print('%s %s: %d pending of %d' % (self.layer, label, len(missing), len(tasks)), flush=True)
        if not missing:
            return
        if (self.runs / 'STOP').exists():
            raise RuntimeError('paused by STOP file')
        sweep = self

        class BuildOnDemand(self.worker_init):
            temporary = None

            def cleanup(self):
                if self.temporary is not None:
                    self.temporary.cleanup()
                    self.temporary = None

            def stage(self, task, run_dir):
                self.cleanup()
                cell, variant = task['cell'], task['variant']
                row = sweep.rows[cell, variant]
                if 'measured_md5' in task or cell in baselines.REDUCTIONS:
                    sweep.spike(cell, row, task['bitstream'])
                expected = sweep.reference(cell)
                check_space(sweep.root)
                self.temporary = TemporaryDirectory(prefix='image_', dir=str(sweep.work))
                try:
                    image = build.fpga_image(sweep.src, Path(self.temporary.name), cell, row, expected)
                    if image['binary_md5'] != task.get('measured_md5', image['binary_md5']):
                        raise RuntimeError('rebuilt binary differs from the measured one: %s / %s' % (cell, variant))
                    task.update(image)
                    return super().stage(task, run_dir)
                except BaseException:
                    save_build_error(self.temporary.name, run_dir / 'build_error.log')
                    self.cleanup()
                    raise
                finally:
                    baselines.reclaim(run_dir, {'payload.bin', 'package.tar.gz'})

            def run(self, task, binary, run_dir, seconds):
                try:
                    return super().run(task, binary, run_dir, seconds)
                finally:
                    self.cleanup()

        saved = sys.argv
        worker.Board = BuildOnDemand
        try:
            sys.argv = ['worker_coroni.py', '--build', str(directory), '--runs', str(self.runs),
                        '--session', self.session, '--tags', ','.join(VLEN), '--timeout', str(timeout), '--execute']
            worker.main()
        finally:
            worker.Board = self.worker_init
            sys.argv = saved
        if any(not baselines.result_path(self.runs, t).is_file() for t in missing):
            raise RuntimeError('worker stopped before completing ' + label)

    def reductions(self, label, tasks):
        archive = self.runs / (label + '_timeout35s')

        def archived(task):
            path = baselines.result_path(self.runs, task)
            return archive / path.relative_to(self.runs).parent

        first = [t for t in tasks if not archived(t).exists()]
        self.execute(label, first, 35)
        for task in first:
            row = self.rows[task['cell'], task['variant']]
            p = baselines.result_path(self.runs, task)
            status = json.loads(p.read_text())
            if row['us'] == '1' and status['result'] == 'TIMEOUT' and status.get('started'):
                dest = archived(task)
                dest.parent.mkdir(parents=True, exist_ok=True)
                p.parent.rename(dest)
        self.execute(label + '_rerun75', [t for t in tasks if archived(t).exists()], 75)

    def run(self):
        self.baseline_results()
        qualifiers = self.qualifying_tasks()
        self.execute('qualifying_main', [t for t in qualifiers if t['cell'] not in (*baselines.REDUCTIONS, HEAVY)], 30)
        self.execute('qualifying_heavy', [t for t in qualifiers if t['cell'] == HEAVY], 300)
        self.reductions('qualifying_reduction', [t for t in qualifiers if t['cell'] in baselines.REDUCTIONS])
        selected = self.selected_tasks(qualifiers)
        worker.save(self.work / 'selection.json', selected)
        self.execute('extra_main', [t for t in selected if t['cell'] not in (*baselines.REDUCTIONS, HEAVY)], 30)
        self.execute('extra_heavy', [t for t in selected if t['cell'] == HEAVY], 300)
        self.execute('extra_reduction_simple', [t for t in selected if t['cell'] in baselines.REDUCTIONS
                                                and t['variant'] == 'simple'], 300)
        self.reductions('extra_reduction_unrolls', [t for t in selected if t['cell'] in baselines.REDUCTIONS
                                                   and t['variant'] != 'simple'])


def main():
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--session', required=True)
    args = parser.parse_args()
    root = args.root.resolve()
    file_limit()
    with (root / 'runs' / 'baseline_driver.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        for layer in baselines.LAYERS:
            Sweep(root, args.session, layer).run()
        print('DONE', flush=True)


if __name__ == '__main__':
    main()
