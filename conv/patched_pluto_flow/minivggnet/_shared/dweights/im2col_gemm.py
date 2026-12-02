#!/usr/bin/env python3
"""dW = pack(dY)[K,L] * im2col(X)[L,C*9], L=TN*P*Q.

Extracts the user's existing fc_layer32/fc_layer16only 16-row microkernels.
They are copied with provenance, not reimplemented as a different GEMM.
Source workspaces remain within this repository; ~/ara is read-only.
"""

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

import hashlib
import json
from pathlib import Path
import re
import sys
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(ROOT));import batch_tiling as batch
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/im2col_gemm')

def extract(text,name):
    match=re.search(r'\bvoid\s+'+re.escape(name)+r'\s*\([^;]*?\)\s*\{',text,re.S)
    assert match,name
    depth=1;end=match.end()
    while depth:
        if text[end]=='{':depth+=1
        elif text[end]=='}':depth-=1
        end+=1
    return text[match.start():end]

def copy_gemm(bits):
    folder='fc_layer32' if bits==32 else 'fc_layer16only'
    source=_ws.resource(Path.home()/f'ara/apps/{folder}/kernel/fmatmul.c')
    text=source.read_text();suffix=str(bits)
    names=[f'fmatmul_16x16_{suffix}',f'fmatmul_vec_16x16_slice_init_{suffix}',f'fmatmul_vec_16x16_{suffix}']
    rename=dict(zip(names,[f'dw_gemm_{bits}',f'dw_gemm_init_{bits}',f'dw_gemm_micro_{bits}']))
    pieces=[extract(text,name) for name in names]
    copyright=text[:text.index('#include')]
    prototypes='\n'.join(p[:p.index('{')].strip()+';' for p in pieces)
    copied=copyright+'\n#include <stddef.h>\n#include <stdint.h>\n#define MIN(a,b) ((a)<(b)?(a):(b))\n'+prototypes+'\n\n'+'\n\n'.join(pieces)+'\n'
    for old,new in rename.items():copied=re.sub(r'\b'+old+r'\b',new,copied)
    # Explicit compiler memory effects for vector loads/stores in the local copy.
    # Arithmetic, buffering, LMUL, row blocking and loop ordering are unchanged.
    copied,count=re.subn(r'(asm volatile\("v(?:le|se)(?:16|32)\.v[^\"]*"\s*::\s*"r"\([^)]*\))\s*\);',r'\1 : "memory");',copied)
    assert count>=18,(bits,count)
    destination=_ws.resource(OUT/'kernel');destination.mkdir(parents=True,exist_ok=True)
    (_ws.resource(destination/f'gemm{bits}.c')).write_text(copied)
    batch.save(_ws.resource(destination/f'gemm{bits}.json'),dict(source=str(source),source_sha256=batch.sha(source),
        functions=names,renamed=rename,local_sha256=batch.sha(_ws.resource(destination/f'gemm{bits}.c')),
        adaptations=['Function renaming','Explicit compiler memory clobbers on vector loads/stores'],
        added_memory_clobbers=count,preconditions='M multiple of16; reduction length positive and even; all accesses in bounds',
        arithmetic='FP32 accumulation' if bits==32 else 'Pure FP16 accumulation; not widening'))

def workspace(shape,layout,tn,bits):
    c,k,p,q=(shape[x] for x in ('C','K','P','Q'));e=bits//8;d=c*9;l=tn*p*q
    spatial=p*(q+2)+2*(q+2)+2 if layout=='flat' else (p+2)*(q+2)
    # Source tensors are FP32 for a common direct/GEMM input interface. Half
    # conversion occurs during packing and is included in that phase's cost.
    source=tn*(c*spatial+k*(p*(q+2) if layout=='flat' else p*q))*4
    parts=dict(source_slab=source,packed_gradient=k*l*e,im2col=(l+1)*d*e,
               partial_output=k*d*e,final_output=k*d*4)
    return dict(**parts,total=sum(parts.values()))

PACK=r'''
static inline unsigned long dw_clock(void) {
#ifdef DW_HOST
  return 0;
#else
  unsigned long x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x;
#endif
}
typedef struct { unsigned long pack, gemm, combine, tiles; } dw_gemm_counters;
dw_gemm_counters dw_gemm_profile;
/* Copy FP32 source values to contiguous or strided packed elements. No gather
 * index buffer and no 16-bit byte-offset limit. Conversion is part of packing. */
static void dw_copy(elt_t *dst, long ds, const float *src, long ss, size_t count) {
  while(count) {
    size_t vl;
#ifdef DW_HOST
    vl=count<7?count:7;
    for(size_t j=0;j<vl;j++) dst[j*ds]=(elt_t)src[j*ss];
#else
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(count));
    if(ss==1) asm volatile("vle32.v v16, (%0)" :: "r"(src) : "v16","memory");
    else asm volatile("vlse32.v v16, (%0), %1" :: "r"(src),"r"(ss*4) : "v16","memory");
#if GEMM_BITS == 16
    asm volatile("vsetvli zero, %0, e16, mf2, ta, ma\n\tvfncvt.f.f.w v8, v16" :: "r"(vl) : "v8","memory");
    if(ds==1) asm volatile("vse16.v v8, (%0)" :: "r"(dst) : "memory");
    else asm volatile("vsse16.v v8, (%0), %1" :: "r"(dst),"r"(ds*2) : "memory");
#else
    if(ds==1) asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
    else asm volatile("vsse32.v v16, (%0), %1" :: "r"(dst),"r"(ds*4) : "memory");
#endif
#endif
    count-=vl;
    if(count) {src+=vl*ss;dst+=vl*ds;}
  }
}
static void dw_pack(int nb,int nt) {
  const size_t L=(size_t)nt*P*Q;
  for(int n=0;n<nt;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++) {
    size_t ell=((size_t)n*P+h)*Q;
    dw_copy(dw_a+(size_t)k*L+ell,1,&UPSTREAM(nb+n,k,h,0),LAYOUT==1?K:1,Q);
  }
#if LAYOUT == 1
  for(int n=0;n<nt;n++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)
    for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
      size_t ell=((size_t)n*P+h)*Q+w;
      size_t feature=(r*3+s)*C;
      dw_copy(dw_b+ell*DW_D+feature,1,&INPUT(nb+n,0,h+r,w+s),1,C);
    }
#else
  for(int n=0;n<nt;n++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int h=0;h<P;h++) {
    size_t ell=((size_t)n*P+h)*Q;
    size_t feature=(c*3+r)*3+s;
    dw_copy(dw_b+ell*DW_D+feature,DW_D,&INPUT(nb+n,c,h+r,s),1,Q);
  }
#endif
}
static void dw_combine(void) {
  float *out=(float*)O;size_t count=(size_t)K*DW_D;
  const elt_t *partial=dw_partial;
  while(count) {
    size_t vl;
#ifdef DW_HOST
    vl=count<7?count:7;
    for(size_t j=0;j<vl;j++) out[j]+=(float)partial[j];
#else
#if GEMM_BITS == 16
    asm volatile("vsetvli %0, %1, e16, mf2, ta, ma\n\tvle16.v v8, (%2)\n\tvfwcvt.f.f.v v16, v8"
      : "=r"(vl) : "r"(count),"r"(partial) : "v8","v16","memory");
    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
#else
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma\n\tvle32.v v16, (%2)"
      : "=r"(vl) : "r"(count),"r"(partial) : "v16","memory");
#endif
    asm volatile("vle32.v v17, (%0)\n\tvfadd.vv v17, v17, v16\n\tvse32.v v17, (%0)"
      :: "r"(out) : "v17","memory");
#endif
    out+=vl;partial+=vl;count-=vl;
  }
}
void dweight(void) {
  /* Sum gradients, not batch averaging; do not call fc_layer's scaled TN API. */
  float *out=(float*)O;
  for(size_t j=0;j<(size_t)K*DW_D;j++)out[j]=0;
  dw_gemm_profile=(dw_gemm_counters){0};
  for(int nb=0;nb<N;nb+=DW_TN) {
    int nt=N-nb<DW_TN?N-nb:DW_TN;
    unsigned long before=dw_clock();dw_pack(nb,nt);dw_gemm_profile.pack+=dw_clock()-before;
    before=dw_clock();DW_GEMM(dw_partial,dw_a,dw_b,K,(unsigned long)nt*P*Q,DW_D);dw_gemm_profile.gemm+=dw_clock()-before;
    before=dw_clock();dw_combine();dw_gemm_profile.combine+=dw_clock()-before;
    dw_gemm_profile.tiles++;
  }
}
'''

def generate(meta,bits):
    shape=meta['shape'];layout=meta['layout'];n=shape['N']
    tn=max(t for t in range(1,n+1) if workspace(shape,layout,t,bits)['total']<=batch.CACHE)
    directory=_ws.resource(_ws.resource(OUT/f"{layout}_{meta['layer']}_n{n}")/f'e{bits}');directory.mkdir(parents=True,exist_ok=True)
    scalar=_ws.resource(ROOT/meta['output'])
    declarations='\n'.join(re.findall(r'^float [IGO]\[.*;$',scalar.read_text(),re.M));assert len(declarations.splitlines())==3
    defines='\n'.join(f'#ifndef {k}\n#define {k} {v}\n#endif' for k,v in dict(**shape,LAYOUT={'nchw':0,'nhwc':1,'flat':2}[layout]).items())
    dtype='float' if bits==32 else '_Float16'
    prefix=f'''/* dW im2col + copied fc_layer GEMM; source tensors/final dW FP32. */
{defines}
#include <stddef.h>
#include <stdint.h>
#include "dweights.h"
{declarations}
#define GEMM_BITS {bits}
#define DW_TN {tn}
#define DW_D (C*9)
typedef {dtype} elt_t;
static elt_t dw_a[K*DW_TN*P*Q] __attribute__((aligned(64)));
/* One guard row keeps the copied microkernel's final post-load pointer
 * increment inside this allocation even for a nonzero output-column slice.
 * It is included in the workspace bound and is not part of GEMM's L. */
static elt_t dw_b[(DW_TN*P*Q+1)*DW_D] __attribute__((aligned(64)));
static elt_t dw_partial[K*DW_D] __attribute__((aligned(64)));
void dw_gemm_{bits}(elt_t*,const elt_t*,const elt_t*,unsigned long,unsigned long,unsigned long);
#define DW_GEMM dw_gemm_{bits}
'''
    (_ws.resource(directory/'rvv.c')).write_text(prefix+PACK)
    row=dict(layout=layout,layer=meta['layer'],shape=shape,bits=bits,batch_tile=tn,
             workspace=workspace(shape,layout,tn,bits),next_workspace=workspace(shape,layout,tn+1,bits) if tn<n else None,
             directory=str(_ws.relative(directory, ROOT)),source=str(_ws.relative(_ws.resource(directory/'rvv.c'), ROOT)),
             source_sha256=batch.sha(_ws.resource(directory/'rvv.c')),gemm=str(_ws.relative(_ws.resource(_ws.resource(OUT/'kernel')/f'gemm{bits}.c'), ROOT)),
             precision='FP32' if bits==32 else 'FP16 packed operands and accumulation; FP32 cross-tile combine',
             packing='RVV load/store; unit/strided access; no gather-index array; FP16 conversion included',
             dimensions=dict(M=shape['K'],N=tn*shape['P']*shape['Q'],P=shape['C']*9),
             fpga_run=False,numerical_check='not_sampled')
    batch.save(_ws.resource(directory/'metadata.json'),row)
    return row

def main():
    OUT.mkdir(exist_ok=True)
    for bits in (32,16):copy_gemm(bits)
    scalar=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/summary.json')).read_text())
    rows=[generate(meta,bits) for meta in scalar['results'] for bits in (32,16)]
    batch.save(_ws.resource(OUT/'summary.json'),dict(complete=True,sources=len(rows),results=rows,
                                     generator_sha256=batch.sha(__file__),fpga_run=False))
    print('IM2COL GEMM READY',len(rows),flush=True)

if __name__=='__main__':main()
