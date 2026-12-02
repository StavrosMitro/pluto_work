#!/usr/bin/env python3
"""Static retained-source catalogue/audit for the batch-only dInput pool."""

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

import csv
import hashlib
import json
from pathlib import Path
import re
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    pool=json.loads((_ws.resource(OUT/'catalogue/pool.json')).read_text())
    manifest=json.loads((_ws.resource(OUT/'catalogue/manifest.json')).read_text())
    numeric=json.loads((_ws.resource(OUT/'validation/summary.json')).read_text())
    assert manifest['summary']['complete'] and numeric['complete']
    lookup={(r['group'],r['name']):r for r in pool['rows']};catalogue=[];compiled=0;source_hashes={}
    assert len(manifest['results'])==len(lookup)==pool['kernels']
    for result in manifest['results']:
        row=lookup[(result['group'],result['name'])];directory=_ws.resource(ROOT/result['directory'])
        assert result['processed'] and result['sources_generated']
        source=_ws.resource(ROOT/row['source']);source_hashes.setdefault(str(source),sha(source))
        assert source_hashes[str(source)]==row['source_sha256']==result['lowering']['source_sha256']
        assert str(source).startswith(str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/tiled_scalar')))
        for p,h in result['artifacts'].items():assert sha(_ws.resource(directory/p))==h,(directory,p)
        text=(_ws.resource(directory/'rvv.c')).read_text()
        assert 'vsetvli' in text and f'e32, m{row["lmul"]}' in text
        assert row['registers']==result['lowering']['registers_reserved']<=32
        assert row['factors']['r']==row['factors']['s']==3
        assert result['lowering']['tap_loop_changes']>0
        if row['mode']=='sl':
            metrics=result['lowering']['metrics']
            assert metrics.get('I_load_statements',0)>0
            assert metrics.get('slide_statements',0)==2*metrics['I_load_statements'],(row['group'],row['name'])
        if row['layout']!='nhwc' and row['mode']=='ld':assert row['lmul']==8
        if not row['control']:assert 28<=row['registers']<=32 and row['output_main_coverage']['fraction']>=.75
        if result.get('compiled'):
            assert result['audit']['passed'],result['audit'];compiled+=1
        starts=set()
        for assembly in re.findall(r'asm volatile\("([^"\n]+)"',text):
            starts.update(map(int,re.findall(r'\bv(\d+)\b',assembly)))
        assert starts and all(r%row['lmul']==0 and r+row['lmul']<=32 for r in starts)
        assert len({r+j for r in starts for j in range(row['lmul'])})<=row['registers']
        catalogue.append(dict(group=row['group'],name=row['name'],mode=row['mode'],lmul=row['lmul'],
            **{'U'+a:row['factors'][a] for a in ('n','c','h','w','k','r','s')},
            registers=row['registers'],max_avl=row['max_avl'],control=row['control'],
            eligible_tags=','.join(row['eligible_tags']),compiled_audit='PASS' if result.get('compiled') else 'not_sampled',
            scalar=row['source'],rvv=str(_ws.relative(_ws.resource(directory/'rvv.c'), ROOT))))
    assert len(source_hashes)==18
    for sample in json.loads((_ws.resource(OUT/'validation/specimens.json')).read_text()):
        assert sha(_ws.resource(ROOT/sample['production_source']))==sample['artifacts']['rvv.c']
    summary=dict(complete=True,sources=len(catalogue),main=pool['main_kernels'],controls=pool['controls'],
          static_source_checks=len(catalogue),compiled_audits=compiled,
          host_checks=numeric['host_checks'],spike_checks=numeric['spike_checks'],
          full_binary_dedup=False,all_sources_numerically_executed=False,fpga_run=False,
          pool_sha256=sha(_ws.resource(OUT/'catalogue/pool.json')),manifest_sha256=sha(_ws.resource(OUT/'catalogue/manifest.json')),
          numeric_summary_sha256=sha(_ws.resource(OUT/'validation/summary.json')))
    summary['access_policy']='slides_preferred_2plus1'
    (_ws.resource(OUT/'catalogue/FINAL_AUDIT.json')).write_text(json.dumps(summary,indent=2)+'\n')
    with (_ws.resource(OUT/'catalogue/kernels.csv')).open('w',newline='') as f:
        writer=csv.DictWriter(f,list(catalogue[0]));writer.writeheader();writer.writerows(catalogue)
    print(json.dumps(summary,indent=2))
if __name__=='__main__':main()
