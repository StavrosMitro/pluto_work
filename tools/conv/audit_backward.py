#!/usr/bin/env python3
"""Static provenance, budget, compiled-code and sampled-result report."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import json
from pathlib import Path
import re
import sys
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
import batch_tiling as batch
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')))
import produce_pool as production

def main():
    checks={};scalar=[]
    for kind,folder in [('di','dinput'),('dw','dweights')]:
        summary=json.loads((_ws.resource(_ws.resource(ROOT/folder)/'batch_only/summary.json')).read_text())
        assert summary['complete'] and len(summary['results'])==18
        for row in summary['results']:
            directory=(_ws.resource(ROOT/row['output'])).parent
            for p,h in row['artifacts'].items():assert batch.sha(_ws.resource(directory/p))==h
            assert row['batch_tile']==batch.choose_batch(kind,row['layout'],row['shape'])
            assert row['footprint']==batch.footprint(kind,row['layout'],row['shape'],row['batch_tile'])
            assert row['footprint']['total']<=batch.CACHE
            if row['next_batch_footprint']:assert row['next_batch_footprint']['total']>batch.CACHE
            scalar.append(row)
    checks['scalar_sources']=len(scalar);checks['scalar_native_samples']=sum(r['check']['result']=='PASS' for r in scalar)
    direct=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_batch_only/summary.json')).read_text())
    assert direct['complete'];objects=[]
    for row in direct['results']:
        directory=_ws.resource(ROOT/row['directory'])
        for p,h in row['artifacts'].items():assert batch.sha(_ws.resource(directory/p))==h
        assert row['lowering']['source_sha256']==batch.sha(_ws.resource(ROOT/row['source']))
        assert row['lowering']['registers_reserved']<=32
        info=row['lowering'];text=(_ws.resource(directory/'rvv.c')).read_text()
        if info['horizontal_reduction']:
            assert info.get('chunk_paths') == 1
            assert 'dw_full_end' not in text and 'dw_tail' not in text
            assert text.count('vmv.s.x v0, zero')==1
            paths=re.findall(r'/\* DW_STRIP_CHUNK_BEGIN \*/(.*?)/\* DW_STRIP_CHUNK_END \*/',text,re.S)
            assert len(paths)==1 and 'vsetvli' not in paths[0]
            if info.get('invariant_vl'):
                assert text.count('vsetvli')==1
            else:assert re.search(r'vsetvli[^;]+;\s*/\* DW_STRIP_CHUNK_BEGIN',text)
        if info['mode']=='sl':
            assert info['unroll_s']==3
            for body in paths:
                assert body.count('vfslide1down.vf')==2
                assert body.count('vle32.v')==2 # G and I; reuse, not early-load pipelining
        elif row['layout']!='nhwc':assert info['lmul']==8 and info['unroll_s']==1
        if row['sampled']:
            assert row['host_check']==row['object_audit']=='PASS';objects.append((_ws.resource(directory/'rvv.o'),row['lowering']['lmul'],row['lowering']['registers_reserved']))
    checks.update(dw_direct_sources=direct['sources'],dw_direct_host_samples=direct['host_checks'])
    gemm=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/im2col_gemm/summary.json')).read_text());assert gemm['complete']
    for row in gemm['results']:
        assert batch.sha(_ws.resource(ROOT/row['source']))==row['source_sha256']
        assert row['workspace']['total']<=batch.CACHE
        if row['next_workspace']:assert row['next_workspace']['total']>batch.CACHE
        assert row['shape']['K']%16==0 and row['dimensions']['N']%2==0
    for bits in (16,32):
        directory=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/im2col_gemm/kernel');meta=json.loads((_ws.resource(directory/f'gemm{bits}.json')).read_text())
        assert batch.sha(_ws.resource(Path(meta['source'])))==meta['source_sha256']
        assert batch.sha(_ws.resource(directory/f'gemm{bits}.c'))==meta['local_sha256']
    checks['im2col_gemm_sources']=gemm['sources'];measurements=[];spike_checks=0
    for suite in ('direct','gemm'):
        tests=json.loads((_ws.resource(_ws.resource(_workspace_root / 'tools/conv/audits/backward_validation')/(suite+'_summary.json'))).read_text());assert tests['complete']
        spike_checks+=tests['spike_checks']
        for r in tests['results']:
            directory=_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'tools/conv/audits/backward_validation')/suite)/r['row']['directory'].replace('/','__'))
            assert r['key']['source']==batch.sha(_ws.resource(_ws.resource(ROOT/r['row']['directory'])/'rvv.c'))
            for p,h in r['artifacts'].items():assert batch.sha(_ws.resource(directory/p))==h
            if suite=='gemm':
                assert r['key']['gemm']==batch.sha(_ws.resource(ROOT/r['row']['gemm']))
                objects += [(_ws.resource(directory/'gemm.o'),1,32),(_ws.resource(directory/'rvv.o'),1,32)]
            else:
                info=r['row']['lowering']
                objects.append((_ws.resource(directory/'rvv.o'),info['lmul'],info['registers_reserved']))
            for c in r['checks']:
                assert c['result']=='PASS'
                measurements.append(dict(suite=suite,layout=r['row']['layout'],layer=r['row']['layer'],
                    N=r['row']['shape']['N'],precision=r['row'].get('bits',32),
                    lmul=r['row'].get('lowering',{}).get('lmul',''),vlen=c['vlen'],instret=c['instret'],phases=c['phases'] or ''))
    checks['dw_spike_checks']=spike_checks
    compiled=[];seen=set()
    for obj,m,budget in objects:
        h=batch.sha(obj)
        if h in seen:continue
        seen.add(h)
        dis=_ws.resource(_ws.resource(_workspace_root / 'tools/conv/audits/backward_validation')/('audit_'+h+'.txt'))
        batch.operation([str(_ws.resource(production.toolchain.CC.with_name('llvm-objdump'))),'--no-show-raw-insn','--mattr=+v,+f,+zfh,+zvfh','-d',str(obj)],dis.parent,dis.name)
        text=dis.read_text();normalized=re.sub(r'\bflh\b','flw',text);normalized=re.sub(r'\bfsh\b','fsw',normalized)
        audit=production.audit(normalized,dict(mode='ld',lmul=m,registers=budget),dict(metrics={}))
        assert audit['passed'],(obj,audit)
        compiled.append(dict(object=str(_ws.relative(obj, ROOT)),sha256=h,audit=audit))
    checks['distinct_sampled_object_audits']=len(compiled)
    result=dict(complete=True,checks=checks,objects=compiled,fpga_run=False,
                validation='Sampled numerical/compiled checks, not exhaustive or a generic FP16 accuracy proof')
    batch.save(_ws.resource(_workspace_root / 'results/conv/backward_validation/FINAL_AUDIT.json'),result)
    with (_ws.resource(_workspace_root / 'results/conv/backward_validation/measurements.csv')).open('w',newline='') as f:
        writer=csv.DictWriter(f,list(measurements[0]));writer.writeheader();writer.writerows(measurements)
    print(json.dumps(checks,indent=2))
if __name__=='__main__':main()
