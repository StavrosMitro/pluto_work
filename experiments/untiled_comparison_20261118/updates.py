"""FC1 update and dWeights+update pairs, preserving measured dW blocking."""
from pathlib import Path
import json,re,copy,sys
import dense
ROOT=dense.ROOT;HERE=dense.HERE;gen=dense.fcgen

def fused_code(x,tiled):
 row=x['row'];scalar=next((ROOT/'fc/tilemind_flow/minivggnet/history/fc1/dweights/flow/scalar').glob('tiles_*/out.c'));tree,decl,init,arrays=gen.read_tiled(scalar)
 probe=gen.FlowGen(tree,init,row['lmul'],1,1,row['vlen']);chain,vec=gen.chain_of(tree);P,L=probe.P[1],probe.L[1];v=chain[-1][4][0]
 point=('for',P,'256*t1' if tiled else '0','256*t1+255' if tiled else '4095',[('for',L,'0','31',[('vec',v[1],'0','511',v[4])])])
 tree=[('for','t1','0','15',[point])] if tiled else [point]
 R=row['factors']['k'];Q=row['factors']['vector_strips'];m=row['lmul']
 code=gen.FlowGen(tree,init,m,R,Q,row['vlen']).source('fc1_fused_operation',decl).replace('#include "../arrays.h"','#include "arrays.h"')
 pattern=re.compile(r'asm volatile\("vse32.v v(\d+), \(%0\)" :: "r"\(&(d_weights[^\n]+?)\) : "memory"\);')
 def inject(match):
  acc=int(match[1]);vreg=32-2*m;wreg=32-m;idx=match[2][len('d_weights'):]
  ins=[f'vle32.v v{vreg}, (%[v])',f'vle32.v v{wreg}, (%[w])',f'vfmacc.vf v{acc}, %[wd], v{wreg}',f'vfmul.vf v{vreg}, v{vreg}, %[mom]',f'vfnmsac.vf v{vreg}, %[lr], v{acc}',f'vfmax.vf v{vreg}, v{vreg}, %[lo]',f'vfmin.vf v{vreg}, v{vreg}, %[hi]',f'vfadd.vv v{wreg}, v{wreg}, v{vreg}',f'vse32.v v{vreg}, (%[v])',f'vse32.v v{wreg}, (%[w])']
  clob=','.join('"v'+str(k)+'"' for k in sorted(set(range(acc,acc+m))|set(range(vreg,32))))
  asm='asm volatile('+''.join(json.dumps(i+'\n\t') for i in ins)+': : [w] "r"(&weights'+idx+'), [v] "r"(&velocity'+idx+'), [wd] "f"(0.0005f), [mom] "f"(0.9f), [lr] "f"(learning_rate), [lo] "f"(-1.0f), [hi] "f"(1.0f) : '+clob+',"memory");'
  return match[0]+'\n'+asm
 code,n=pattern.subn(inject,code);assert n>0
 return code,arrays

def main():
 selected=json.loads((HERE/'SELECTION.json').read_text());plans=[];nextid=1000
 # Forward old update profiles have no register-unroll; use best useful measured LMUL.
 results=json.loads((ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/board_runs/RESULTS.json').read_text());best={}
 for r in results:
  row=r['row'];tag=row['bitstream']
  if row['operation']!='update' or r['result'] not in ('PASS','NUMERICAL_FAIL') or tag=='L4_V512':continue
  cycles=int(r['attempts'][-1]['records'][0][2])
  if tag not in best or cycles<best[tag][0]:best[tag]=(cycles,row)
 common=(ROOT/'fc/tilemind_flow/minivggnet/history/fc1/update/rvv/common.h').read_text()
 for tag,(cycles,row) in list(best.items()):
  m=row['lmul']
  for tiled in (True,False):
   label='fc1_update_'+('tiled' if tiled else 'untiled');d=HERE/'dense_sources'/str(nextid);d.mkdir(parents=True,exist_ok=True)
   old=ROOT/'fc/tilemind_flow/minivggnet/history/fc1/update/rvv'/row['source'];original=old.read_text()
   if tiled:kernel=original.replace('#include "../common.h"','#include "common.h"')
   else:kernel='''#include "common.h"
void fc1_update_kernel(void){size_t vl;for(size_t q=0;q<4096UL*512;q+=vl){asm volatile("vsetvli %0,%1," FC_UPDATE_VTYPE : "=r"(vl):"r"(4096UL*512-q));update_strip(&weights[q/512][q%512],&velocity[q/512][q%512],&d_weights[q/512][q%512],learning_rate);}}
'''
   dense.put(d,'common.h',common);dense.put(d,'kernel.c',kernel)
   fixture='for(int k=0;k<4096;k++)for(int i=0;i<512;i++){weights[k][i]=(float)((k*3+i*7+data)%41-20)*.125f;velocity[k][i]=(float)((k*11+i*5+data*13)%49-24)*.125f;d_weights[k][i]=(float)((k*17+i*3+data*5)%61-30)*.5f;}learning_rate=data==1?.25f:data==2?0.0f:.01f;'
   source='#include <stddef.h>\n#include <math.h>\n#define FC_UPDATE_LMUL '+str(m)+'\n#ifdef NATIVE_REFERENCE\nfloat weights[4096][512],velocity[4096][512],d_weights[4096][512],learning_rate;\n#else\n#include "kernel.c"\n#endif\nvoid initialize_data(int data){'+fixture+'}\nvoid kernel(void){\n#ifdef NATIVE_REFERENCE\nfor(int k=0;k<4096;k++)for(int i=0;i<512;i++){float g=fmaf(.0005f,weights[k][i],d_weights[k][i]);float v=fmaf(-learning_rate,g,.9f*velocity[k][i]);v=v>1?1:v< -1?-1:v;velocity[k][i]=v;weights[k][i]+=v;}\n#else\nfc1_update_kernel();\n#endif\n}\nfloat observe(size_t i){const size_t M=4096UL*512;return i<M?((float*)weights)[i]:i<2*M?((float*)velocity)[i-M]:((float*)d_weights)[i-2*M];}\n'
   dense.pack(d,source,3*4096*512)
   plans.append(dict(comparison_id=nextid,family='update',case=label,architecture=tag,directory=str(d.relative_to(ROOT)),outputs=3*4096*512,untiled_source=str((d/'kernel.c').relative_to(ROOT)),untiled_sha256=dense.sha(d/'kernel.c'),row=dict(row,lmul=m),cycles=cycles if tiled else None,timing='single update, outputs weights/velocity/unchanged gradients',cache_tiling=tiled));nextid+=1
 # New fused pair uses the dW winner's LMUL/R/Q; no claim of an earlier fused winner.
 for x in selected:
  if x['family']!='fc' or x['case']!='fc1_dweights':continue
  for tiled in (True,False):
   label='fc1_dweights_update_'+('tiled' if tiled else 'untiled');d=HERE/'dense_sources'/str(nextid);d.mkdir(parents=True,exist_ok=True);code,arrays=fused_code(x,tiled)
   dense.put(d,'kernel.c',code);dense.put(d,'arrays.h','#pragma once\n'+'\n'.join('extern '+a for a in arrays)+'\nextern float weights[4096][512],velocity[4096][512],learning_rate;\n')
   defs='\n'.join(arrays)+'\nfloat weights[4096][512],velocity[4096][512],learning_rate;\n'
   fixture='for(int n=0;n<32;n++){for(int k=0;k<4096;k++)input[n][k]=(float)((n*7+k*3+data*5)%11-5);for(int i=0;i<512;i++)d_output[n][i]=(float)((n*5+i*3+data*7)%13-6);}for(int k=0;k<4096;k++)for(int i=0;i<512;i++){weights[k][i]=(float)((k*3+i*7+data)%41-20)*.125f;velocity[k][i]=(float)((k*11+i*5+data*13)%49-24)*.125f;d_weights[k][i]=12345;}learning_rate=data==1?.25f:data==2?0.0f:.01f;'
   scalar='for(int k=0;k<4096;k++)for(int i=0;i<512;i++){float sum=0;for(int n=0;n<32;n++)sum=fmaf(input[n][k],d_output[n][i],sum);d_weights[k][i]=sum;float g=fmaf(.0005f,weights[k][i],sum);float v=fmaf(-learning_rate,g,.9f*velocity[k][i]);v=v>1?1:v< -1?-1:v;velocity[k][i]=v;weights[k][i]+=v;}'
   source='#include <stddef.h>\n#include <math.h>\n'+defs+'void initialize_data(int data){'+fixture+'}\n#ifndef NATIVE_REFERENCE\n#include "kernel.c"\n#endif\nvoid kernel(void){\n#ifdef NATIVE_REFERENCE\n'+scalar+'\n#else\nfc1_fused_operation();\n#endif\n}\nfloat observe(size_t i){const size_t M=4096UL*512;return i<M?((float*)weights)[i]:i<2*M?((float*)velocity)[i-M]:((float*)d_weights)[i-2*M];}\n'
   dense.pack(d,source,3*4096*512)
   plans.append(dict(x,comparison_id=nextid,family='dweights_update',case=label,directory=str(d.relative_to(ROOT)),outputs=3*4096*512,untiled_source=str((d/'kernel.c').relative_to(ROOT)),untiled_sha256=dense.sha(d/'kernel.c'),cache_tiling=tiled,fused_policy='Existing explicit FMA update contract; gradients stored before epilogue; same selected dW R/Q/LMUL; new fused pair, not previously measured winner'));nextid+=1
 (HERE/'UPDATE_PLAN.json').write_text(json.dumps(plans,indent=2)+'\n');print('UPDATE/FUSED',len(plans))
if __name__=='__main__':main()
