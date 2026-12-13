#!/usr/bin/env python3
"""Collect pluto_coalesced_flow board runs of one layer from coroni into CSV files (explicit source and destination).

    python3 experiments/pluto_coalesced_flow/conv2_2_board/collect.py --layer conv2_2 [--no-fetch] [--no-update-cells]
        [--remote coroni:pluto_work_runs/<root>/runs/] [--spike-files out/spike_all.json,...]
        [--out results/pluto_coalesced_flow/<layer>] [--cells conv/pluto_coalesced_flow/minivggnet/<layer>]
        [--tags L2_V1024,...] [--label runs]

Reuses the row logic of experiments/pluto_flow/conv2_2_board/collect.py (same status.json / result.txt parsing, same
columns) but never touches the pluto_flow destinations: --remote, --out and --cells must be coalesced-flow paths.

Spike verdicts (2026-12-10 audit): a verdict of spike_*.json is moved to a board row only when cell, variant, VLEN,
the kernel source sha256, the source bundle sha256 (kernel + scalar + harness + headers), the harness sha256, the
expected blob sha256 and its cache key are all equal to the ones of the image that ran (status.json task). A verdict
with the same variant name but another revision is not moved (spike column empty, spike_match=other_revision).
Extra columns: source/tiled/schedule/binary sha256, flow, expected_key, spike_match, source_current (the kernel
source of the run is the current file of the cell table) and timing_note.
"""
import argparse, csv, hashlib, importlib.util, json, subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
spec = importlib.util.spec_from_file_location('old_collect', ROOT / 'experiments/pluto_flow/conv2_2_board/collect.py')
old = importlib.util.module_from_spec(spec); spec.loader.exec_module(old)

LAYERS = ('conv2_2', 'conv2_1', 'conv1_2', 'conv1_1')
REMOTES = {'conv2_2': 'coroni:pluto_work_runs/pluto_coalesced_conv2_2_20261210/runs/'}
EXTRA = ['source_sha256', 'tiled_sha256', 'schedule_sha256', 'binary_sha256', 'flow', 'expected_key']
IDENTITY = ('source_sha256', 'source_bundle_sha256', 'harness_sha256', 'expected_sha256', 'expected_key')
COLUMNS = EXTRA + ['spike_match', 'source_current', 'timing_note']


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def spike_entries(directory):
    """(cell, variant, vlen) -> list of Spike results (several revisions may share a variant name)."""
    entries = {}
    for path in sorted(directory.glob('*.json')):
        for r in json.loads(path.read_text()):
            entries.setdefault((r['cell'], r['variant'], int(r['vlen'])), []).append(r)
    return entries


def spike_verdict(task, vlen, entries):
    """(verdict, match) for one board task: the verdict only of a Spike check of the same revision."""
    candidates = entries.get((task['cell'], task['variant'], vlen), [])
    if not candidates:
        return '', 'none'
    same = [r for r in candidates if all(r.get(k) and r.get(k) == task.get(k) for k in IDENTITY)]
    if not same:
        return '', 'other_revision'
    ok = all(r.get('check') and str(r.get('bad')) == '0' for r in same)
    return ('PASS' if ok else 'FAIL'), 'same_revision'


def timing_note(row):
    if row['op'] == 'dInput' and row['timing_scope'] == 'prepacked' and row['packing_cycles'] in (0, '0'):
        return 'packing_cycles=0: weight packing ran inside padding and total (.got cleared with .bss)'
    return ''


def fetch_spike(remote, files, destination):
    destination.mkdir(parents=True, exist_ok=True)
    host, path = remote.split(':', 1)
    base = path.rsplit('/runs/', 1)[0]
    for f in files:
        subprocess.run(['rsync', '-a', '%s:%s/%s' % (host, base, f), str(destination / f.replace('/', '__'))], check=False)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--layer', default='conv2_2', choices=LAYERS)
    ap.add_argument('--no-fetch', action='store_true')
    ap.add_argument('--no-update-cells', action='store_true')
    ap.add_argument('--remote', default='')
    ap.add_argument('--spike-files', default='out/spike_all.json')
    ap.add_argument('--out', type=Path)
    ap.add_argument('--cells', type=Path)
    ap.add_argument('--tags', default='L2_V1024,L4_V2048,L2_V4096')
    ap.add_argument('--label', default='runs')
    a = ap.parse_args()
    a.remote = a.remote or REMOTES.get(a.layer, '')
    a.out = a.out or ROOT / 'results/pluto_coalesced_flow' / a.layer
    a.cells = a.cells or ROOT / 'conv/pluto_coalesced_flow/minivggnet' / a.layer
    assert a.remote, 'no run root of %s yet: pass --remote' % a.layer
    assert 'pluto_coalesced' in a.remote and 'pluto_coalesced' in str(a.out) and 'pluto_coalesced' in str(a.cells), \
        'source, destination and cell tables must all be coalesced-flow paths'
    assert a.layer in a.remote and a.layer in str(a.out) and str(a.cells).rstrip('/').endswith(a.layer), \
        'remote, destination and cells must belong to --layer'
    old.LAYER, old.REMOTE, old.OUT, old.CELLS = a.layer, a.remote, a.out, a.cells
    tags = a.tags.split(',')
    spike_dir = a.out / 'spike'
    if not a.no_fetch:
        old.fetch(a.out / 'fpga' / a.label, a.remote, tags)
        fetch_spike(a.remote, [f for f in a.spike_files.split(',') if f], spike_dir)
    data = old.rows([(a.out / 'fpga' / a.label, tags)], {})       # verdicts are matched below, by hash
    entries = spike_entries(spike_dir)
    for r in data:       # link every measurement to the binary and the source that ran
        task = json.loads((ROOT / r['evidence'] / 'status.json').read_text())['task']
        for k in EXTRA:
            r[k] = task.get(k, '')
        r['spike'], r['spike_match'] = spike_verdict(task, old.vlen_of(task['bitstream']), entries)
        current = a.cells / task['cell'] / task['source']
        r['source_current'] = current.exists() and sha(current) == task.get('source_sha256')
        r['timing_note'] = timing_note(r)
    a.out.mkdir(parents=True, exist_ok=True)
    with (a.out / 'fpga_measurements.csv').open('w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=old.FIELDS + COLUMNS, lineterminator='\n'); w.writeheader(); w.writerows(data)
    if not a.no_update_cells:
        stale = [r for r in data if not r['source_current']]
        assert not stale, '%d runs are of another source revision than the cell table (e.g. %s %s)' % (
            len(stale), stale[0]['cell'], stale[0]['variant'])
        by_cell = {}
        for r in data:
            by_cell.setdefault(r['cell'], {}).setdefault(r['variant'], []).append(r)
        for path in sorted(a.cells.glob('**/measurements.csv')):
            cell = str(path.parent.relative_to(a.cells))
            n = old.update_cell(path, by_cell.get(cell, {}))
            if n:
                print('%-30s %4d measured rows' % (cell, n))
    counts = {}
    for r in data:
        counts[(r['arch'], r['status'])] = counts.get((r['arch'], r['status']), 0) + 1
    print('runs:', len(data), ' '.join('%s/%s=%d' % (k[0], k[1], v) for k, v in sorted(counts.items())))
    print('spike matches:', {m: sum(1 for r in data if r['spike_match'] == m) for m in ('same_revision', 'other_revision', 'none')})
    print('wrote', a.out / 'fpga_measurements.csv')


if __name__ == '__main__':
    main()
