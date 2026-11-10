#!/usr/bin/env python3
"""Six v2 RVV specimens: checked host lifetimes/traffic and two Spike VLENs."""
import concurrent.futures
import gzip
import json
import os
from pathlib import Path
import re
import prepare as base
import pool_emit
import produce_pool as production
import spike_smoke as spike

OUT=base.VALIDATION
POOL=base.CATALOGUE


def generate(sample_rows=None):
    rows=[]
    for row in (json.loads((POOL/'pilot_rows.json').read_text()) if sample_rows is None else sample_rows):
        r=row.copy();source=base.ROOT/r['source']
        metadata=json.loads((base.ROOT/r['baseline_metadata']).read_text())
        r['metadata']=metadata;r['baseline_source']=str(source)
        directory=OUT/r['group']/r['name'];directory.mkdir(parents=True,exist_ok=True)
        produced=base.case_dir(r)
        result=json.loads((produced/'result.json').read_text())
        assert result['audit']['passed']
        assert all(production.sha(produced/name)==h for name,h in result['artifacts'].items())
        function=result['function']
        rvv,scalar,info=pool_emit.generate(source,metadata,r['lmul'],r['lowering_factors'],r['mode'])
        assert pool_emit.linked_source(rvv,function)==(produced/'rvv.c').read_text()
        host,_,same=pool_emit.generate(source,metadata,r['lmul'],r['lowering_factors'],r['mode'],True)
        assert info==same
        (directory/'host.c').write_text(host);(directory/'scalar.c').write_text(scalar)
        (directory/'rvv.c').write_text((produced/'rvv.c').read_text())
        r.update(directory=str(directory),function=function,lowering=info,
                 object_path=str(produced/'rvv.o'),
                 artifacts={n:production.sha(directory/n) for n in ['host.c','scalar.c','rvv.c']})
        rows.append(r)
    (OUT/'specimens.json').write_text(json.dumps(rows,indent=2)+'\n')
    return rows


def native(row):
    directory=Path(row['directory']);vl=7
    key={n:production.sha(directory/n) for n in ['host.c','scalar.c']}
    record=directory/'host.json'
    if record.exists():
        old=json.loads(record.read_text())
        if old.get('complete') and old.get('sources')==key and old.get('log_sha256')==production.sha(directory/'host.log'):
            return old
    result=dict(name=row['name'],group=row['group'],complete=False,sources=key,host_vlmax=vl)
    try:
        checker=base.HERE/('scalar/flat/check_flat.c' if row['layout']=='flat' else 'validation/check.c')
        shape=base.LAYERS[row['layer']]
        defs=[f'-D{k}={v}' for k,v in dict(N=row['batch'],**shape,NHWC=int(row['layout']=='nhwc')).items()]
        command=['clang','-O0','-march=native','-std=c99','-fno-fast-math','-ffp-contract=off',
                 '-fsanitize=undefined,bounds','-Wno-unknown-pragmas',f'-DDI_HOST_VLMAX={vl}',
                 *defs,'-I'+str(checker.parent),'host.c',str(checker),'-lm','-o','host.check']
        result['compile_command']=command
        assert base.operation(command,directory,directory/'host.build.log',180)==0
        assert base.operation([str(directory/'host.check')],directory,directory/'host.log',180)==0
        log=(directory/'host.log').read_text()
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
        result.update(complete=True,traffic=traffic,log_sha256=production.sha(directory/'host.log'))
    except Exception as error:
        result['error']=repr(error)
    record.write_text(json.dumps(result,indent=2)+'\n')
    print('V2 HOST',row['group'],result['complete'],result.get('error',''),flush=True)
    return result

