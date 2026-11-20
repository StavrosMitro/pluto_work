#!/usr/bin/env python3
"""Compare four measured totals from existing FPGA logs. Never runs binaries."""
import argparse
import json
from pathlib import Path
import re
import statistics

EXPECTED_OUTPUTS = {'conv1_1_flat_fwd': 1048576,
                    'conv1_1_flat_dinput': 98304,
                    'conv1_1_flat_dweights': 864}


def analyze(path):
    text = path.read_text(errors='replace').replace('\r', '')
    banners = re.findall(r'^MEASUREMENT case=(\S+) N=32 DATASETS=1 count=4\s*$', text, re.M)
    if len(banners) != 1 or banners[0] not in EXPECTED_OUTPUTS:
        raise ValueError(str(path) + ': require one complete repeat4 execution per log')
    case = banners[0]
    records = re.findall(r'^RESULT kernel=(\d+) data=0 total=(\d+) outputs=(\d+) bad=(\d+)\s*$', text, re.M)
    if len(records) != 4 or [int(r[0]) for r in records] != list(range(4)):
        raise ValueError(str(path) + ': missing, duplicated or unordered RESULT positions0..3')
    if any(int(r[2]) != EXPECTED_OUTPUTS[case] or int(r[3]) != 0 for r in records) or 'CHECK PASS' not in text:
        raise ValueError(str(path) + ': numerical PASS for all four invocations required')
    times = [int(r[1]) for r in records]
    if min(times) <= 0:
        raise ValueError(str(path) + ': positive measured FPGA cycles required')
    return dict(log=str(path), case=case, cycles=times,
                change_vs_first_percent=[100.0 * (t / times[0] - 1) for t in times],
                spread_percent_of_minimum=100.0 * (max(times) - min(times)) / min(times),
                mean_positions_2_to_4=statistics.mean(times[1:]),
                later_mean_change_vs_first_percent=100.0 * (statistics.mean(times[1:]) / times[0] - 1))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('logs', type=Path, nargs='+')
    ap.add_argument('--json', type=Path)
    args = ap.parse_args()
    try:
        results = [analyze(path) for path in args.logs]
    except (OSError, ValueError) as error:
        ap.error(str(error))
    if len({r['case'] for r in results}) != 1:
        ap.error('Use separate analysis commands for different passes/cases')
    for result in results:
        print(result['log'])
        print('position  cycles       change vs first')
        for i, (cycles, delta) in enumerate(zip(result['cycles'], result['change_vs_first_percent']), 1):
            print('%8d  %11d  %+.3f%%' % (i, cycles, delta))
        print('spread/minimum: %.3f%%; mean(2..4) vs first: %+.3f%%' %
              (result['spread_percent_of_minimum'], result['later_mean_change_vs_first_percent']))
    report = dict(executions=results)
    if len(results) > 1:
        report['median_cycles_by_position'] = [statistics.median(r['cycles'][i] for r in results) for i in range(4)]
        print('median cycles per position:', report['median_cycles_by_position'])
    if args.json:
        args.json.write_text(json.dumps(report, indent=2) + '\n')


if __name__ == '__main__':
    main()
