#!/usr/bin/env python3
"""Audit complete dose aggregates against current binaries and raw captures."""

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

import argparse
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path
import re
import struct

from rank import ROW, read_result
from run_batch import NAMES, TAGS
from run_doses import image_info

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')


def md5(path):
    return hashlib.md5(path.read_bytes()).hexdigest()


def expected_skip(tag, name, entry):
    vlen = int(tag.split('_V')[1])
    lmul = struct.unpack_from('<I', entry['raw'], 16)[0]
    if name.startswith('nchwc_'):
        block = int(name.rsplit('_B', 1)[1])
        return lmul > 1 and vlen // 32 * (lmul // 2) >= block
    if name.startswith('nchw_'):
        minimum = struct.unpack_from('<I', entry['raw'], 44)[0]
        return bool(minimum and vlen // 32 * lmul < minimum)
    return False


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--allow-pending', action='store_true')
    ap.add_argument('--allow-timeouts', action='store_true',
                    help='allow fully attempted partial sets; still reject unattempted pending sets')
    args = ap.parse_args()
    accepted_path = _ws.resource(_workspace_root / 'results/conv/fpga/results/accepted_binary_versions.json')
    accepted = json.loads(accepted_path.read_text()) if accepted_path.exists() else {}
    images = {name: image_info(name) for name in NAMES}
    single_timeouts, observed_good = {}, set()
    for path in sorted(_ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/results/doses'), '*/*/metadata.json')):
        record = json.loads(path.read_text())
        name = record.get('binary')
        if name not in images or record.get('binary_md5') != images[name]['md5']:
            continue
        tag = record['tag']
        if record['status'] == 'complete' and record.get('reference_ok'):
            observed_good.update((tag, name, kernel) for kernel in record['selected_kernels'])
        elif record['status'] == 'timeout' and record['count'] == 1:
            single_timeouts[tag, name, record['selected_kernels'][0]] = record
    timeout_rows = []
    for key, record in sorted(single_timeouts.items()):
        if key in observed_good:
            continue
        raw = _ws.resource(ROOT/record['result_path'])
        assert md5(raw) == record['result_md5']
        timeout_rows.append(dict(bitstream=key[0], binary=key[1], kernel=key[2],
                                timeout_seconds=record['timeout_seconds'], binary_md5=record['binary_md5'],
                                source_file=record['result_path']))
    timeout_fields = ('bitstream', 'binary', 'kernel', 'timeout_seconds', 'binary_md5', 'source_file')
    with (_ws.resource(_workspace_root / 'results/conv/fpga/results/kernel_timeouts.csv')).open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=timeout_fields)
        writer.writeheader()
        writer.writerows(timeout_rows)
    coverage, errors = [], []
    for tag in TAGS:
        for name in NAMES:
            version = accepted.get(tag+'_'+name)
            image = image_info(name, _ws.resource(ROOT/version['image_directory'])) if version else images[name]
            if version:
                assert image['md5'] == version['binary_md5']
            path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / (tag + '_' + name + '.txt'))
            metadata_path = _ws.resource(path.with_suffix('.json'))
            row = dict(tag=tag, binary=name, status='pending', total=len(image['entries']),
                       passed='', failed='', skipped='', timeouts='', policy_excluded=0, doses='', app_seconds='', wall_seconds='')
            coverage.append(row)
            partial_path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results/partial') / (tag+'_'+name+'.json'))
            if partial_path.exists():
                partial = json.loads(partial_path.read_text())
                if partial.get('binary_md5') == image['md5']:
                    collected = {}
                    for relative in partial['dose_paths']:
                        raw = _ws.resource(ROOT / relative)
                        dose = json.loads((_ws.resource(raw.parent/'metadata.json')).read_text())
                        assert md5(raw) == dose['result_md5'] and dose['binary_md5'] == image['md5']
                        assert dose['status'] == 'complete' and dose['reference_ok']
                        captured = ROW.findall(raw.read_text())
                        assert [entry[0] for entry in captured] == dose['selected_kernels']
                        checks = list(_ws.glob_paths(raw.parent, '*.readback.bin'))
                        assert checks
                        for readback in checks:
                            assert readback.read_bytes() == _ws.resource(readback.with_name(readback.name.replace('.readback.bin', '.bin'))).read_bytes()
                        for entry in captured:
                            assert entry[0] not in collected
                            collected[entry[0]] = entry
                    missing = {r['kernel'] for r in partial['missing']}
                    excluded = set(partial.get('policy_excluded_kernels', []))
                    assert all(name.startswith('nchwc_') and k.endswith('_ld') for k in excluded)
                    assert not excluded & (collected.keys() | missing)
                    assert collected.keys() | missing | excluded == {e['name'] for e in image['entries']}
                    assert not collected.keys() & missing
                    assert partial['all_attempted'] is True
                    for entry in image['entries']:
                        if entry['name'] in collected:
                            actual = collected[entry['name']]
                            assert (actual[1] == 'SKIP') == expected_skip(tag, name, entry)
                            if actual[1] != 'SKIP':
                                datasets = int(re.search(r'\bDATASETS=([12])\b', raw.read_text())[1]) if re.search(r'\bDATASETS=([12])\b', raw.read_text()) else 2
                                assert int(actual[2]) > 0 and (int(actual[3]) == -1 if datasets == 1 else int(actual[3]) > 0)
                    for evidence in partial['missing']:
                        raw = _ws.resource(ROOT / evidence['result_path'])
                        dose = json.loads((_ws.resource(raw.parent/'metadata.json')).read_text())
                        assert dose['status'] == 'timeout' and dose['count'] == 1
                        assert dose['selected_kernels'] == [evidence['kernel']]
                        assert md5(raw) == dose['result_md5']
                    counts = Counter(entry[1] for entry in collected.values())
                    row.update(status='selected_complete' if excluded and not missing else 'partial', policy_excluded=len(excluded), passed=counts['PASS'], failed=counts['FAIL'],
                               skipped=counts['SKIP'], timeouts=len(missing), doses=len(partial['dose_paths']))
            if not path.exists() or not metadata_path.exists():
                continue
            metadata = json.loads(metadata_path.read_text())
            if metadata.get('binary_md5') != image['md5'] or metadata.get('execution_mode') != 'doses':
                continue
            try:
                result = read_result(path)
                assert result['execution_mode'] == 'doses'
                assert md5(path) == metadata['result_md5']
                assert [r['name'] for r in result['rows']] == [e['name'] for e in image['entries']]
                assert len(metadata['dose_paths']) == result['dose_count']
                for entry, actual in zip(image['entries'], result['rows']):
                    assert (actual['result'] == 'SKIP') == expected_skip(tag, name, entry), entry['name']
                    if actual['result'] != 'SKIP':
                        assert actual['cycles0'] > 0 and (actual['cycles1'] == -1 if result['datasets'] == 1 else actual['cycles1'] > 0)
                originals = []
                for relative in metadata['dose_paths']:
                    raw = _ws.resource(ROOT / relative)
                    dose = json.loads((_ws.resource(raw.parent / 'metadata.json')).read_text())
                    assert md5(raw) == dose['result_md5']
                    assert dose['binary_md5'] == image['md5']
                    assert dose['status'] == 'complete' and dose['reference_ok']
                    captured = ROW.findall(raw.read_text())
                    assert [r[0] for r in captured] == dose['selected_kernels']
                    originals.extend(captured)
                    checks = list(_ws.glob_paths(raw.parent, '*.readback.bin'))
                    assert checks
                    for readback in checks:
                        assert readback.read_bytes() == _ws.resource(readback.with_name(readback.name.replace('.readback.bin', '.bin'))).read_bytes()
                assert len(originals) == len(image['entries'])
                indexed = {raw[0]: raw for raw in originals}
                assert len(indexed) == len(originals)
                for aggregate in result['rows']:
                    raw = indexed[aggregate['name']]
                    assert (raw[0], raw[1], int(raw[2]), int(raw[3])) == (
                        aggregate['name'], aggregate['result'], aggregate['cycles0'], aggregate['cycles1'])
                row.update(status='complete' if result['reference_ok'] else 'reference_wrong',
                           passed=result['passed'], failed=result['failed'], skipped=result['skipped'],
                           timeouts=0,
                           doses=result['dose_count'], app_seconds=metadata['runtime_seconds'],
                           wall_seconds=metadata['wall_seconds'])
            except (AssertionError, KeyError, ValueError, OSError) as exc:
                row['status'] = 'invalid'
                errors.append(dict(tag=tag, binary=name, error=repr(exc)))
    target = _ws.resource(_workspace_root / 'results/conv/fpga/results/dose_coverage.csv')
    with target.open('w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=list(coverage[0]))
        writer.writeheader()
        writer.writerows(coverage)
    status = Counter(r['status'] for r in coverage)
    totals = {key: sum(int(r[key] or 0) for r in coverage) for key in ('passed', 'failed', 'skipped', 'timeouts', 'policy_excluded', 'doses')}
    report = dict(status=dict(status), totals=totals, confirmed_individual_timeouts=len(timeout_rows), errors=errors)
    (_ws.resource(_workspace_root / 'results/conv/fpga/results/dose_audit.json')).write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report))
    return int(bool(errors) or bool(totals['failed']) or status['reference_wrong'] > 0
               or (not args.allow_pending and status['pending'] > 0)
               or (not (args.allow_pending or args.allow_timeouts) and status['partial'] > 0))


if __name__ == '__main__':
    raise SystemExit(main())
