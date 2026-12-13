#!/usr/bin/env python3
"""Move the runs that never started out of runs/, so that the worker runs them again (Python 3.6, run from a layer dir).

    python3 ../scripts/archive_not_started.py --runs runs --dest runs/not_started_20261208 [--dry]

2026-12-08 (user): on the noprobes_20261202 bitstreams (L2_V2048, L4_V4096) the CVA6 stopped starting binaries for
hours (no VLEN= line, TIMEOUT/TRAP/INCOMPLETE with started=False), through PL reprogramming, until a PS reboot. Those
results say nothing about the kernel. They are moved to --dest/<tag>/<run> (kept as evidence) and run again. A run
whose kernel started is never moved: its TIMEOUT stays (no-retry rule).
"""
import argparse, json, shutil
from pathlib import Path

TAGS = ('L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L2_V2048', 'L4_V4096')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--runs', type=Path, required=True); ap.add_argument('--dest', type=Path, required=True)
    ap.add_argument('--dry', action='store_true')
    a = ap.parse_args()
    moved = {}
    for tag in TAGS:
        for sp in sorted((a.runs / tag).glob('*/status.json')):
            s = json.loads(sp.read_text())
            if s['result'] in ('TIMEOUT', 'TRAP', 'INCOMPLETE') and not s.get('started'):
                key = (tag, s['task']['cell'], s['result']); moved[key] = moved.get(key, 0) + 1
                if not a.dry:
                    dst = a.dest / tag / sp.parent.name
                    dst.parent.mkdir(parents=True, exist_ok=True)
                    shutil.move(str(sp.parent), str(dst))
    print('%s %d runs that never started:' % ('would move' if a.dry else 'moved', sum(moved.values())))
    for k, v in sorted(moved.items()):
        print('  %-9s %-30s %-10s %d' % (k + (v,)))


if __name__ == '__main__':
    main()
