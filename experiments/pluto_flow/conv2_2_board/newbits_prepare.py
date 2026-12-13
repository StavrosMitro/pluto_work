#!/usr/bin/env python3
"""Prepare the L2_V2048 / L4_V4096 board runs (2026-12-07, user) on coroni (Python 3.6), from the run root.

    python3 scripts/newbits_prepare.py --layer conv1_1 --old ../pluto_flow_conv1_1_20261205 --sel scripts/newbits_selection.json
    python3 scripts/newbits_prepare.py --ops ../pluto_flow_ops_20261207 [--top 40]

conv layer (directory <layer>/):
- copies the measured root's src/, scripts/ (its own build.py) and out/expected/ (reference blobs);
- keeps in src/<cell>/measurements.csv only the selected variants (newbits_select.py: top --top of each measured
  bitstream per cell, union; full file kept as measurements_all.csv);
- rebuilds them with that build.py (same flags, harness, blob) and checks that every binary has the md5 that was
  measured on L2_V1024/L4_V2048/L2_V4096. Any difference stops here, before the board;
- writes out/tasks.json for L2_V2048 (VLEN 2048 in maximal_vlens) and L4_V4096 (VLEN 4096), and
  red_grouped_sp/tasks.json (the grouped_sp reductions, run with 35 s then 75 s as in the first sweep);
- deletes study.elf and *.o of the images (the board needs study.bin and its gzip only).
operators (directory operators/): the binaries of the ops sweep are used as they are (absolute paths, sha checked by
the worker). Selection: per cell, the --top best PASS (kernel cycles) of each measured bitstream, union, plus simple.
"""
import argparse, csv, json, shutil, subprocess, sys
from pathlib import Path

RED = ('dWeights_reduction_NCHW', 'dWeights_reduction_flat')
MEASURED = ['L2_V1024', 'L4_V2048', 'L2_V4096']
NEWTAG = {'L4_V2048': 'L2_V2048', 'L2_V4096': 'L4_V4096'}   # same VLEN (maximal_vlens rule)


def layer(a):
    d = Path(a.layer); old = Path(a.old); d.mkdir(exist_ok=True)
    sel = json.loads(Path(a.sel).read_text())[a.layer]
    for sub in ('src', 'scripts', 'out/expected'):
        if not (d / sub).exists():
            shutil.copytree(str(old / sub), str(d / sub), symlinks=True)
    for cell, vs in sel.items():
        f = d / 'src' / cell / 'measurements.csv'; full = f.with_name('measurements_all.csv')
        if not full.exists():
            shutil.copy2(str(f), str(full))
        with full.open() as h:
            r = csv.DictReader(h); keep = [x for x in r if x['variant'] in vs]; fields = r.fieldnames
        with f.open('w', newline='') as h:
            w = csv.DictWriter(h, fieldnames=fields); w.writeheader(); w.writerows(keep)
        assert {x['variant'] for x in keep} == set(vs), (cell, set(vs) - {x['variant'] for x in keep})
    build = (d / 'scripts/build.py').read_text()
    cmd = [sys.executable, 'scripts/build.py'] + (['--layer', a.layer] if "'--layer'" in build else []) + \
          ['--src', 'src', '--out', 'out', '--stage', 'fpga', '--cells', ','.join(sorted(sel)), '--jobs', '15']
    print(' '.join(cmd), flush=True)
    with (d / 'build_fpga.log').open('w') as log:
        rc = subprocess.call(cmd, cwd=str(d), stdout=log, stderr=subprocess.STDOUT)
    assert rc == 0, 'build failed, see %s/build_fpga.log' % d
    images = json.loads((d / 'out/images.json').read_text())
    got = {(i['cell'], i['variant']): i for i in images}
    bad = [(c, v, x['md5'], got[(c, v)]['binary_md5'] if (c, v) in got else None)
           for c, vs in sel.items() for v, x in vs.items() if (c, v) not in got or got[(c, v)]['binary_md5'] != x['md5']]
    (d / 'md5_check.json').write_text(json.dumps(dict(checked=sum(len(vs) for vs in sel.values()), mismatches=bad), indent=1))
    assert not bad, 'binaries differ from the measured ones: %d (md5_check.json)' % len(bad)
    print('md5: all %d binaries identical to the measured ones' % len(got), flush=True)
    if not (d / 'out/tasks_measured_tags.json').exists():
        shutil.copy2(str(d / 'out/tasks.json'), str(d / 'out/tasks_measured_tags.json'))
    for c, vs in sel.items():                       # selection tags (repo maximal_vlens) == image bitstreams (run root)
        for v, x in vs.items():
            assert sorted(x['tags']) == sorted(NEWTAG[b] for b in got[(c, v)]['bitstreams'] if b in NEWTAG), (c, v)
    tasks = [dict(got[(c, v)], bitstream=t) for c, vs in sorted(sel.items()) for v, x in sorted(vs.items()) for t in x['tags']]
    (d / 'out/tasks.json').write_text(json.dumps(tasks, indent=1))
    (d / 'red_grouped_sp').mkdir(exist_ok=True)
    red = [t for t in tasks if t['cell'] in RED and t['variant'].endswith('_grouped_sp')]
    (d / 'red_grouped_sp/tasks.json').write_text(json.dumps(red, indent=1))
    n = b = 0
    for p in list((d / 'out/images').rglob('study.elf')) + list((d / 'out/images').rglob('*.o')):
        b += p.stat().st_size; n += 1; p.unlink()
    print('tasks %d (L2_V2048 %d, L4_V4096 %d), grouped_sp %d; removed %d elf/o files, %.1f GB'
          % (len(tasks), sum(t['bitstream'] == 'L2_V2048' for t in tasks), sum(t['bitstream'] == 'L4_V4096' for t in tasks),
             len(red), n, b / 1e9), flush=True)


def ops(a):
    root = Path(a.ops).resolve(); d = Path('operators'); (d / 'out').mkdir(parents=True, exist_ok=True)
    images = json.loads((root / 'out/images.json').read_text())
    pick, why = {}, {}
    for cell in sorted({i['cell'] for i in images}):
        pick[cell] = {'simple'}
        for tag in MEASURED:
            ok = []
            for i in images:
                s = root / 'runs' / tag / (cell.replace('/', '__') + '__' + i['variant']) / 'status.json'
                if i['cell'] == cell and s.exists():
                    s = json.loads(s.read_text())
                    if s['result'] == 'PASS' and s.get('kernel') is not None:
                        ok.append((s['kernel'], i['variant']))
            for k, (_, v) in enumerate(sorted(ok)[:a.top]):
                pick[cell].add(v); why.setdefault(cell + '|' + v, []).append('%s#%d' % (tag, k + 1))
    tasks = []
    for i in images:
        if i['variant'] in pick.get(i['cell'], ()):
            i = dict(i, binary=str(root / i['binary']), gzip=str(root / i['gzip']))
            tasks += [dict(i, bitstream=NEWTAG[b]) for b in i['bitstreams'] if b in NEWTAG]
    (d / 'out/tasks.json').write_text(json.dumps(tasks, indent=1))
    (d / 'selection.json').write_text(json.dumps({c: sorted(v) for c, v in pick.items()}, indent=1))
    print('operators: %d variants, tasks %d (L2_V2048 %d, L4_V4096 %d)' % (
        sum(len(v) for v in pick.values()), len(tasks), sum(t['bitstream'] == 'L2_V2048' for t in tasks),
        sum(t['bitstream'] == 'L4_V4096' for t in tasks)), flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--layer'); ap.add_argument('--old'); ap.add_argument('--sel')
    ap.add_argument('--ops'); ap.add_argument('--top', type=int, default=40)
    a = ap.parse_args()
    layer(a) if a.layer else ops(a)


if __name__ == '__main__':
    main()
