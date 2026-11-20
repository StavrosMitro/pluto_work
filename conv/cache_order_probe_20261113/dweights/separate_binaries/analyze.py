#!/usr/bin/env python3
"""Compare four existing one-call FPGA logs. No board access."""
import argparse
import json
from pathlib import Path
import re
import statistics


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('logs', type=Path, nargs=4, help='One complete log per binary, in execution order')
    ap.add_argument('--json', type=Path)
    args = ap.parse_args()
    times = []
    for path in args.logs:
        text = path.read_text(errors='replace').replace('\r', '')
        banner = 'MEASUREMENT case=conv1_1_flat_dweights N=32 DATASETS=1 count=1'
        records = re.findall(r'^RESULT kernel=(\d+) data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)\s*$', text, re.M)
        if (text.count(banner) != 1 or len(records) != 1 or records[0][0:2] != ('0', '0') or
                records[0][3:] != ('864', '0') or 'CHECK PASS' not in text or int(records[0][2]) <= 0):
            ap.error(str(path) + ': one complete numeric PASS with positive measured cycles required')
        times.append(int(records[0][2]))
    result = dict(logs=[str(p) for p in args.logs], cycles=times,
        change_vs_first_percent=[100 * (t / times[0] - 1) for t in times],
        spread_percent_of_minimum=100 * (max(times) - min(times)) / min(times),
        later_mean_change_vs_first_percent=100 * (statistics.mean(times[1:]) / times[0] - 1))
    for i, (cycles, change) in enumerate(zip(times, result['change_vs_first_percent']), 1):
        print('binary %d: %d cycles, %+.3f%% vs first' % (i, cycles, change))
    print('spread/minimum: %.3f%%; mean(2..4) vs first: %+.3f%%' %
          (result['spread_percent_of_minimum'], result['later_mean_change_vs_first_percent']))
    if args.json:
        args.json.write_text(json.dumps(result, indent=2) + '\n')


if __name__ == '__main__':
    main()
