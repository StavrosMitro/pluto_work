#!/usr/bin/env python3
"""Recompute one summary TSV per sweep from the raw Pluto logs.

    summarize.py RUNS_ROOT OUT_DIR

RUNS_ROOT is the folder extracted from runs.tar.xz (or the original scratch
folder). Every directory that holds a Pluto 'log' and an 'rc' file is one run.
All fields come from the log itself; the TSVs written during the sweeps are
not used (two of them counted the band width wrongly).

Fields:
  run           path of the run directory under the sweep folder
  rc            exit code of polycc
  schedule      first T(S1) line = the step-1 schedule (before tiling)
  skew          yes if a schedule row combines iterators (e.g. 2c+r)
  band_dims     dimensions of the outermost tilable band, scalar dims included
  max_reuse_idx largest index written by get_dimensional_reuse (--debug line)
  oob           yes if max_reuse_idx >= band_dims (write past dimReuse)
  error         glibc / assertion message, if any
  tiled         T(S1) after tiling
"""
import re
import sys
from pathlib import Path

SWEEPS = ['skewflags', 'skewflags_c21', 'determine_free', 'determine_identity',
          'determine_free_12_22', 'determine_free_repo_nhwc', 'coeff_fix']
ERR = re.compile(r'corrupted size vs\. prev_size|double free or corruption[^\s]*|'
                 r'free\(\): invalid next size \(fast\)|Assertion .*|Segmentation fault')


def scalar_free(sched):
    return [d.strip() for d in sched.strip('()').split(',') if not re.fullmatch(r'\s*-?\d+\s*', d)]


def summarize(run):
    log = (run / 'log').read_text(errors='replace')
    lines = log.splitlines()
    rc = (run / 'rc').read_text().strip()
    scheds = [l[len('T(S1): '):] for l in lines if l.startswith('T(S1): ')]
    sched = scheds[0] if scheds else ''
    skew = 'yes' if any(re.search(r'\d[a-z]|[a-z]\s*[+-]\s*\d*[a-z]', d) for d in scalar_free(sched)) else 'no'
    band = ''
    for i, l in enumerate(lines):
        if 'Outermost tilable bands' in l and i + 1 < len(lines):
            m = re.match(r'\(([^)]*)\)', lines[i + 1])
            band = str(len(re.findall(r't\d+', m.group(1)))) if m else ''
            break
    idx = [int(x) for x in re.findall(r'Dimensional reuse of dimension (\d+):', log)]
    maxd = str(max(idx)) if idx else ''
    oob = 'yes' if band and maxd and int(maxd) >= int(band) else ('no' if band else '')
    err = ERR.search(log)
    tiled = ''
    for i, l in enumerate(lines):
        if 'After tiling' in l:
            tiled = next((x[len('T(S1): '):] for x in lines[i + 1:i + 3] if x.startswith('T(S1): ')), '')
            break
    return [rc, sched, skew, band, maxd, oob, err.group(0) if err else '', tiled]


def main():
    root, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    head = ['run', 'rc', 'schedule', 'skew', 'band_dims', 'max_reuse_idx', 'oob', 'error', 'tiled']
    for sweep in SWEEPS:
        if not (root / sweep).is_dir():
            continue
        runs = sorted(p.parent for p in (root / sweep).rglob('log') if (p.parent / 'rc').is_file())
        rows = ['\t'.join(head)] + ['\t'.join([str(r.relative_to(root / sweep))] + summarize(r)) for r in runs]
        (out / f'{sweep}.tsv').write_text('\n'.join(rows) + '\n')
        print(f'{sweep}: {len(runs)} runs')


if __name__ == '__main__':
    main()
