#!/usr/bin/env python3
"""Prepare old measured winners for a fresh common N32 total-layer comparison.

Original files are retained unchanged. Copies change includes and storage
definitions only; function/global symbol renaming is a compilation option.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'.workspace-root').exists())
sys.path[:0]=[str(ROOT/'lib'),str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite')]
import workspace_paths as ws
import kernels
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096']
LAYOUTS=['flat','nchw','nhwc']


def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(path,value):path.write_text(json.dumps(value,indent=2,ensure_ascii=False)+'\n')
def readcsv(path):return list(csv.DictReader(path.open()))


def legacy_header(case):
    c,k,h=(case['shape'][a] for a in ('C','K','H'));layout=case['layout']
    lines=['#include <stddef.h>','typedef float elem_t;','#define SEWS "32"']
    values=dict(C=c,K=k,P=h,Q=h,WP=h+2,S=h*(h+2))
    if layout=='nhwc':values.update(B=c,CB=1,KB=1)
    for name,value in values.items():lines.append('#define %s %d'%(name,value))
    if layout=='flat':
        lines+=['extern float I[1][C][(P+2)*WP+2];','extern float W[K][C][3][3];','extern float bias[K];',
                'extern float F[1][K][S];','extern float O[1][K][P][Q];']
    elif layout=='nchw':
        lines+=['extern float I[1][C][P+2][Q+2];','extern float W[K][C][3][3];','extern float bias[K];','extern float O[1][K][P][Q];']
    else:
        lines+=['extern float I[1][1][P+2][Q+2][C];','extern float W[1][1][3][3][C][K];','extern float bias[1][K];','extern float O[1][1][P][Q][K];']
    return '\n'.join(lines)+'\n'


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out-dir',type=Path,required=True);args=ap.parse_args()
    out=args.out_dir.resolve();out.mkdir(parents=True,exist_ok=False)
    kernels.LAYERS.update(conv1_2=dict(N=32,C=32,K=32,H=32),conv2_2=dict(N=32,C=64,K=64,H=16))
    selections={}
    for suite in ['dinput_n32_exhaustive','dinput_n32_single','dweights_n32_exhaustive']:
        selections[suite]=json.loads((ROOT/'experiments/fpga'/suite/'selection.json').read_text())['rows']
    chosen=[]
    # Forward historical winners have N=1. Full channel blocks are byte-layout
    # equivalent to NHWC for these C=K layers.
    fwd=readcsv(ROOT/'results/pluto_unroll_flow/conv/fpga/results/plots/best_kernel_by_architecture.csv')
    for r in fwd:
        if r['bitstream'] not in TAGS:continue
        layout={'Flat':'flat','NCHW':'nchw','NCHWc':'nhwc'}[r['layout']]
        if layout=='nhwc':assert int(r['block'])==kernels.LAYERS[r['layer']]['C']==kernels.LAYERS[r['layer']]['K']
        parent=ROOT/'conv'/('tilemind_flow' if r['layer'] in ('conv1_1','conv2_1') else 'pluto_unroll_flow')/'minivggnet'/r['layer']/'fwd'/('NCHWc' if layout=='nhwc' else layout.upper())
        paths=list(parent.rglob(r['kernel']+'.c'))
        if not paths and r['layer']=='conv2_2' and layout!='nhwc':
            paths=list((ROOT/'experiments/pluto_unroll_flow/fpga/layers/conv2_2'/layout).rglob(r['kernel']+'.c'))
        if not paths:paths=list((ROOT/'conv/pluto_unroll_flow/minivggnet/_shared/fwd'/layout.upper()).rglob(r['kernel']+'.c'))
        assert len(paths)==1,(r['layer'],r['kernel'],paths)
        source=paths[0];match=re.search(r'void\s+(\w+)\s*\(void\)',source.read_text());assert match
        chosen.append(dict(layer=r['layer'],layout=layout,operation='fwd',tag=r['bitstream'],name=r['kernel'],
                           lmul=int(r['lmul']),source=source,entry=match[1],kernel_batch=1,
                           measured_cycles=int(r['cycles_data0']),measurement=str(ROOT/'results/pluto_unroll_flow/conv/fpga/results/plots/best_kernel_by_architecture.csv')))
    for op in ['dinput','dweights']:
        primary=readcsv(ROOT/('results/conv/fpga/'+op+'_n32_exhaustive/measurements_total.csv'))
        fallback=readcsv(ROOT/'results/patched_pluto_flow/conv/fpga/dinput_n32_single/measurements.csv') if op=='dinput' else []
        for layer in ['conv1_2','conv2_2']:
            for layout in LAYOUTS:
                for tag in TAGS:
                    candidates=[r for r in primary if r['layer']==layer and r['layout']==layout and r['tag']==tag and r['status']=='PASS' and r.get('implementation','direct')=='direct']
                    suite=op+'_n32_exhaustive'
                    if not candidates and op=='dweights':
                        candidates=[r for r in primary if r['layer']==layer and r['layout']==layout and r['tag']==tag and r['status']=='PASS' and r['name']=='im2col_gemm_e32']
                    if not candidates:
                        candidates=[r for r in fallback if r['layer']==layer and r['layout']==layout and r['tag']==tag and r['status']=='PASS'];suite='dinput_n32_single'
                    assert candidates,(op,layer,layout,tag)
                    best=min(candidates,key=lambda r:int(r['cycles']))
                    row=next(r for r in selections[suite] if r['name']==best['name'] and r['layer']==layer and r['layout']==layout)
                    source=ws.resource(ROOT/'conv/minivggnet/_shared'/row['production_source']);assert source.exists(),source
                    chosen.append(dict(layer=layer,layout=layout,operation=op,tag=tag,name=best['name'],lmul=int(best['lmul']),
                                       source=source,entry=row['function'],kernel_batch=32,measured_cycles=int(best['cycles']),
                                       measurement=best['metadata'],historical_protocol=suite,
                                       implementation=row.get('implementation','direct'),
                                       extra_sources=row.get('extra_sources',[])))
    assert len(chosen)==72
    rows=[];cases={}
    for item in chosen:
        case=kernels.spec(item['layer'],item['layout'],item['operation']);case.update(baseline=True,kernel_batch=item['kernel_batch'])
        directory=out/case['name'];directory.mkdir(exist_ok=True)
        if case['name'] not in cases:
            save(directory/'case.json',case);(directory/'input.c').write_text(kernels.source(case));cases[case['name']]=case
        folder=directory/'legacy'/item['name'];folder.mkdir(parents=True,exist_ok=True)
        source=item['source'];original=source.read_text();(folder/'original.c').write_text(original)
        adapted=re.sub(r'#include\s+"[^"\n]*dse\.h"','#include "legacy.h"',original)
        adapted=re.sub(r'^float\s+((?:I|G|O)\[)',r'extern float \1',adapted,flags=re.M)
        extra_sources=[]
        if item.get('implementation')=='im2col_gemm':
            # Keep packing/GEMM/combine in the outer interval, remove the old
            # component cycle reads/fences from this comparison copy only.
            start=adapted.index('static inline unsigned long dw_clock(void) {')
            stop=adapted.index('typedef struct',start)
            adapted=adapted[:start]+'static inline unsigned long dw_clock(void){return 0;}\n'+adapted[stop:]
            shutil_header=ws.resource(ROOT/'conv/minivggnet/_shared/dweights/dweights.h')
            (folder/'dweights.h').write_text(shutil_header.read_text())
            for old in item['extra_sources']:
                path=ws.resource(ROOT/'conv/minivggnet/_shared'/old)
                dest=folder/path.name;dest.write_text(path.read_text());extra_sources.append(str(dest.relative_to(out)))
        (folder/'rvv.c').write_text(adapted)
        if item['operation']=='fwd':(folder/'legacy.h').write_text(legacy_header(case))
        tag=item['tag'];vlen=int(tag.split('_V')[1]);lanes=int(tag[1:tag.index('_')])
        provenance=dict(item);provenance['source']=str(source);provenance.update(original_sha256=sha(folder/'original.c'),
                  adapted_sha256=sha(folder/'rvv.c'),adaptation='dse header include and global definitions to extern only; symbol aliases at compile time')
        if extra_sources:provenance['adaptation']+='; remove internal GEMM component clocks (packing and arithmetic unchanged)'
        save(folder/'provenance.json',provenance)
        rows.append(dict(case=case['name'],variant=item['name'],source=str((folder/'rvv.c').relative_to(out)),
                         rvv_sha256=sha(folder/'rvv.c'),entry=item['entry'],output_symbol='F' if item['operation']=='fwd' and item['layout']=='flat' else 'O',
                         extra_defines=['-DG=W'] if item['operation']=='dweights' else [],
                         extra_sources=extra_sources,implementation=item.get('implementation','direct'),
                         lmul=item['lmul'],vlen=vlen,lanes=lanes,bitstream=tag,factors={},tiles=[],baseline=True,
                         registers_reserved=None,origin='previous_measured_winner',original_sha256=sha(folder/'original.c'),
                         kernel_batch=item['kernel_batch'],logical_batch=32,historical_cycles=item['measured_cycles']))
    rows.sort(key=lambda r:(TAGS.index(r['bitstream']),r['case']))
    save(out/'run_plan.json',dict(runs=rows,logical_batch=32,historical_times_are_not_reused=True))
    save(out/'BASELINES.json',dict(cases=18,runs=len(rows),source_changes='Includes/storage ownership and removal of internal GEMM component clocks; no arithmetic/unroll changes',
                                 forward_adapter='32 actual N1 invocations with per-sample padding/output staging inside timing',fpga_executed=False))
    print('Prepared72 old-winner comparisons in18 cases',flush=True)


if __name__=='__main__':main()
