#!/usr/bin/env python3
"""Six v2 RVV specimens: checked host lifetimes/traffic and two Spike VLENs."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures
import gzip
import json
from workspace_paths import os
from pathlib import Path
import re
import prepare as base
import pool_emit
import produce_pool as production
import spike_smoke as spike

OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation')
POOL=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue')


def generate(sample_rows=None):
    rows=[]
    for row in (json.loads((_ws.resource(POOL/'pilot_rows.json')).read_text()) if sample_rows is None else sample_rows):
        r=row.copy();source=_ws.resource(base.ROOT/r['source'])
        metadata=json.loads((_ws.resource(base.ROOT/r['baseline_metadata'])).read_text())
        r['metadata']=metadata;r['baseline_source']=str(source)
        directory=_ws.resource(_ws.resource(OUT/r['group'])/r['name']);directory.mkdir(parents=True,exist_ok=True)
        produced=base.case_dir(r)
        result=json.loads((_ws.resource(produced/'result.json')).read_text())
        assert result['audit']['passed']
        assert all(production.sha(produced/name)==h for name,h in result['artifacts'].items())
        function=result['function']
        rvv,scalar,info=pool_emit.generate(source,metadata,r['lmul'],r['lowering_factors'],r['mode'])
        assert pool_emit.linked_source(rvv,function)==(_ws.resource(produced/'rvv.c')).read_text()
        host,_,same=pool_emit.generate(source,metadata,r['lmul'],r['lowering_factors'],r['mode'],True)
        assert info==same
        (_ws.resource(directory/'host.c')).write_text(host);(_ws.resource(directory/'scalar.c')).write_text(scalar)
        (_ws.resource(directory/'rvv.c')).write_text((_ws.resource(produced/'rvv.c')).read_text())
        r.update(directory=str(directory),function=function,lowering=info,
                 object_path=str(_ws.resource(produced/'rvv.o')),
                 artifacts={n:production.sha(_ws.resource(directory/n)) for n in ['host.c','scalar.c','rvv.c']})
        rows.append(r)
    (_ws.resource(OUT/'specimens.json')).write_text(json.dumps(rows,indent=2)+'\n')
    return rows


def native(row):
    directory=_ws.resource(Path(row['directory']));vl=7
    key={n:production.sha(_ws.resource(directory/n)) for n in ['host.c','scalar.c']}
    record=_ws.resource(directory/'host.json')
    if record.exists():
        old=json.loads(record.read_text())
        if old.get('complete') and old.get('sources')==key and old.get('log_sha256')==production.sha(_ws.resource(directory/'host.log')):
            return old
    result=dict(name=row['name'],group=row['group'],complete=False,sources=key,host_vlmax=vl)
    try:
        checker=_ws.resource(base.HERE/('scalar/flat/check_flat.c' if row['layout']=='flat' else 'validation/check.c'))
        shape=base.LAYERS[row['layer']]
        defs=[f'-D{k}={v}' for k,v in dict(N=row['batch'],**shape,NHWC=int(row['layout']=='nhwc')).items()]
        command=['clang','-O0','-march=native','-std=c99','-fno-fast-math','-ffp-contract=off',
                 '-fsanitize=undefined,bounds','-Wno-unknown-pragmas',f'-DDI_HOST_VLMAX={vl}',
                 *defs,'-I'+str(checker.parent),'host.c',str(checker),'-lm','-o','host.check']
        result['compile_command']=command
        assert base.operation(command,directory,_ws.resource(directory/'host.build.log'),180)==0
        assert base.operation([str(_ws.resource(directory/'host.check'))],directory,_ws.resource(directory/'host.log'),180)==0
        log=(_ws.resource(directory/'host.log')).read_text()
        assert 'runtime error:' not in log and 'RESULT PASS' in log
        found=re.search(r'^QUALITY_TRAFFIC I=(\d+) W=(\d+) OREAD=(\d+) OWRITE=(\d+) SLIDE=(\d+) FMA=(\d+) ZERO=(\d+)$',log,re.M)
        assert found
        traffic=dict(zip(['input_elements','weight_elements','output_read_elements','output_write_elements',
                          'slides','fma_elements','zero_elements'],map(int,found.groups())))
        width=shape['Q']+(2 if row['layout']=='flat' else 0)
        outputs=row['batch']*shape['C']*shape['P']*width
        assert traffic['fma_elements']==outputs*shape['K']*9
        assert traffic['zero_elements']==outputs
        assert traffic['output_write_elements']-traffic['output_read_elements']==outputs
        ktile=row['cache_tiles']['k']
        if row['layout']=='nhwc' and ktile<shape['K']:
            assert traffic['output_read_elements']>0,'Later K tiles must load partial dX'
        if row['mode']=='sl':assert traffic['slides']>0
        result.update(complete=True,traffic=traffic,log_sha256=production.sha(_ws.resource(directory/'host.log')))
    except Exception as error:
        result['error']=repr(error)
    record.write_text(json.dumps(result,indent=2)+'\n')
    print('V2 HOST',row['group'],result['complete'],result.get('error',''),flush=True)
    return result

