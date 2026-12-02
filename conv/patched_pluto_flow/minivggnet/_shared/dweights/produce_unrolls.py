#!/usr/bin/env python3
"""Generate direct dW output blocks; im2col/GEMM is outside this sweep."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
from collections import Counter
import concurrent.futures
import hashlib
import itertools
import json
from pathlib import Path
import sys
import time
import unroll_kernels as kernels
import produce_direct as baseline
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(ROOT));import batch_tiling as batch
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled')

def selection():
    scalar=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/summary.json')).read_text());assert scalar['complete']
    # NHWC (RSCK dW) batch-only bases come from produce_nhwc.py.
    rsck=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/nhwc_pluto_summary.json')).read_text());assert rsck['complete']
    metas=scalar['results']+[r for r in rsck['results'] if r['policy']=='batch']
    assert all(r['innermost_axis']=='k' for r in metas if r['layout']=='nhwc')
    tags=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue/pool.json')).read_text())['tags'];rows=[]
    for meta in metas:
        layout=meta['layout'];sh=meta['shape'];nhwc=layout=='nhwc'
        # NHWC: k SIMD, one shared G vector buffer, c/r/s output blocks.
        extent=sh['K'] if nhwc else sh['Q'] if layout=='nchw' else sh['P']*(sh['Q']+2)
        for m in (1,2,4,8):
            eligible=[tag for tag,v in tags.items() if m==1 or v//32*(m//2)<extent]
            if not eligible:continue
            for uk,uc,ur,us in itertools.product((1,) if nhwc else range(1,min(sh['K'],32//m)+1),
                    range(1,min(sh['C'],32//m)+1),range(1,4),
                    range(1,4) if nhwc else (3,) if m<8 else (1,)):
                a=uk*uc*ur*us
                pipeline=not nhwc and uc*ur>=2 and (a+uk+4)*m<=32
                nt=1 if nhwc else 4 if pipeline else 1
                budget=(a+nt+(0 if nhwc else uk))*m
                if budget>32:continue
                share=(sh['K']//uk*uk/sh['K'])*(sh['C']//uc*uc/sh['C'])*(3//ur*ur/3)*(3//us*us/3)
                for un in (1,2):
                    name=f'k{uk}c{uc}r{ur}s{us}_n{un}_m{m}_'+('ld' if nhwc else 'sl' if us==3 else 'ld')
                    group=f'{layout}_{meta["layer"]}_n{sh["N"]}'
                    rows.append(dict(group=group,name=name,layout=layout,layer=meta['layer'],shape=sh,
                        factors=dict(k=uk,c=uc,r=ur,s=us),reduction_unroll_n=un,lmul=m,
                        output_accumulators=a,registers=budget,input_buffers=nt,G_vectors=0 if nhwc else uk,
                        forward_pipeline=pipeline,main_coverage=share,eligible_tags=eligible,
                        high_occupancy=28<=budget<=32,coverage_at_least_75_percent=share>=.75,
                        source=meta['output'],source_sha256=batch.sha(_ws.resource(ROOT/meta['output'])),
                        directory=str(_ws.relative(_ws.resource(_ws.resource(OUT/group)/name), ROOT)),scalar_metadata=meta))
    return rows

def select_samples(rows):
    # Deliberately few: both layers, layout-specific paths, maximal register
    # pressure, cleanup and non-power-of-two blocks, plus n-unroll/tile tails.
    choices=[('nhwc','conv1_2',16,1,dict(k=1,c=3,r=3,s=3),2),
             ('nhwc','conv2_2',32,4,dict(k=1,c=2,r=1,s=3),1),
             ('nhwc','conv2_2',16,8,dict(k=1,c=3,r=1,s=1),2),
             ('nchw','conv1_2',16,1,dict(k=2,c=1,r=3,s=3),2),
             ('flat','conv2_2',16,2,dict(k=1,c=3,r=1,s=3),1),
             ('nchw','conv1_2',16,4,dict(k=1,c=2,r=1,s=3),1),
             ('flat','conv2_2',32,8,dict(k=1,c=1,r=2,s=1),2)]
    selected=[]
    for layout,layer,n,m,factors,un in choices:
        match=[r for r in rows if (r['layout'],r['layer'],r['shape']['N'],r['lmul'],r['factors'],r['reduction_unroll_n'])==(layout,layer,n,m,factors,un)]
        assert len(match)==1,(layout,layer,n,m,factors,un);selected.extend(match)
    return selected

def produce(job):
    row,sampled,provenance=job;d=_ws.resource(ROOT/row['directory']);d.mkdir(parents=True,exist_ok=True)
    key=hashlib.sha256(json.dumps([row,provenance],sort_keys=True).encode()).hexdigest();record=_ws.resource(d/'result.json')
    if record.exists():
        old=json.loads(record.read_text())
        if old.get('key')==key and old.get('complete') and all(batch.sha(_ws.resource(d/p))==h for p,h in old['artifacts'].items()):return old
    meta=row['scalar_metadata'];source=_ws.resource(ROOT/row['source']);assert batch.sha(source)==row['source_sha256']
    text,scalar,info=kernels.generate(source,meta,row['lmul'],row['factors'],row['reduction_unroll_n'])
    assert info['registers_reserved']==row['registers'],(row,info)
    if record.exists():
        old=json.loads(record.read_text())
        same=(old.get('complete') and old.get('lowering')==info and
              old.get('artifacts',{}).get('rvv.c')==hashlib.sha256(text.encode()).hexdigest() and
              old.get('artifacts',{}).get('scalar_unrolled.c')==hashlib.sha256(scalar.encode()).hexdigest() and
              all(batch.sha(_ws.resource(d/p))==h for p,h in old['artifacts'].items()))
        if same and sampled:
            host,_,_=kernels.generate(source,meta,row['lmul'],row['factors'],row['reduction_unroll_n'],True)
            same=old.get('host_check')==old.get('object_audit')=='PASS' and hashlib.sha256(host.encode()).hexdigest()==old['artifacts'].get('host.c')
        if same:
            old['key']=key;old['reuse_reason']='Identical RVV, scalar and host bodies; provenance-only edit'
            batch.save(record,old);return old
    (_ws.resource(d/'rvv.c')).write_text(text);(_ws.resource(d/'scalar_unrolled.c')).write_text(scalar)
    result={k:v for k,v in row.items() if k!='scalar_metadata'}
    result.update(key=key,lowering=info,sampled=sampled,host_check='not_sampled',object_audit='not_sampled',complete=True,fpga_run=False)
    if sampled:
        host,_,host_info=kernels.generate(source,meta,row['lmul'],row['factors'],row['reduction_unroll_n'],True)
        assert host_info==info; (_ws.resource(d/'host.c')).write_text(host)
        defs=[f'-D{k}={v}' for k,v in dict(**row['shape'],LAYOUT={'nchw':0,'nhwc':1,'flat':2}[row['layout']]).items()]
        command=['clang','-O2','-march=native','-std=gnu99','-fno-fast-math','-ffp-contract=off',
                 '-fsanitize=undefined,bounds','-DDW_HOST_VLMAX=7',*defs,'-I'+str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')),
                 'host.c',str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')),'-lm','-o','host.check']
        batch.operation(command,d,'host.build.log');log=batch.operation([str(_ws.resource(d/'host.check'))],d,'host.log',300)
        assert 'RESULT PASS' in log;result['host_check']='PASS'
        batch.operation([str(baseline.CC),*baseline.FLAGS,'-c','rvv.c','-o','rvv.o'],d,'compile.log')
        dis=batch.operation([str(_ws.resource(baseline.CC.with_name('llvm-objdump'))),'--no-show-raw-insn','--mattr=+v,+f','-d','rvv.o'],d,'disassembly.txt')
        sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')));import produce_pool as audit
        result['audit']=audit.audit(dis,dict(mode='ld',lmul=row['lmul'],registers=row['registers']),dict(metrics={}))
        assert result['audit']['passed'],(row['name'],result['audit'])
        assert ('vfredusum.vs' in dis)==info['horizontal_reduction']
        if info['mode']=='sl':assert 'vfslide1down.vf' in dis
        # Integer spills are reported, not hidden by the FP/vector spill test.
        result['scalar_stack_sites']=len(__import__('re').findall(r'\b(?:ld|sd|lw|sw)\s+[^\n]*\(sp\)',dis))
        result['object_audit']='PASS'
    result['artifacts']={p.name:batch.sha(p) for p in _ws.iterdir(d) if p.is_file() and p.name!='result.json'}
    batch.save(record,result);return result

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--pilot',action='store_true');args=parser.parse_args()
    OUT.mkdir(exist_ok=True);rows=selection();samples=select_samples(rows);chosen={(r['group'],r['name']) for r in samples}
    provenance=dict(sources={str(_ws.relative(p, ROOT)):batch.sha(p) for p in (_ws.resource(Path(__file__)),_ws.resource(Path(kernels.__file__)),_ws.resource(Path(kernels.lower.__file__)),_ws.resource(Path(kernels.format_rvv.__file__)))},
                    compiler_sha256=batch.sha(baseline.CC),flags=baseline.FLAGS)
    batch.save(_ws.resource(OUT/'selection.json'),dict(kernels=len(rows),rows=rows,provenance=provenance,im2col_gemm_changed=False))
    batch.save(_ws.resource(OUT/'samples.json'),samples)
    started=time.monotonic();work=samples if args.pilot else rows;results=[]
    def report():
        counts=Counter((r['layout'],r['layer']) for r in results)
        summary=dict(complete=len(results)==len(work) and all(r['complete'] for r in results),pilot=args.pilot,
            expected=len(work),sources=len(results),full_pool=len(rows),results=results,
            counts={f'{a}_{b}':n for (a,b),n in counts.items()},host_checks=sum(r['host_check']=='PASS' for r in results),
            compiled_audits=sum(r['object_audit']=='PASS' for r in results),im2col_gemm_changed=False,fpga_run=False,
            generated_by=provenance,numerical_validation='Sampled only; no per-source spill/correctness certification')
        batch.save(_ws.resource(OUT/('pilot_summary.json' if args.pilot else 'summary.json')),summary)
    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        for result in workers.map(produce,[(r,(r['group'],r['name']) in chosen,provenance) for r in work]):
            results.append(result)
            if len(results)%50==0 or args.pilot:print('UNROLL',len(results),'/',len(work),round(time.monotonic()-started),'s',result['group'],result['name'],flush=True)
            if len(results)%100==0:report()
    report();print('UNROLL COMPLETE',len(results),'sources; sampled host/object',sum(r['host_check']=='PASS' for r in results),flush=True)

if __name__=='__main__':main()
