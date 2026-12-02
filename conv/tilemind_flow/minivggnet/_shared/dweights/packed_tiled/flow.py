#!/usr/bin/env python3
"""Pluto/unchanged TileMind/Pluto for packed-panel dWeights GEMM.
Conservative capacity includes source slabs, both materialized panels,
padded 16-row microkernel scratch and partial/final output.
"""
import argparse,json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[6]
sys.path.insert(0,str(ROOT/'tools/tilemind'))
import sympy as sp
from probe import probe
from frontend import prepare_probe,parameters,reference_optimum,write_run,sha
from solve import solve
from flow import tile
SHAPES={'conv1_1':(3,32,32),'conv1_2':(32,32,32),'conv2_1':(32,64,16),'conv2_2':(64,64,16)}
def main():
 p=argparse.ArgumentParser();p.add_argument('--layer',choices=SHAPES,required=True);p.add_argument('--out-dir',type=Path,required=True);a=p.parse_args()
 c,k,h=SHAPES[a.layer];q=h*h;d=c*9;out=a.out_dir.resolve();out.mkdir(parents=True,exist_ok=False)
 ref=out/'reference';ref.mkdir()
 src=ref/'input.c';src.write_text(f'''/* Logical GEMM; only cache-sized panels are materialized at runtime. */
float A[{k}][{32*q}];
float B[{32*q}][{d}];
float O[{k}][{d}];
void dw_packed_gemm(void) {{
 int k,l,d;
#pragma scop
 for(k=0;k<{k};k++)
  for(l=0;l<{32*q};l++)
   for(d=0;d<{d};d++)
    O[k][d] += A[k][l] * B[l][d];
#pragma endscop
}}
int printf(const char *, ...);
''')
 pluto=Path.home()/'pluto/polycc'
 probe(src,out/'probe',pluto=pluto,vector_axis='d')
 model,_,artifacts=prepare_probe(out/'probe',cache_bytes=2097152,reserve_fraction=0,vector_policy='none',max_combinations=1000000)
 mapping=model['generated_to_original'];original={v:g for g,v in mapping.items()}
 def width(axis):
  g=original[axis]
  return f'd{model["band"].index(g)}_b0_tile' if g in model['band'] else str(model['extents'][g])
 tk,tl,td=[width(x) for x in ['k','l','d']]
 mp=f'(16*(({tk}+15)//16))';lp=f'(2*(({tl}+1)//2))'
 slabs=f'(({tl}+{q-1})//{q})'
 parts={'packed_A':f'4*{mp}*{lp}','packed_B_and_guard':f'4*({lp}+1)*{td}',
        'partial_output':f'4*{mp}*{td}','final_output':f'4*{tk}*{td}',
        'source_X_slab':f'4*{slabs}*{c}*{h+2}*{h+2}','source_dY':f'4*{tk}*{tl}'}
 model['logical_gemm_footprints']=model['footprints'];model['footprints']=parts
 model['footprint_expression']=' + '.join('('+v+')' for v in parts.values())
 model['packed_capacity_note']='Aligned L tile divisor of N*Q. Exact 16-row/even-L scratch padding and B guard; conservatively full padded-X images touched by each reduction panel. Source dY counts referenced elements.'
 model['reference']=reference_optimum(model,1000000)
 write_run(out/'tilemind',model,parameters(model),artifacts)
 chosen=solve(out/'tilemind',export_candidates=True)
 report=tile(out/'pluto',model,chosen,pluto,90)
 values={sp.Symbol(f'd{i}_b0_tile'):t for i,t in enumerate(chosen['tiles'])}
 widths={axis:int(sp.sympify(width(axis)).subs(values)) for axis in ['k','l','d']}
 report.update(layer=a.layer,N=32,C=c,K=k,H=h,W=h,tiles_original=widths,TN=(widths['l']//q if widths['l']%q==0 else None),footprint_bytes=chosen['footprint_bytes'],budget_bytes=model['budget_bytes'],
  footprint_by_array={key:int(sp.sympify(v).subs(values)) for key,v in parts.items()},source_sha256=sha(src),flow_sha256=sha(Path(__file__)),packing_inside_timed_call=True)
 (out/'result.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report))
if __name__=='__main__':main()
