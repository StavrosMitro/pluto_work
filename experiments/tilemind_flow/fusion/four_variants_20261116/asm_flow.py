#!/usr/bin/env python3
"""Assembly-only RVV and all maximal register blocks on real fusion tiles."""
import argparse
import csv
import copy
import itertools
import json
from pathlib import Path
import re
import sys
import time
from concurrent.futures import ProcessPoolExecutor

import run
import asm_backend as a
from pycparser import c_ast as ca

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(a.SUITE))
import blocking

def catalogue(case,vlen,lmul):
    source=run.ROOT/case['directory']/'tiled.c'
    tree=run.parse(source.read_text());_,dims=a.logical_loops(run.function(tree).body,case['layout'])
    span={'NCHW':16,'FLAT':288,'NHWC':64}[case['layout']]
    if not blocking.useful_lmul(span,vlen,lmul):return []
    # Full and partial strips have separate VL phases. The partial tail does
    # not add a simultaneous accumulator to a group of full strips.
    dims['v']=1 if case['layout']=='NHWC' else max(1,span//(vlen*lmul//32))
    overhead=5 if case['layout']=='NHWC' else 2
    cap=32//lmul-overhead
    feasible=list(blocking.tuples(dims,cap)) if cap>0 else []
    keep=[]
    for f in feasible:
        count=blocking.product(f.values())
        if any(f[x]<dims[x] and count//f[x]*(f[x]+1)<=cap for x in dims):continue
        keep.append(dict(layout=case['layout'],variant=case['variant'],directory=case['directory'],
            vlen=vlen,lmul=lmul,dimensions=dims,factors=f,mode='ordered_db' if case['layout']=='NHWC' else 'sp',
            accumulator_groups=count,operand_groups=overhead-1 if case['layout']=='NHWC' else overhead,product_groups=int(case['layout']=='NHWC'),
            registers=(count+overhead)*lmul,maximal=True,
            passes={x:(dims[x]+u-1)//u for x,u in f.items()},source_sha256=run.sha(source)))
    return keep

def bn_extent(tree):
    result=1
    def visit(n,loops):
        nonlocal result
        if isinstance(n,ca.For):loops=loops+[n]
        if isinstance(n,ca.Assignment) and n.op=='+=' and run.array_name(n.lvalue) in ('bn_sum','bn_sqsum'):
            for loop in loops[:-1]:
                if run.iterator(loop) in run.names(n.lvalue):
                    extent=a.point_extent(loop)
                    if extent:result=max(result,extent)
        for _,child in n.children():visit(child,loops)
    visit(tree,[]);return result

def emit(case,row,simple=False):
    source=run.ROOT/case['directory']/'tiled.c';tree=run.parse(source.read_text())
    assert run.sha(source)==case['tiled_sha256']
    factors=row['factors'];bk=1 if simple else min(29,bn_extent(run.function(tree).body))
    tree=a.remove_separate_relu(tree)
    if simple:notes=[]
    else:tree,notes=a.unroll_outputs(tree,case['layout'],factors,bk)
    folder=source.parent/'rvv_asm'
    name='simple' if simple else 'v'+str(row['vlen'])+'_m'+str(row['lmul'])+'_'+ '_'.join('u'+axis+str(n) for axis,n in factors.items())+('_old_control' if row.get('historical_controls') else '')
    target=folder/(name+'.c');target.parent.mkdir(exist_ok=True)
    g=a.Lower(tree,row['vlen'],row['lmul'],factors['v'],pipeline_c=row.get('pipeline_c',1))
    placement=None
    if simple:
        import simple_placement
        text,placement=simple_placement.generate(source.read_text())
        target.write_text(text);g.regions=placement['regions'];g.packet_peak=placement['auxiliary_packet_peak'];g.rows=placement['packets']
    else:target.write_text(g.generate())
    if not simple:
        assert max(x['peak_registers'] for x in g.regions if x['kind']=='conv')==row['registers'], 'Declared block must really be live in the emitted MAC region'
    fallback=[x for x in g.rows if 'scalar_fallback'in x]
    assert all(x['scalar_fallback']=='Scalar function/finalization' for x in fallback),fallback
    meta=dict(row,source=str(target.relative_to(run.ROOT)),tiled_source=str(source.relative_to(run.ROOT)),
        tiled_sha256=run.sha(source),source_sha256=run.sha(target),assembly_only=True,
        unrolled=not simple,bn_channel_factor=bk,transforms=notes,regions=g.regions,
        auxiliary_packet_peak=g.packet_peak,auxiliary_lmul=1,
        vector_axis='c' if case['layout']=='NHWC' else 't' if case['layout']=='FLAT' else 'w',
        no_reduction_factor_sweep=True,cache_tiles_unchanged=True,
        fp_policy='Conv FMA (planar), separate dot products (NHWC c reduction); ordered BN reductions',
        vector_fma_expected=case['layout']!='NHWC',relu_extra_registers=0,
        numerical_validation='pending',compiled=False,fpga_executed=False,
        backend_sha256=run.sha(Path(a.__file__)),flow_sha256=run.sha(Path(__file__)))
    if placement:meta.update(placement_review=placement,placement_generator_sha256=run.sha(HERE/'simple_placement.py'),configuration_optimizer_sha256=run.sha(HERE/'rvv_code.py'))
    run.write(target.with_suffix('.json'),meta)
    return meta

def host_source(meta):
    if meta.get('placement_review'):
        import simple_placement
        return simple_placement.generate((run.ROOT/meta['tiled_source']).read_text(),host=True)[0]
    tree=run.parse((run.ROOT/meta['tiled_source']).read_text())
    tree=a.remove_separate_relu(tree)
    if meta['unrolled']:tree,_=a.unroll_outputs(tree,meta['layout'],meta['factors'],meta['bn_channel_factor'])
    g=a.Lower(tree,meta['vlen'],meta['lmul'],meta['factors']['v'],True,meta.get('pipeline_c',1))
    return g.generate()

def emit_job(job):return emit(*job)

def reusable(case,row):
    folder=run.ROOT/case['directory']/'rvv_asm'
    name='v'+str(row['vlen'])+'_m'+str(row['lmul'])+'_'+ '_'.join('u'+axis+str(n) for axis,n in row['factors'].items())
    path=folder/(name+'.json')
    if not path.exists():return None
    m=json.loads(path.read_text());source=folder/(name+'.c')
    if (m.get('source_sha256')!=run.sha(source) or m.get('tiled_sha256')!=case['tiled_sha256'] or
        m.get('registers')!=row['registers'] or m.get('factors')!=row['factors'] or
        not all(x.get('relu_in_accumulator') for x in m.get('regions',[]) if x['kind']=='conv')):return None
    assert all(x['peak_registers']<=32 for x in m['regions'])
    m['reused_unchanged_assembly']=True;return m

def controls(cases,vlens):
    path=run.ROOT/'results/pluto_unroll_flow/conv/fpga/results/plots/best_kernel_by_architecture.csv'
    pluto_path=run.ROOT/'results/pluto_unroll_flow/conv/dse/pluto/results.tsv'
    prows=list(csv.DictReader(pluto_path.open(),delimiter='\t'));rows={};historical=[]
    for r in csv.DictReader(path.open()):
        if r['layer']!='conv2_2':continue
        info=dict(r,measurement_csv=str(path.relative_to(run.ROOT)),measurement_sha256=run.sha(path))
        historical.append(info)
        if r['layout']not in ('Flat','NCHW'):
            info['reuse']='NHWC winner has inner k; incompatible with the retained inner c fusion schedule';continue
        layout='FLAT' if r['layout']=='Flat' else 'NCHW';vlen=int(r['vlen_bits']);m=int(r['lmul'])
        if vlen not in vlens:continue
        if r['kernel'].startswith('g_'):
            parsed=dict((k,int(n)) for k,n in re.findall(r'_([kpc])(\d+)',r['kernel']))
            uk=parsed['k'];h=parsed.get('p',1);pipeline=parsed.get('c',1)
        else:
            oldrow=next(p for p in prows if 'p_'+p['name']+'_m' in r['kernel'])
            uk=int(oldrow['Uk']);h=1;pipeline=int(oldrow['Uc'])
            info['pluto_order_kept']=oldrow['order_kept'];info['pluto_metadata_sha256']=run.sha(pluto_path)
        factors=dict(n=1,k=uk,**({'h':h} if layout=='NCHW' else {}),v=1)
        key=(layout,vlen,m,tuple(factors.items()),pipeline)
        if key not in rows:
            rows[key]=dict(layout=layout,vlen=vlen,lmul=m,factors=factors,pipeline_c=pipeline,
                registers=(a.blocking.product(factors.values())+2)*m if hasattr(a,'blocking') else (blocking.product(factors.values())+2)*m,
                maximal=False,historical_controls=[])
        rows[key]['historical_controls'].append(info)
        info['reuse']='ported output factors and fixed c exposure; new DB schedule; historical cycles are not new fusion timings'
    jobs=[]
    for row in rows.values():
        assert row['registers']<=32
        for c in cases:
            if c['layout']==row['layout'] and c['variant']in ('H2','H3'):
                jobs.append((c,dict(row,variant=c['variant'],directory=c['directory'])))
    run.write(HERE/'ASM_HISTORICAL_CONTROLS.json',dict(records=historical,notes='History retained; no new FPGA performance claimed'))
    return jobs

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('action',choices=['catalogue','simple','all','pilot','controls'])
    p.add_argument('--vlens',nargs='+',type=int,default=[256,512,1024,2048,4096,8192])
    p.add_argument('--jobs',type=int,default=8)
    p.add_argument('--resume',action='store_true',help='Reuse hash-matching emitted assembly and its original provenance')
    p.add_argument('--layouts',nargs='+',default=['NCHW','FLAT','NHWC'])
    p.add_argument('--variants',nargs='+',default=['H1','H2','H3','H4'])
    args=p.parse_args();cases=json.loads((HERE/'cases.json').read_text());rows=[];emitted=[];jobs=[]
    if args.action=='controls':
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:emitted=list(pool.map(emit_job,controls(cases,args.vlens)))
        run.write(HERE/'ASM_CONTROLS.json',emitted);print(len(emitted),'historical output-block controls emitted');return
    for c in cases:
        if c['layout']not in args.layouts or c['variant']not in args.variants:continue
        if args.action=='simple':
            source=run.ROOT/c['directory']/'tiled.c';t=run.parse(source.read_text())
            _,dims=a.logical_loops(run.function(t).body,c['layout'])
            emitted.append(emit(c,dict(layout=c['layout'],variant=c['variant'],directory=c['directory'],vlen=512,lmul=1,
                factors=dict({x:1 for x in dims},v=1),maximal=False),True));print(c['layout'],c['variant'],'simple',flush=True);continue
        for vlen in args.vlens:
            for m in [1,2,4,8]:rows.extend(catalogue(c,vlen,m))
        selected=[r for r in rows if r['layout']==c['layout'] and r['variant']==c['variant']]
        print(c['layout'],c['variant'],len(selected),'maximal register blocks',flush=True)
        if args.action in ('all','pilot'):
            if args.action=='pilot':
                chosen=[]
                for key in (lambda r:sum(u>1 for u in r['factors'].values()),
                            lambda r:r['factors']['v'],lambda r:r['lmul'],
                            lambda r:sum(r['dimensions'][x]%u!=0 for x,u in r['factors'].items())):
                    row=max(selected,key=key)
                    if row not in chosen:chosen.append(row)
                selected=chosen
            for row in selected:
                previous=reusable(c,row) if args.resume else None
                if previous:emitted.append(previous)
                else:jobs.append((c,row))
    if jobs:
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:
            for i,meta in enumerate(pool.map(emit_job,jobs),1):
                emitted.append(meta)
                if i%50==0:print('emitted',i,'/',len(jobs),flush=True)
    if args.action!='simple':run.write(HERE/'ASM_CATALOGUE.json',dict(vlens=args.vlens,count=len(rows),candidates=rows,
        policy='all componentwise-maximal feasible point-loop and output-SIMD strip blocks; no pass-count/coverage/register-minimum filter',
        rules_source=str((a.SUITE/'README.md').relative_to(run.ROOT)),rules_sha256=run.sha(a.SUITE/'README.md')))
    if args.action!='catalogue':run.write(HERE/('ASM_SIMPLE.json' if args.action=='simple' else 'ASM_PILOT.json' if args.action=='pilot' else 'ASM_ALL.json'),emitted)
    print('catalogued',len(rows),'emitted',len(emitted),flush=True)

if __name__=='__main__':main()
