#!/usr/bin/env python3
"""Move the TIMEOUT runs of tasks that should not hang out of runs/, so that the worker runs them again with a longer
timeout (Python 3.6, run from the run root).

    python3 scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261204 --below 75

2026-12-04 (user): the grouped_sp reductions run with a 35 s timeout. A grouped variant with us>=2 hangs on the board,
but one with us=1 does not, and on conv2_2 NCHW L2_V1024 two of them took 39 s. A TIMEOUT of a us=1 task whose timeout
was below --below is therefore moved to --dest (kept as evidence, like runs/timeout8s_20261203) and run again.
"""
import argparse, json, re, shutil
from pathlib import Path


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--build', type=Path, required=True); ap.add_argument('--runs', type=Path, required=True)
    ap.add_argument('--dest', type=Path, required=True); ap.add_argument('--below', type=int, required=True)
    a = ap.parse_args()
    moved = []
    for t in json.loads((a.build / 'tasks.json').read_text()):
        if int(re.search(r'_us(\d+)', t['variant']).group(1)) != 1:
            continue                                              # us>=2: known hang, keep the TIMEOUT
        d = a.runs / t['bitstream'] / (t['cell'].replace('/', '__') + '__' + t['variant'])
        sp = d / 'status.json'
        if not sp.exists():
            continue
        s = json.loads(sp.read_text())
        if s['result'] == 'TIMEOUT' and int(s.get('timeout_seconds') or 0) < a.below:
            dst = a.dest / t['bitstream'] / d.name
            dst.parent.mkdir(parents=True, exist_ok=True)
            shutil.move(str(d), str(dst)); moved.append(str(dst))
    print('moved %d TIMEOUT runs of us=1 tasks (timeout < %d s):' % (len(moved), a.below))
    for m in moved:
        print('  ', m)


if __name__ == '__main__':
    main()
