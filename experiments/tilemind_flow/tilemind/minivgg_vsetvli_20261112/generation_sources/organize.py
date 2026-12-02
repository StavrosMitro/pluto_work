#!/usr/bin/env python3
"""Rename proven VLEN-independent kernels; preserve all specialized kernels.

This does not invent a runtime-VLMAX kernel. A constant-VL kernel is portable
across our complete grid when its entire vector axis fits even at VLEN256.
The old architecture entries remain available; storage is deduplicated only
for these proven common kernels. Source C bytes never change.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import collections
import copy
import hashlib
import json
import re
import shutil
from pathlib import Path
from blocking import useful_lmul

VLENS=(256,512,1024,2048,4096,8192)


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def independent(case,row):
    span=case['ranges'][case['vector_axis']]
    return row['strip_unroll']==1 and span<=256*row['lmul']//32


def test_id(row):
    name=_ws.resource(Path(row['directory'])).name
    return name+'__v'+str(row['vlen']) if row.get('vlen_agnostic') else name


def aliases(row):
    return {_ws.resource(Path(row['directory'])).name,test_id(row),row.get('original_variant','')}


def group_key(row):
    return (row['lmul'],row['mode'],tuple(sorted(row['factors'].items())),
            tuple(sorted(row.get('tap_unroll',{}).items())),
            tuple(sorted(row.get('pipeline_unroll',{}).items())))


def metadata(rows):
    """One storage record, retaining the per-architecture validation evidence."""
    first=copy.deepcopy(rows[0])
    if first.get('vlen_agnostic'):
        first['source_vlen']=first['vlen'];first['vlen']=None
        first['rvv_compiled']=all(r['rvv_compiled'] for r in rows)
        first['native_validated']=any(r.get('native_validated') for r in rows)
        first['spike_validated_vlens']=[r['vlen'] for r in rows if r.get('spike_validated')]
        first['spike_validated']=bool(first['spike_validated_vlens'])
        first['architecture_entries']=[dict(vlen=r['vlen'],dimensions=r['dimensions'],passes=r['passes'],
            original_variant=r.get('original_variant'),spike_validated=r['spike_validated']) for r in rows]
    return first


def write_metadata(rows):
    groups=collections.defaultdict(list)
    for row in rows:groups[row['directory']].append(row)
    for directory,group in groups.items():
        (_ws.resource(_ws.resource(Path(directory))/'metadata.json')).write_text(json.dumps(metadata(group),indent=2)+'\n')
    if rows:
        folder=_ws.resource(Path(rows[0]['directory'])).parent
        (_ws.resource(folder/'kernels.json')).write_text(json.dumps(dict(case=rows[0]['case'],
            kernels=[metadata(group) for group in groups.values()]),indent=2)+'\n')


def organize_case(directory):
    manifest=_ws.resource(directory/'unrolls/manifest.json');data=json.loads(manifest.read_text())
    rows=data['variants'];case=json.loads((_ws.resource(directory/'case.json')).read_text())
    report_path=_ws.resource(directory/'validation/result.json')
    report=json.loads(report_path.read_text()) if report_path.exists() else {}
    checks=[value for record in report.get('checks',{}).values() for value in record.values()]
    groups=collections.defaultdict(list)
    for row in rows:
        row['directory']=str(_ws.resource(_ws.resource(directory/'unrolls')/_ws.resource(Path(row['directory'])).name))
        groups[group_key(row)].append(row)
    migration=[];agnostic=0;removed=0
    for group in groups.values():
        if not independent(case,group[0]):
            for row in group:
                row.update(vlen_agnostic=False,compatible_vlens=[row['vlen']],useful_lmul_vlens=[row['vlen']])
            continue
        agnostic+=1
        assert len({r['rvv_sha256'] for r in group})==1
        assert all(r['invariant_configuration'] for r in group)
        # Prefer a host model that has already been checked, if available.
        chosen=next((r for r in group if r.get('native_validated')),group[0])
        source=_ws.resource(Path(chosen['directory']));target=_ws.resource(source.with_name(re.sub(r'^v\d+_','',source.name)))
        assert not re.match(r'^v\d+_',target.name)
        for row in group:
            path=_ws.resource(Path(row['directory']))
            assert sha(_ws.resource(path/'rvv.c'))==row['rvv_sha256']
            assert sha(_ws.resource(path/'host.c'))==row['host_sha256']
        requests=[]
        for line in (_ws.resource(source/'rvv.c')).read_text().splitlines():
            if 'vsetvli' in line:
                match=re.search(r'"r"\(\(size_t\)\((\d+)\)\)',line)
                assert match,line
                requests.append(int(match[1]))
        assert requests==[case['ranges'][case['vector_axis']]],requests
        if source!=target:
            if target.exists():
                previous=json.loads((_ws.resource(target/'metadata.json')).read_text())
                assert sha(_ws.resource(target/'rvv.c'))==previous['rvv_sha256'],target
                assert sha(_ws.resource(target/'host.c'))==previous['host_sha256'],target
                for filename in ('rvv.c','host.c'):shutil.copyfile(_ws.resource(source/filename),target/filename)
                shutil.rmtree(source);removed+=1
            else:source.rename(target)
        common_host=sha(_ws.resource(target/'host.c'))
        for row in group:
            old=_ws.resource(Path(row['directory']))
            # Keep the exact historical checker model if another checked model
            # was chosen as canonical. No extra production RVV copy is retained.
            if old not in (source,target) and old.exists() and row['host_sha256']!=common_host:
                if any(c.get('host_sha256')==row['host_sha256'] for c in checks):
                    snapshot=_ws.resource(_ws.resource(_ws.resource(directory/'validation')/old.name)/'host_model.c')
                    snapshot.parent.mkdir(parents=True,exist_ok=True)
                    shutil.copyfile(_ws.resource(old/'host.c'),snapshot)
            row.setdefault('original_variant',old.name)
            row.setdefault('historical_host_sha256',row['host_sha256'])
            migration.append(dict(original_variant=row['original_variant'],directory=target.name,vlen=row['vlen']))
            row.update(directory=str(target),host_sha256=common_host,vlen_agnostic=True,
                       fixed_active_vl=case['ranges'][case['vector_axis']],compatible_vlens=list(VLENS),
                       useful_lmul_vlens=[v for v in VLENS if useful_lmul(case['ranges'][case['vector_axis']],v,row['lmul'])])
            if old not in (source,target) and old.exists():shutil.rmtree(old);removed+=1
    write_metadata(rows)
    data.update(storage_layout='agnostic_without_vlen_prefix_and_specialized',
                physical_kernels=len({r['directory'] for r in rows}),agnostic_kernels=agnostic,
                dependent_kernels=sum(not r.get('vlen_agnostic') for r in rows),variants=rows)
    manifest.write_text(json.dumps(data,indent=2)+'\n')
    (_ws.resource(directory/'unrolls/layout_migration.json')).write_text(json.dumps(migration,indent=2)+'\n')
    kernels=[metadata(group) for group in _storage_groups(rows)]
    (_ws.resource(directory/'unrolls/kernels.json')).write_text(json.dumps(dict(case=case['name'],kernels=kernels),indent=2)+'\n')
    return dict(case=case['name'],agnostic=agnostic,dependent=data['dependent_kernels'],removed_copies=removed,
                physical_kernels=data['physical_kernels'])


def _storage_groups(rows):
    groups=collections.defaultdict(list)
    for row in rows:groups[row['directory']].append(row)
    return groups.values()


def organize(root):
    results=[organize_case(d) for d in sorted(_ws.iterdir(root)) if (_ws.resource(d/'case.json')).exists()]
    summary={key:sum(r[key] for r in results) for key in ('agnostic','dependent','removed_copies','physical_kernels')}
    summary.update(cases=len(results),minimum_vlen=256,vlens=list(VLENS),source_instructions_changed=False,details=results)
    (_ws.resource(root/'storage_summary.json')).write_text(json.dumps(summary,indent=2)+'\n')
    return summary


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--out-dir',type=Path,required=True)
    result=organize(_ws.resource(p.parse_args().out_dir.resolve()));print(json.dumps({k:v for k,v in result.items() if k!='details'},indent=2))
