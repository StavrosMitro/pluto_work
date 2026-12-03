#!/usr/bin/env python3
"""Run every board task of some cells on Spike (same harness as the 3% sample) and rank them by instructions.

    python3 scripts/spike_all.py --cells dWeights_pluto_order/NCHW,dWeights_pluto_order/NHWC --jobs 15 \
        --out out_spike_dw [--tags L2_V1024,L4_V2048,L2_V4096] [--top 10 --top-cell dWeights_pluto_order/NCHW]

One Spike run per (variant, VLEN of the bitstream). Writes <out>/spike_all.json and spike_all.csv (instret: kernel,
padding, total = the timed scope of the harness). With --top N: <out>/top<N>_tasks.json holds, per bitstream, the N
tasks of --top-cell with the fewest total instructions and a correct result (bad=0, CHECK PASS), for worker_coroni.py.
Run from the run root (~/pluto_work_runs/pluto_flow_conv2_2_20261203), Python 3.6.
"""
import argparse, csv, json, re, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build                                                   # noqa: E402  (spike_check, same flags as the sample)


def instret(log):
    text = Path(log).read_text(errors='replace')
    m = re.search(r'^RESULT .*$', text, re.M)
    f = dict(kv.split('=', 1) for kv in m.group(0).split()[1:] if '=' in kv) if m else {}
    return {k: int(f[k]) for k in ('kernel', 'padding', 'compaction', 'total') if k in f and f[k].isdigit()}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--cells', required=True); ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=15); ap.add_argument('--tags', default='L2_V1024,L4_V2048,L2_V4096')
    ap.add_argument('--top', type=int, default=0); ap.add_argument('--top-cell', default='')
    a = ap.parse_args()
    cells, tags = a.cells.split(','), a.tags.split(',')
    tasks = [t for t in json.loads(Path('out/tasks.json').read_text()) if t['cell'] in cells and t['bitstream'] in tags]
    a.out.mkdir(parents=True, exist_ok=True)
    print('spike runs:', len(tasks), flush=True)

    def one(t):
        vlen = int(t['bitstream'].split('_V')[1])
        exp = Path('out/expected') / t['cell'].replace('/', '__') / 'expected.bin'
        r = build.spike_check(Path('src'), a.out, t['cell'], t, exp.resolve(), vlen)
        r.update(instret(r['log']), bitstream=t['bitstream'], lmul=t.get('lmul'))
        print('SPIKE', t['bitstream'], t['cell'], t['variant'], r.get('total'), r['bad'], r['check'], flush=True)
        return r

    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        res = list(pool.map(one, tasks))
    (a.out / 'spike_all.json').write_text(json.dumps(res, indent=1))
    cols = ['cell', 'bitstream', 'vlen', 'variant', 'lmul', 'check', 'bad', 'kernel', 'padding', 'compaction', 'total', 'seconds', 'log']
    with (a.out / 'spike_all.csv').open('w') as f:
        w = csv.DictWriter(f, fieldnames=cols, extrasaction='ignore', lineterminator='\n'); w.writeheader()
        w.writerows(sorted(res, key=lambda r: (r['cell'], r['vlen'], r.get('total', 1 << 62))))
    bad = [r for r in res if not (r['check'] and r['bad'] == '0')]
    print('done:', len(res), 'not correct:', [(r['bitstream'], r['cell'], r['variant']) for r in bad])
    if a.top:
        by_key = {(t['cell'], t['variant'], t['bitstream']): t for t in tasks}
        pick = []
        for tag in tags:
            ok = sorted((r for r in res if r['cell'] == a.top_cell and r['bitstream'] == tag and r['check']
                         and r['bad'] == '0' and 'total' in r), key=lambda r: r['total'])[:a.top]
            pick += [dict(by_key[(r['cell'], r['variant'], tag)], spike_total=r['total']) for r in ok]
            print('top', a.top, tag, [(r['variant'], r['total']) for r in ok])
        (a.out / ('top%d_tasks.json' % a.top)).write_text(json.dumps(pick, indent=1))


if __name__ == '__main__':
    main()
