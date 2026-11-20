#!/usr/bin/env python3
"""Selected dW schedules: spatial reductions for NCHW/Flat; channel OS for NHWC.

Generates scalar Pluto bases only, not RVV. Diamond tiling is disabled for all
cases. Keep the earlier paired experiment artifacts in their original folders.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures
import csv
import json
from workspace_paths import os
from pathlib import Path
import re
from workspace_paths import subprocess
import prepare as base

OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/dataflows_v2')
PROFILES = {
    'reduction': dict(layouts=('nchw', 'flat'),
                      flags=['--identity', '--nointratileopt', '--nodiamond-tile'],
                      vector_axes=dict(nchw='w', flat='t')),
    'output_stationary': dict(layouts=('nhwc',), flags=['--identity', '--intratileopt', '--nodiamond-tile'],
                              vector_axes=dict(nhwc='c')),
}
SAMPLES = {
    ('reduction', 'nchw', 'conv1_2', 16),
    ('reduction', 'flat', 'conv2_2', 64),
    ('output_stationary', 'nhwc', 'conv1_2', 16),
    ('output_stationary', 'nhwc', 'conv2_2', 64),
}


def main():
    OUT.mkdir(exist_ok=True)
    build = json.loads((_ws.resource(base.TOOLCHAIN / 'build_record.json')).read_text())
    if base.sha(_ws.resource(base.TOOLCHAIN / 'pluto')) != build['private_binary_sha256']:
        raise RuntimeError('Private Pluto binary differs from recorded build')
    installed = _ws.resource(Path.home() / 'pluto/tool/pluto')
    if base.sha(installed) != build['inputs'][str(installed)]:
        raise RuntimeError('Installed Pluto differs from recorded build')
    tools = {str(p): base.sha(p) for p in (
        _ws.resource(base.TOOLCHAIN / 'pluto'), _ws.resource(base.TOOLCHAIN / 'polycc'),
        _ws.resource(base.TOOLCHAIN / 'build_record.json'), _ws.resource(base.TOOLCHAIN / 'cache_model.patch'),
        _ws.resource(Path.home() / 'pluto/inscop'))}
    tools['gcc_version'] = subprocess.check_output(['gcc', '--version'], text=True).splitlines()[0]
    os.environ['UBSAN_OPTIONS'] = 'halt_on_error=1:print_stacktrace=1'
    jobs = [(profile, layout, layer, batch)
            for profile, config in PROFILES.items() for layout in config['layouts']
            for layer in base.LAYERS for batch in (16, 32, 64)]
    base.event('dataflows', 'START', configurations=len(jobs), samples=len(SAMPLES),
               diamond_tiling=False, rvv_generated=False)

    def generate(job):
        return base.one(job, tools, output_root=OUT,
                        policy_flags=PROFILES[job[0]]['flags'],
                        sample_jobs=SAMPLES, driver_path=_ws.resource(_ws.resource(Path(__file__)).resolve()))

    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        rows = list(pool.map(generate, jobs))
    rows.sort(key=lambda r: r['name'])
    issues = []
    for row in rows:
        if not row['complete']:
            issues.append(f"{row['name']}: {row.get('error', 'incomplete')}")
            continue
        if '--nodiamond-tile' not in row['pluto_command']:
            issues.append(f"{row['name']}: diamond not disabled")
        coords = row['final_schedule'].strip('()').split(', ')
        point_axes = [c for c in coords if re.fullmatch(r'n|c|k|h|w|t|r|s', c)]
        expected = PROFILES[row['policy']]['vector_axes'][row['layout']]
        if not point_axes or point_axes[-1] != expected:
            issues.append(f"{row['name']}: expected innermost {expected}, got {point_axes}")
        if row['policy'] == 'reduction':
            order = ['k', 'c', 'r', 's', 'n', *(['t'] if row['layout'] == 'flat' else ['h', 'w'])]
            if point_axes != order:
                issues.append(f"{row['name']}: reduction point-loop order changed")
    for layer in base.LAYERS:
        for batch in (16, 32, 64):
            sums = {r['check']['checksum'] for r in rows
                    if r['layer'] == layer and r['shape']['N'] == batch
                    and r['check']['result'] == 'PASS'}
            if len(sums) > 1:
                issues.append(f'{layer} N{batch}: cross-layout checksum mismatch')
    summary = dict(complete=not issues, generated=sum(r['generated'] for r in rows),
                   expected_cases=18, sampled_checks=len(SAMPLES),
                   checks_passed=sum(r['check']['result'] == 'PASS' for r in rows),
                   cache_bytes=base.CACHE, element_bytes=4, profiles=PROFILES,
                   diamond_tiling=False, rvv_generated=False, fpga_run=False,
                   issues=issues, results=rows)
    (_ws.resource(OUT / 'summary.json')).write_text(json.dumps(summary, indent=2) + '\n')
    lines = ['# Selected scalar schedules for dW dataflows', '',
             f"{summary['generated']}/18 generated; "
             f"{summary['checks_passed']}/4 sampled native checks PASS.", '',
             'FP32/cache2 MiB, diamond tiling disabled, no unrolling, no RVV/Spike/FPGA. '
             'Profile names describe the intended RVV dataflow; these files are scalar bases.', '',
             '| Profile | Layout | Layer | N | Auto tiles | Final schedule | Check |',
             '|---|---|---|---:|---|---|---|']
    table = []
    for row in rows:
        tiles = '; '.join(', '.join(f"{t['schedule_coordinate']}={t['size']}"
                         for t in band['tiles'] if not t['scalar_coordinate'])
                         for band in row.get('automatic_tile_bands', []))
        result = row['check']['result'] if row['complete'] else row.get('error', 'ERROR')
        lines.append(f"| {row['policy']} | {row['layout']} | {row['layer']} | "
                     f"{row['shape']['N']} | `{tiles}` | `{row.get('final_schedule', '')}` | {result} |")
        table.append(dict(profile=row['policy'], layout=row['layout'], layer=row['layer'],
                          batch=row['shape']['N'], tiles=tiles,
                          schedule=row.get('final_schedule', ''), check=result))
    lines += ['', 'Checks sample configurations, comparing every weight against an '
              'independent int64 scatter reference on one bounded integer dataset. '
              'Unsampled configurations have no numerical PASS claim.', '',
              'Pluto v2 includes full untiled descendants in its logical '
              'referenced-element footprint bound and resizes oversized candidates. '
              'Selected sizes can still clip to finite dimensions; inspect effective '
              'splits and use ../../UNSKEWED_TILING_V2.md for the retained full audit. '
              'This is not a physical cache-line residency or performance guarantee.', '',
              'NCHW/Flat preserve their initial point-loop order via identity + '
              'nointratileopt. NHWC uses identity plus intra-tile optimization '
              'to keep channels innermost without skewing. Diamond tiling is '
              'disabled in all profiles.', '',
              'NCHW/Flat reduction lowering must privatize lane partial sums. '
              'NHWC lowering must explicitly retain output accumulators to achieve '
              'register-level output stationarity; loop order alone does not do that.', '']
    if issues:
        lines += ['## Issues', '', *issues, '']
    (_ws.resource(OUT / 'RESULTS.md')).write_text('\n'.join(lines))
    with (_ws.resource(OUT / 'tiles.csv')).open('w', newline='') as f:
        writer = csv.DictWriter(f, list(table[0]))
        writer.writeheader()
        writer.writerows(table)
    base.event('dataflows', 'FINISH', generated=summary['generated'],
               checks_passed=summary['checks_passed'], issues=issues)
    if issues:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
