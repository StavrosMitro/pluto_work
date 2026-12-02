#!/usr/bin/env python3
"""Two scalar/RVV tiling policies for the independent-element FC1 update.

Reuse unchanged TileMind domains/config; stock Pluto applies every scalar tile.
Only this elementwise kernel may flatten complete rows within a cache tile.
"""
from pathlib import Path
import csv
from fractions import Fraction
import hashlib
import json
import math
import sys

ROOT = Path(__file__).resolve().parents[4]
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from flow import tile


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def width(row, flatten):
    tk, ti = row['tiles']
    return tk*ti if flatten and ti==512 else ti


def main():
    base=ROOT/'fc/tilemind_flow/minivggnet/history/fc1/update'   # Pluto flow (model/result/candidates) and common.h
    cell=ROOT/'fc/tilemind_flow/minivggnet/fc1/update/NC'
    rvv=cell/'generated'                           # new unmeasured sources; rvv/ keeps only measured kernels
    common=base/'rvv/common.h'
    model=json.loads((base/'flow/tilemind/model.json').read_text())
    raw=json.loads((base/'flow/tilemind/result.json').read_text())
    pool=json.loads((base/'flow/tilemind/candidates.json').read_text())['candidates']
    assert model['function']=='fc1_update_kernel' and len(model['band'])==2
    assert sorted(model['array_shapes'])==['d_weights','velocity','weights']
    cache=next(c for c in pool if c['tiles']==raw['tiles'])
    assert cache['tile_count']==min(c['tile_count'] for c in pool)
    decisions=[]
    policies={}
    tags={512:'L4_V512',1024:'L2_V1024',2048:'L4_V2048',4096:'L2_V4096'}
    for policy in ('cache_first','vector_aware'):
        chosen=[]
        for vlen,bitstream in tags.items():
            previous=[]
            for lmul in (1,2,4,8):
                vlmax=vlen*lmul//32
                def active(c):
                    w=width(c,policy=='vector_aware')
                    return Fraction(w,math.ceil(w/vlmax))
                candidate=cache if policy=='cache_first' else min(pool,key=lambda c:
                    (-active(c),c['tile_count'],-c['tiles'][1],-c['tiles'][0]))
                a=active(candidate)
                skip=bool(previous) and a<=max(previous)
                row=dict(policy=policy,bitstream=bitstream,vlen=vlen,lmul=lmul,
                    tiles=candidate['tiles'],footprint_bytes=candidate['footprint_bytes'],
                    tile_count=candidate['tile_count'],effective_contiguous_elements=width(candidate,policy=='vector_aware'),
                    vlmax=vlmax,average_active_elements_exact=str(a),
                    status='skipped' if skip else 'selected',
                    reason='No gain over smaller LMUL' if skip else 'eligible')
                decisions.append(row)
                if not skip:
                    previous.append(a);chosen.append(row)
        unique={tuple(r['tiles']) for r in chosen}
        assert len(unique)==1, 'This focused generator expects one scalar tiling per policy'
        sizes=list(next(iter(unique)))
        scalar=base/'flow/scalar'/('tiles_'+'_'.join(map(str,sizes)))
        if not scalar.exists():scalar=cell/'pluto'/scalar.name
        if not scalar.exists():
            result=tile(scalar,model,dict(tiles=sizes),Path.home()/'pluto/polycc',90)
            (scalar/'result.json').write_text(json.dumps(result,indent=2)+'\n')
        tk,ti=sizes
        if policy=='vector_aware':
            assert ti==512, 'Cross-row contiguous iteration requires complete rows'
            count=tk*ti
            main=f'''#include "../common.h"
void fc1_update_kernel(void)
{{
    const float lr=learning_rate;
    size_t vl;
    __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                     : "=r"(vl) : "r"((size_t){count}) : "memory");
    const size_t full=({count}/vl)*vl;
    for(int kb=0;kb<{4096//tk};kb++)
        for(size_t j=0;j<full;j+=vl) {{
            size_t q=(size_t)kb*{count}+j;
            update_strip(&weights[q/512][q%512], &velocity[q/512][q%512],
                         &d_weights[q/512][q%512],lr);
        }}
    const size_t tail={count}-full;
    if(tail) {{
        size_t tail_vl;
        __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                         : "=r"(tail_vl) : "r"(tail) : "memory");
        (void)tail_vl;
        for(int kb=0;kb<{4096//tk};kb++) {{
            size_t q=(size_t)kb*{count}+full;
            update_strip(&weights[q/512][q%512], &velocity[q/512][q%512],
                         &d_weights[q/512][q%512],lr);
        }}
    }}
}}
'''
        else:
            main=f'''#ifndef FC_UPDATE_LMUL
#define FC_UPDATE_LMUL 1
#endif
#include "../common.h"
void fc1_update_kernel(void)
{{
    const float lr=learning_rate;
    size_t vl;
    __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                     : "=r"(vl) : "r"((size_t){ti}) : "memory");
    const size_t full=({ti}/vl)*vl;
    for(int kb=0;kb<{4096//tk};kb++)
        for(int ib=0;ib<{512//ti};ib++)
            for(int k={tk}*kb;k<{tk}*kb+{tk};k++)
                for(size_t j=0;j<full;j+=vl) {{
                    size_t i=(size_t){ti}*ib+j;
                    update_strip(&weights[k][i], &velocity[k][i], &d_weights[k][i],lr);
                }}
    const size_t tail={ti}-full;
    if(tail) {{
        size_t tail_vl;
        __asm__ volatile("vsetvli %0, %1, " FC_UPDATE_VTYPE
                         : "=r"(tail_vl) : "r"(tail) : "memory");
        (void)tail_vl;
        for(int kb=0;kb<{4096//tk};kb++)
            for(int ib=0;ib<{512//ti};ib++)
                for(int k={tk}*kb;k<{tk}*kb+{tk};k++) {{
                    size_t i=(size_t){ti}*ib+full;
                    update_strip(&weights[k][i], &velocity[k][i], &d_weights[k][i],lr);
                }}
    }}
}}
'''
        directory=rvv/policy;directory.mkdir(parents=True,exist_ok=True)
        source=directory/'rvv.c'
        source.write_text('// GENERATED by select_update_policies.py; no unrolling.\n'+main)
        policies[policy]=dict(tiles=sizes,scalar=str((scalar/'out.c').relative_to(ROOT)),
            scalar_sha256=sha(scalar/'out.c'),source=str(source.relative_to(rvv)),
            source_sha256=sha(source),flatten_complete_rows=policy=='vector_aware')
        for row in chosen:
            row.update(source=str(source.relative_to(rvv)),entry='fc1_update_kernel',
                defines=['FC_UPDATE_LMUL='+str(row['lmul'])],vlen_agnostic=True,
                rvv_sha256=sha(source),common_sha256=sha(common),
                compiled=False,spike_validated=False,board_run=False)
    runs=[r for r in decisions if r['status']=='selected']
    plan=dict(physical_sources=2,shared_instruction_body='common.h',
        compiled_variants=len({(r['policy'],r['lmul']) for r in runs}),
        architecture_entries=len(runs),policies=policies,decisions=decisions,runs=runs,
        unrolling=False,fpga_executed=False,
        candidate_pool_sha256=sha(base/'flow/tilemind/candidates.json'),
        selector_sha256=sha(Path(__file__)))
    (rvv/'run_plan.json').write_text(json.dumps(plan,indent=2)+'\n')
    with (rvv/'run_plan.csv').open('w') as f:
        w=csv.DictWriter(f,fieldnames=['policy','bitstream','vlen','lmul','source','effective_contiguous_elements','vlmax'])
        w.writeheader()
        for r in runs:w.writerow({k:r[k] for k in w.fieldnames})
    print(json.dumps(dict(policies=policies,selected=len(runs),compiled_variants=plan['compiled_variants']),indent=2))


if __name__=='__main__':
    main()
