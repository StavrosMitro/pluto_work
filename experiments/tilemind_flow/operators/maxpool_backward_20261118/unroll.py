#!/usr/bin/env python3
"""Backward register packets: all maximal useful-LMUL blocks, scalar C only."""
import hashlib
import importlib.util
import itertools
import json
import math
from pathlib import Path

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
spec=importlib.util.spec_from_file_location('forward_point_loops',HERE.parent/'maxpool_forward_20261117/unroll.py')
forward=importlib.util.module_from_spec(spec);spec.loader.exec_module(forward)
VLENS=(1024,2048,4096)

class Emitter(forward.Emitter):
    def config(self,depth,avl):
        self.line(depth,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma"')
        self.line(depth+1,': "=r"(vl) : "r"((size_t)('+avl+')));')

    def block(self,depth,coords,active,vu):
        q=math.prod(active.values())*vu;assert (4*q+3)*self.m<=32
        C,H,O=self.C,self.H,self.O;n=f'(tile_n * {self.tile} + {coords["n"]})'
        if self.row['layout']=='NCHW':
            c,y,x=coords['c'],coords['out_y'],'out_x'
            src=f'{n}*{C*O*O}+{c}*{O*O}+{y}*{O}+{x}'
            dst=f'{n}*{C*H*H}+{c}*{H*H}+{y}*{2*H}+2*{x}'
            si=dict(n=C*O*O,c=O*O,out_y=O);di=dict(n=C*H*H,c=H*H,out_y=2*H)
            step=2;pixels=(0,1,H,H+1);stride=8
        else:
            c,y,x='c',coords['out_y'],coords['out_x']
            src=f'{n}*{C*O*O}+{y}*{O*C}+{x}*{C}+{c}'
            si=dict(n=C*O*O,out_y=O*C,out_x=C)
            if self.row['layout']=='NHWC':
                dst=f'{n}*{C*H*H}+{y}*{2*H*C}+{x}*{2*C}+{c}'
                di=dict(n=C*H*H,out_y=2*H*C,out_x=2*C);step=1;pixels=(0,C,H*C,H*C+C);stride=None
            else:
                dst=f'{n}*{C*H*H}+{c}*{H*H}+{y}*{2*H}+2*{x}'
                di=dict(n=C*H*H,out_y=2*H,out_x=2);step=H*H;pixels=(0,1,H,H+1);stride=4*H*H
        self.line(depth,'const float *grad_base = d_output + '+src+';')
        self.line(depth,'const int *index_base = indices + '+src+';')
        self.line(depth,'float *dst_base = d_input + '+dst+';')
        points=[]
        for point in itertools.product(*(range(active[a]) for a in self.axes),range(vu)):
            pos=dict(zip(self.axes,point[:-1]));slot=point[-1]
            points.append((sum(pos[a]*si[a] for a in self.axes),sum(pos[a]*di[a] for a in self.axes),slot))
        def members(base):return ['v'+str(i) for i in range(base,base+self.m)]
        def asm(instructions,operands,registers):
            self.line(depth,'asm volatile(')
            for line in instructions:self.line(depth+1,json.dumps(line+'\n\t'))
            self.line(depth+1,': : '+operands)
            self.line(depth+1,': '+', '.join(json.dumps(s) for s in [*registers,'memory'])+');')
        for j,(i,o,slot) in enumerate(points):
            self.line(depth,f'const float *grad_{j} = grad_base + {i}'+(f' + {slot} * vl' if slot else '')+';')
            self.line(depth,f'const int *index_{j} = index_base + {i}'+(f' + {slot} * vl' if slot else '')+';')
            asm([f'vle32.v v{self.m}, (%[grad])',f'vle32.v v{2*self.m}, (%[idx])'],
                f'[grad] "r"(grad_{j}), [idx] "r"(index_{j})',members(self.m)+members(2*self.m))
            for k in range(4):
                reg=(3+4*j+k)*self.m
                asm([f'vmseq.vi v0, v{2*self.m}, {k}',f'vmv.v.i v{reg}, 0',
                     f'vmerge.vvm v{reg}, v{reg}, v{self.m}, v0'],
                    '',['v0',*members(reg)])
        # Keep all four output vectors per window until packet-end stores.
        for j,(i,o,slot) in enumerate(points):
            for k,pixel in enumerate(pixels):
                reg=(3+4*j+k)*self.m
                self.line(depth,f'float *dst_{j}_{k} = dst_base + {o+pixel}'+(f' + {slot} * vl * {step}' if slot else '')+';')
                op=f'vse32.v v{reg}, (%[dst])' if stride is None else f'vsse32.v v{reg}, (%[dst]), %[stride]'
                asm([op],f'[dst] "r"(dst_{j}_{k})'+(f', [stride] "r"((ptrdiff_t){stride})' if stride else ''),[])

    def emit(self):
        self.lines=['#include <stddef.h>','/* Maximal backward packet; scalar C addresses, RVV-only asm. */']
        self.line(0,f'void {self.row["function"]}(const float d_output[restrict {self.row["input_elements"]}],')
        self.line(1,f'const int indices[restrict {self.row["input_elements"]}], float d_input[restrict {self.row["output_elements"]}]) {{')
        length=self.O if self.row['layout']=='NCHW' else self.C
        self.line(1,'size_t vl;');self.config(1,str(length if self.f['v']==1 else self.vlen*self.m//32))
        self.line(1,f'for (int tile_n=0;tile_n<{32//self.tile};tile_n++) {{')
        self.nest(2,0,{},{});self.line(1,'}');self.line(0,'}')
        return '\n'.join(self.lines)+'\n'

def main():
    rows=json.loads((HERE/'CASES.json').read_text());catalogue=[]
    for row in rows:
        cell=(ROOT/row['source']).parent.parent;folder=cell/'generated';simple=folder/'simple.c'
        if not simple.exists():simple=cell/'rvv'/'simple.c'
        variants={('simple',):dict(kind='simple',source=str(simple.relative_to(ROOT)),source_sha256=forward.sha(simple),lmul=1,vlens=list(VLENS),factors={},peak_registers=4)}
        axes=('n','c','out_y') if row['layout']=='NCHW' else ('n','out_y','out_x')
        limits=[8 if row['layer']=='pool1' else 16,row['channels'] if row['layout']=='NCHW' else row['height']//2,row['height']//2]
        span=row['height']//2 if row['layout']=='NCHW' else row['channels']
        for vlen,m in itertools.product(VLENS,(1,2,4,8)):
            if not forward.blocking.useful_lmul(span,vlen,m):continue
            cap=(32//m-3)//4
            if cap<1:continue
            extents=dict(zip((*axes,'v'),[*limits,max(1,span//(vlen*m//32))]))
            feasible=list(forward.blocking.tuples(extents,cap));keys={tuple(f.values()) for f in feasible}
            for f in feasible:
                values=tuple(f.values());q=math.prod(values)
                if any(tuple(v+int(i==j) for j,v in enumerate(values)) in keys for i in range(len(values))):continue
                key=(values,m,vlen if f['v']>1 else 0)
                if key in variants:variants[key]['vlens'].append(vlen);continue
                name='m'+str(m)+'_'+'_'.join(a+str(v) for a,v in f.items() if v>1)
                if f['v']>1:name+='_vlen'+str(vlen)
                path=folder/'unrolls'/name/'kernel.c';path.parent.mkdir(parents=True,exist_ok=False)
                path.write_text(Emitter(row,f,vlen,m).emit())
                variants[key]=dict(kind='unroll',source=str(path.relative_to(ROOT)),source_sha256=forward.sha(path),
                    lmul=m,vlens=[vlen],factors=f,peak_registers=(4*q+3)*m,maximal=True,scalar_assembly=False)
        catalogue.extend(dict(row,**v) for v in variants.values());print(row['layer'],row['layout'],len(variants),flush=True)
    (HERE/'UNROLL_CATALOGUE.json').write_text(json.dumps(catalogue,indent=2)+'\n')
    count=sum(2 if v==4096 else 1 for r in catalogue for v in r['vlens'])
    (HERE/'UNROLL_PLAN.json').write_text(json.dumps(dict(sources=len(catalogue),runs=count,excluded_bitstreams=['L4_V512'],policy='Componentwise-maximal useful-LMUL packets; 4Q outputs + 2 shared input groups + aligned mask group',cache_tiling='LLC only, unchanged'),indent=2)+'\n')
    print('TOTAL',len(catalogue),'sources',count,'FPGA runs')

if __name__=='__main__':main()
