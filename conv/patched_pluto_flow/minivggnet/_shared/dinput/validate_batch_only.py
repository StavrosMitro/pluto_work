#!/usr/bin/env python3
"""Four representative batch-only dInput kernels, including Flat m8/full t."""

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
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import prepare as base
import produce_pool as production
import validation_helpers as validation
import spike_smoke as spike

POOL=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation')

def spike_key(row,rt):
    checker=_ws.resource(base.HERE/('scalar/flat/check_flat.c' if row['layout']=='flat' else 'validation/check.c'))
    value=dict(name=row['name'],sources=row['artifacts'],driver=spike.driver([row]),
               object=production.sha(_ws.resource(Path(row['object_path']))),checker=production.sha(checker),
               runtime={p.name:production.sha(p) for p in rt},flags=spike.FLAGS)
    return hashlib.sha256(json.dumps(value,sort_keys=True).encode()).hexdigest()

def main():
    base.limit();OUT.mkdir(parents=True,exist_ok=True)
    os.environ['UBSAN_OPTIONS']='halt_on_error=1:print_stacktrace=1'
    pool=json.loads((_ws.resource(POOL/'pool.json')).read_text())
    requested=[('nchw','conv1_2',32,2,'sl'),('nhwc','conv2_2',32,1,'db'),
               ('flat','conv1_2',64,8,'ld'),('flat','conv2_2',16,2,'sl')]
    selected=[]
    for layout,layer,n,m,mode in requested:
        matches=[r for r in pool['rows'] if not r['control'] and
            (r['layout'],r['layer'],r['batch'],r['lmul'],r['mode'],r['factors']['k'])==(layout,layer,n,m,mode,8)]
        selected.append(max(matches,key=lambda r:(r['registers'],r['factors']['n'],r['name'])))
    # Generate/compile these few samples early. The background full producer
    # reuses them under precisely the same key/provenance when it reaches them.
    production.OUT=POOL
    provenance=json.loads((_ws.resource(POOL/'provenance.json')).read_text())
    for row in selected:
        key=hashlib.sha256(json.dumps([row,provenance],sort_keys=True).encode()).hexdigest()
        result=production.produce((row,key,True,True,{}))
        assert result['processed'] and result['audit']['passed'],result.get('error',result.get('audit'))
    validation.OUT=OUT;validation.POOL=POOL
    rows=validation.generate(selected)
    with concurrent.futures.ThreadPoolExecutor(2) as workers:hosts=list(workers.map(validation.native,rows))
    production.save(_ws.resource(OUT/'host_summary.json'),dict(complete=all(r['complete'] for r in hosts),results=hosts))
    assert all(r['complete'] for r in hosts)
    spike.OUT=_ws.resource(OUT/'spike');spike.OUT.mkdir(exist_ok=True);rt=spike.runtime()
    for row in rows:(_ws.resource(spike.OUT/row['group'])).mkdir(exist_ok=True)
    def check(row):
        prior=_ws.resource(_ws.resource(spike.OUT/row['group'])/'spike.json')
        if prior.exists():
            old=json.loads(prior.read_text())
            if (_ws.resource(prior.parent/'study.elf')).exists() and old.get('complete') and old.get('elf_sha256')==spike.sha(_ws.resource(prior.parent/'study.elf')) and old.get('validated_source_key')==spike_key(row,rt):return old
        result=spike.group_check((row['group'],[row]),rt)
        if result['complete']:
            result['validated_source_key']=spike_key(row,rt);production.save(prior,result)
        return result
    with concurrent.futures.ThreadPoolExecutor(2) as workers:results=list(workers.map(check,rows))
    summary=dict(complete=all(r['complete'] for r in results),kernels=len(rows),host_checks=len(hosts),
                 spike_checks=sum(len(r['checks']) for r in results),vlens=[256,4096],datasets=1,
                 results=results,fpga_run=False,scope='Sampled; includes full-t Flat m8 at VLMAX1024 on VLEN4096')
    production.save(_ws.resource(OUT/'summary.json'),summary)
    assert summary['complete']
    print('BATCH DINPUT VALIDATION',len(hosts),summary['spike_checks'],'PASS',flush=True)

if __name__=='__main__':main()
