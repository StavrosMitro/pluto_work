#!/usr/bin/env python3
"""Export verified dInput N32 dose measurements and explicit missing coverage."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import datetime
import hashlib
import json
from pathlib import Path
from collections import Counter, defaultdict
from dinput_policy import excluded_lmuls, allowed_lmul_tags, execution_enabled

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')


def main():
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    specs = {(r['group'], r['name']): r for r in selection['rows']}
    images = json.loads((_ws.resource(OUT / 'images.json')).read_text())['images']
    active_images = {(i['group'], i['binary_md5']) for i in images}
    excluded = excluded_lmuls(OUT)
    expected_all = {(tag, r['group'], r['name']) for r in selection['rows'] for tag in r['eligible_tags']}
    expected = {key for key in expected_all if execution_enabled(OUT, specs[key[1:]]['lmul'], key[0])}
    policy_excluded = expected_all - expected
    measured, timeouts, dose_counts = {}, {}, Counter()
    for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
        meta = json.loads(path.read_text())
        group = meta['group']
        if ((group, meta['binary_md5']) not in active_images
                or meta.get('protocol') != 'single_kernel_10s'
                or meta.get('timeout') != 10 or len(meta.get('names', [])) != 1):
            continue
        result = _ws.resource(path.with_name('result.txt'))
        assert hashlib.sha256(result.read_bytes()).hexdigest() == meta['result_sha256']
        dose_counts[meta['status']] += 1
        if meta['status'] != 'complete':
            if len(meta['names']) == 1:
                name = meta['names'][0]
                key = meta['tag'], group, name
                if key in expected_all:
                    timeouts[key] = dict(tag=key[0], group=group, name=name,
                                         status=meta['status'], metadata=str(_ws.relative(path, ROOT)))
            continue
        assert [r['name'] for r in meta['results']] == meta['names']
        for r in meta['results']:
            key = meta['tag'], group, r['name']
            assert key in expected_all, key
            s = specs[(group, r['name'])]
            measured[key] = dict(tag=key[0], layout=s['layout'], layer=s['layer'], batch=32,
                                 name=r['name'], status=r['status'], cycles=r['cycles'],
                                 milliseconds=r['cycles'] / 50000, checked=r['checked'], bad=r['bad'],
                                 lmul=s['lmul'], mode=s['mode'], registers=s['registers'],
                                 **{'U' + a: s['factors'][a] for a in ('n', 'c', 'h', 'w', 'k')},
                                 control_reason=s['control_reason'] or '', group=group,
                                 binary_md5=meta['binary_md5'], metadata=str(_ws.relative(path, ROOT)))
    timeouts = {k: v for k, v in timeouts.items() if k not in measured}
    pending = sorted(expected - measured.keys() - timeouts.keys())
    rows = [measured[k] for k in sorted(measured)]
    active_rows = [r for r in rows if (r['tag'], r['group'], r['name']) in expected]
    retained_rows = [r for r in rows if (r['tag'], r['group'], r['name']) in policy_excluded]
    active_timeouts = {k: v for k, v in timeouts.items() if k in expected}
    retained_timeouts = {k: v for k, v in timeouts.items() if k in policy_excluded}
    unattempted_excluded = policy_excluded - measured.keys() - timeouts.keys()
    fields = ['tag', 'layout', 'layer', 'batch', 'name', 'status', 'cycles', 'milliseconds',
              'checked', 'bad', 'lmul', 'mode', 'registers', 'Un', 'Uc', 'Uh', 'Uw', 'Uk',
              'control_reason', 'group', 'binary_md5', 'metadata']
    with (_ws.resource(OUT / 'measurements.csv')).open('w', newline='') as f:
        writer = csv.DictWriter(f, fields)
        writer.writeheader()
        writer.writerows(rows)
    summary = dict(updated=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                   protocol='single_kernel_10s', kernels_per_run=1, execution_limit_seconds=10,
                   execution_excluded_lmuls=sorted(excluded), original_expected_executions=len(expected_all),
                   allowed_lmul_tags=allowed_lmul_tags(OUT),
                   active_unique_kernels=len({(g, n) for _, g, n in expected}),
                   stored_unique_kernels=len(selection['rows']),
                   policy_excluded_executions=len(policy_excluded), policy_skipped_unattempted=len(unattempted_excluded),
                   retained_excluded_measurements=len(retained_rows),
                   retained_excluded_passes=sum(r['status'] == 'PASS' for r in retained_rows),
                   retained_excluded_failures=sum(r['status'] == 'FAIL' for r in retained_rows),
                   retained_excluded_timeouts_or_traps=list(retained_timeouts.values()),
                   all_recorded_measurements=len(rows),
                   expected_executions=len(expected), measured=len(active_rows),
                   passes=sum(r['status'] == 'PASS' for r in active_rows),
                   failures=sum(r['status'] == 'FAIL' for r in active_rows),
                   isolated_timeouts_or_traps=list(active_timeouts.values()), pending=len(pending),
                   pending_cases=[dict(tag=t, group=g, name=n) for t, g, n in pending],
                   all_attempted=not pending, all_pass=not pending and not active_timeouts and all(r['status'] == 'PASS' for r in active_rows),
                   doses=dict(dose_counts), by_tag=dict(Counter(r['tag'] for r in active_rows)))
    (_ws.resource(OUT / 'coverage.json')).write_text(json.dumps(summary, indent=2) + '\n')
    groups = defaultdict(list)
    for r in active_rows:
        if r['status'] == 'PASS':
            groups[(r['tag'], r['group'])].append(r)
    lines = ['# dInput batch-32 FPGA measurements: one kernel per run, 10 seconds', '',
             f'Updated: {summary["updated"]}. One dataset, FP32, 50 MHz.', '',
             f'Active coverage: {summary["passes"]} PASS, {summary["failures"]} numerical FAIL, '
             f'{len(active_timeouts)} isolated timeouts/traps, {len(pending)} pending, '
             f'of {len(expected)} active eligible executions.', '',
             f'Completed active attempts: **{len(active_rows) + len(active_timeouts)} / {len(expected)}**. '
             f'The full measurement table retains **{len(rows)} recorded kernel results**, including earlier excluded cases.', '',
             'Cycles cover the kernel call; preparation and correctness checking are excluded.',
             'Only complete hash-verified doses contribute measured rows. The best observed',
             'kernel can change until all measurements are collected.', '',
             '## Progress by architecture', '',
             '| Architecture | PASS | FAIL | Timeout / trap | Pending | Total |',
             '|---|---:|---:|---:|---:|---:|']
    if excluded:
        exceptions = allowed_lmul_tags(OUT)
        exception_text = '; '.join(f'LMUL {m}: {", ".join(tags)}' for m, tags in sorted(exceptions.items()))
        policy_lines = ['', f'Execution policy: **skip LMUL {", ".join(map(str, sorted(excluded)))}** '
                        f'with architecture exceptions: **{exception_text or "none"}**. '
                        f'({len(policy_excluded)} originally eligible cases). '
                        f'Earlier excluded results are retained: **{summary["retained_excluded_passes"]} PASS**, '
                        f'**{summary["retained_excluded_failures"]} FAIL**, '
                        f'**{len(retained_timeouts)} timeout/trap**. '
                        f'**{len(unattempted_excluded)} unattempted excluded cases are skipped**, not failures.', '']
        lines[8:8] = policy_lines
    for tag in selection['by_tag']:
        subset = [r for r in active_rows if r['tag'] == tag]
        ntimeouts = sum(r['tag'] == tag for r in active_timeouts.values())
        total = sum(t == tag for t, _, _ in expected)
        lines.append(f'| {tag} | {sum(r["status"] == "PASS" for r in subset)} | '
                     f'{sum(r["status"] == "FAIL" for r in subset)} | {ntimeouts} | '
                     f'{total-len(subset)-ntimeouts} | {total} |')
    lines += ['', '## Best observed kernel per architecture, layout and layer', '',
             'This is a summary: each row shows one winner among the measured kernels,',
             'not a single execution or the complete measurement list.', '',
             '| Architecture | Layout / layer | Measured | Best observed kernel | Cycles | ms |',
             '|---|---|---:|---|---:|---:|']
    for (tag, group), candidates in sorted(groups.items()):
        best = min(candidates, key=lambda r: r['cycles'])
        lines.append(f'| {tag} | {best["layout"]} / {best["layer"]} | {len(candidates)} | '
                     f'{best["name"]} | {best["cycles"]:,} | {best["milliseconds"]:.3f} |')
    lines += ['', '## All completed kernel measurements', '',
              'Excluded earlier results remain visible below and do not enter active progress or winners.', '',
              '| Architecture | Layout | Layer | Kernel | Policy | Result | LMUL | Registers | Cycles | Kernel ms |',
              '|---|---|---|---|---|---|---:|---:|---:|---:|']
    if not rows:
        lines += ['No completed measurements yet.', '']
    for r in sorted(rows, key=lambda r: (r['tag'], r['layout'], r['layer'], r['cycles'])):
        lines.append(f'| {r["tag"]} | {r["layout"]} | {r["layer"]} | {r["name"]} | '
                     f'{"active" if (r["tag"], r["group"], r["name"]) in expected else "retained, excluded"} | '
                     f'{r["status"]} | {r["lmul"]} | {r["registers"]} | '
                     f'{r["cycles"]:,} | {r["milliseconds"]:.3f} |')
    lines += ['', '## Isolated timeouts and traps', '',
              'These cases have no completed kernel timing; they are not numerical FAIL results.', '',
              '| Architecture | Layout | Layer | Kernel | Policy | Result | Program limit, seconds |',
              '|---|---|---|---|---|---|---:|']
    if not timeouts:
        lines += ['No isolated timeouts or traps recorded.', '']
    for key in sorted(timeouts):
        r = timeouts[key]
        spec = specs[(r['group'], r['name'])]
        lines.append(f'| {r["tag"]} | {spec["layout"]} | {spec["layer"]} | '
                     f'{r["name"]} | {"active" if key in expected else "retained, excluded"} | '
                     f'{r["status"].upper()} | 10 |')
    lines += ['', '[All measured rows as CSV](measurements.csv). [Coverage and missing cases](coverage.json).', '']
    (_ws.resource(OUT / 'RESULTS.md')).write_text('\n'.join(lines))
    print(json.dumps({k: v for k, v in summary.items() if k not in ('pending_cases', 'isolated_timeouts_or_traps', 'retained_excluded_timeouts_or_traps')}, indent=2))


if __name__ == '__main__':
    main()
