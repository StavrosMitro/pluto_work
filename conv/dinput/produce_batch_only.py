#!/usr/bin/env python3
"""Existing dInput RVV lowering/unroll rules on the new batch-only schedules."""
import concurrent.futures
import hashlib
import json
from pathlib import Path
import time
import prepare as base
import select_pool as selector
import produce_pool as production


OUT=base.CATALOGUE

def initialize():
    base.limit();production.OUT=OUT



def pilot_rows(pool):
    requested=[('nchw','conv1_2',32,2,'sl'),('nchw','conv2_2',64,1,'sl'),
               ('flat','conv1_2',64,4,'sl'),('flat','conv2_2',16,2,'sl'),
               ('nhwc','conv1_2',16,2,'db'),('nhwc','conv2_2',32,1,'db')]
    rows=[]
    for layout,layer,batch,m,mode in requested:
        matches=[r for r in pool['rows'] if not r['control'] and
                 (r['layout'],r['layer'],r['batch'],r['lmul'],r['mode'],r['factors']['k'])==(layout,layer,batch,m,mode,8)]
        axes=['n','c'] if layout=='flat' else ['n','c','h'] if layout=='nchw' else ['n','h','w']
        rows.append(max(matches,key=lambda r:(r['registers'],sum(r['factors'][a]>1 for a in axes),-max(r['factors'][a] for a in axes),r['name'])))
    return rows

def main():
    import argparse
    parser=argparse.ArgumentParser();parser.add_argument('--jobs',type=int,default=4,choices=(1,2,4))
    parser.add_argument('--pilot',action='store_true');args=parser.parse_args()
    OUT.mkdir(parents=True,exist_ok=True)
    policy=(OUT/'SWEEP_RULES.md').read_text()
    (OUT/'SWEEP_RULES.md').write_text(policy)
    pool=selector.select(base.TILED,OUT,prefer_slides=True)
    pool['scalar_root']='dinput/tiled_scalar'
    pool['access_policy']='slides_preferred_2plus1'
    production.save(OUT/'pool.json',pool)
    samples=pilot_rows(pool);sample={(r['group'],r['name']) for r in samples}
    production.save(OUT/'pilot_rows.json',samples)
    paths=[Path(__file__),base.HERE/'select_pool.py',base.HERE/'produce_pool.py',base.HERE/'prepare.py',base.HERE/'spike_smoke.py',
           base.HERE/'pool_emit.py',base.HERE/'rvv_schedule.py',base.HERE/'custom_rvv.py',
           base.ROOT/'input_stationary/ir.py',base.ROOT/'input_stationary/lift.py',base.ROOT/'batch_tiling.py']
    provenance=dict(sources={str(p.relative_to(base.ROOT)):production.sha(p) for p in paths},
                    scalar_manifest_sha256=pool['scalar_manifest_sha256'],
                    flags=production.FLAGS,compiler_sha256=production.sha(production.toolchain.CC))
    compatible=[]
    production.save(OUT/'provenance.json',provenance)
    work=samples if args.pilot else pool['rows'];results=[];started=time.monotonic()
    jobs=[(r,hashlib.sha256(json.dumps([r,provenance],sort_keys=True).encode()).hexdigest(),True,
           (r['group'],r['name']) in sample,
           {hashlib.sha256(json.dumps([r,old],sort_keys=True).encode()).hexdigest():'Selection-only slides preference; identical scalar/emitter/compiler'
            for old in compatible}) for r in work]
    initialize()
    def report(complete):
        summary=production.report(pool,results,complete)
        summary.update(scalar_root=pool['scalar_root'],cache_policy='batch_only',
                       numeric_validation='Sampled source correctness: ../validation/summary.json')
        production.save(OUT/'summary.json',summary)
        (OUT/'README.md').write_text('# dInput batch-only RVV production\n\n'+
            f"Generated {summary['sources_generated']}/{pool['kernels']} sources; "
            f"{summary['compiled']} sampled compiled audits, {summary['audit_pass']} PASS. "
            f"Complete: {complete}.\n\n"+
            'Inputs: ../tiled_scalar/. Sources: ../vectorized/ and ../unrolled/. Full vector axes. '
            'Full r/s exposure, joint output/Uk unrolls, register/coverage/useful-LMUL policy retained. '
            'Compilation and numerical execution are sampled; source generation alone is not a numerical PASS. '
            'No FPGA execution. See manifest.json, selected.json and pool.json.\n')
        return summary
    with concurrent.futures.ProcessPoolExecutor(args.jobs,initializer=initialize) as workers:
        for result in workers.map(production.produce,jobs,chunksize=1):
            results.append(result)
            if len(results)%25==0 or not result['processed']:
                print('BATCH RVV',len(results),'/',len(work),'seconds',round(time.monotonic()-started),result.get('error',''),flush=True)
            if len(results)%100==0 and not args.pilot:report(False)
    if args.pilot:production.save(OUT/'pilot_result.json',dict(results=results,complete=all(r['processed'] for r in results)))
    else:report(all(r['processed'] for r in results) and len(results)==pool['kernels'])
    assert all(r['processed'] and (not r.get('audit') or r['audit']['passed']) for r in results)

if __name__=='__main__':main()
