#!/usr/bin/env python3
"""Maximal register grouping of the handwritten pooling; scalar work stays in C.

Use the established operator policy: useful LMUL, all componentwise-maximal
independent point/SIMD-strip blocks, no coverage/pass filter and no convolution
double buffering. Count complete aligned LMUL groups, including the mask group.
No host model, no scalar assembly, and no changes to LLC tiles.
"""
import hashlib
import importlib.util
import itertools
import json
import math
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
VLENS = (512,1024,2048,4096)
LMULS = (1,2,4,8)
spec=importlib.util.spec_from_file_location('pool_existing_blocking',
    ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite/blocking.py')
blocking=importlib.util.module_from_spec(spec);spec.loader.exec_module(blocking)


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


class Emitter:
    def __init__(self,row,factors,vlen,lmul):
        self.row=row;self.f=factors;self.vlen=vlen;self.m=lmul
        self.C=row['channels'];self.H=row['height'];self.O=self.H//2
        self.tile=8 if row['layer']=='pool1' else 16
        self.axes=('n','c','out_y') if row['layout']=='NCHW' else ('n','out_y','out_x')
        self.limits=dict(n=self.tile,c=self.C,out_y=self.O,out_x=self.O)
        self.lines=[]

    def line(self,depth,text=''):
        self.lines.append('    '*depth+text)

    def block(self,depth,coords,active,vu):
        q=math.prod(active.values())*vu
        assert 1<=q and (2*q+2)*self.m<=32
        C,H,O=self.C,self.H,self.O
        n='(tile_n * '+str(self.tile)+' + '+coords['n']+')'
        if self.row['layout']=='NCHW':
            c,y,x=coords['c'],coords['out_y'],'out_x'
            inp=f'{n} * {C*H*H} + {c} * {H*H} + {y} * {2*H} + 2 * {x}'
            out=f'{n} * {C*O*O} + {c} * {O*O} + {y} * {O} + {x}'
            step_in,step_out=2,1
            input_coeff=dict(n=C*H*H,c=H*H,out_y=2*H)
            output_coeff=dict(n=C*O*O,c=O*O,out_y=O)
            pixels=(0,1,H,H+1);stride=8
        else:
            c,y,x='c',coords['out_y'],coords['out_x']
            out=f'{n} * {C*O*O} + {y} * {O*C} + {x} * {C} + {c}'
            output_coeff=dict(n=C*O*O,out_y=O*C,out_x=C)
            if self.row['layout']=='NHWC':
                inp=f'{n} * {C*H*H} + {y} * {2*H*C} + {x} * {2*C} + {c}'
                input_coeff=dict(n=C*H*H,out_y=2*H*C,out_x=2*C)
                pixels=(0,C,H*C,H*C+C);step_in=1;stride=None
            else:
                inp=f'{n} * {C*H*H} + {c} * {H*H} + {y} * {2*H} + {x} * 2'
                input_coeff=dict(n=C*H*H,out_y=2*H,out_x=2)
                pixels=(0,1,H,H+1);step_in=H*H;stride=4*H*H
            step_out=1
        self.line(depth,'const float *in_base = input + '+inp+';')
        self.line(depth,'float *out_base = output + '+out+';')
        self.line(depth,'int *idx_base = indices + '+out+';')
        points=[]
        for point in itertools.product(*(range(active[a]) for a in self.axes),range(vu)):
            pos=dict(zip(self.axes,point[:-1]));vslot=point[-1]
            points.append((sum(pos[a]*input_coeff[a] for a in self.axes),
                           sum(pos[a]*output_coeff[a] for a in self.axes),vslot))
        candidate=32-self.m

        def members(base):return ['v'+str(r) for r in range(base,base+self.m)]
        def load(reg):
            return (f'vle32.v v{reg}, (%[pixel])' if stride is None else
                    f'vlse32.v v{reg}, (%[pixel]), %[stride]')
        def pointer(base,offset,slot,step):
            return base+' + '+str(offset)+(f' + {slot} * vl * {step}' if slot else '')
        def assembly(instructions,operands,clobbers):
            self.line(depth,'asm volatile(')
            for instruction in instructions:self.line(depth+1,json.dumps(instruction+'\n\t'))
            self.line(depth+1,': : '+operands)
            self.line(depth+1,': '+', '.join(json.dumps(r) for r in dict.fromkeys([*clobbers,'memory']))+');')
        extra=f', [stride] "r"((ptrdiff_t){stride})' if stride else ''
        self.line(depth,f'/* {q} live max/index pairs, LMUL {self.m}; {(2*q+2)*self.m} reserved registers. */')
        if getattr(self,'simple_packet',False):
            # Keep the simple four-pixel sequence intact for each stream.
            # Its final maximum/index stay live until every stream is complete.
            for j,(i,o,slot) in enumerate(points):
                maximum=(1+j)*self.m;index=(1+q+j)*self.m
                for pixel in range(4):
                    self.line(depth,f'const float *pixel_{pixel}_{j} = '+pointer('in_base',i+pixels[pixel],slot,step_in)+';')
                instructions=[load(maximum).replace('%[pixel]',f'%[p0]'),f'vmv.v.i v{index}, 0']
                for pixel in (1,2,3):
                    instructions.extend([load(candidate).replace('%[pixel]',f'%[p{pixel}]'),
                        f'vmflt.vv v0, v{maximum}, v{candidate}',
                        f'vmerge.vim v{index}, v{index}, {pixel}, v0',
                        f'vmerge.vvm v{maximum}, v{maximum}, v{candidate}, v0'])
                operands=', '.join(f'[p{k}] "r"(pixel_{k}_{j})' for k in range(4))+extra
                assembly(instructions,operands,['v0',*members(maximum),*members(index),*members(candidate)])
            for j,(i,o,slot) in enumerate(points):
                maximum=(1+j)*self.m;index=(1+q+j)*self.m
                self.line(depth,f'float *out_{j} = '+pointer('out_base',o,slot,step_out)+';')
                self.line(depth,f'int *idx_{j} = '+pointer('idx_base',o,slot,step_out)+';')
                assembly([f'vse32.v v{maximum}, (%[out])',f'vse32.v v{index}, (%[idx])'],
                         f'[out] "r"(out_{j}), [idx] "r"(idx_{j})',[])
            return
        # C computes every pointer. Assembly contains vector instructions only.
        for j,(i,o,slot) in enumerate(points):
            maximum=(1+j)*self.m;index=(1+q+j)*self.m
            self.line(depth,f'const float *pixel_0_{j} = '+pointer('in_base',i,slot,step_in)+';')
            assembly([load(maximum),f'vmv.v.i v{index}, 0'],
                     f'[pixel] "r"(pixel_0_{j})'+extra,members(maximum)+members(index))
        for pixel in (1,2,3):
            for j,(i,o,slot) in enumerate(points):
                maximum=(1+j)*self.m;index=(1+q+j)*self.m
                self.line(depth,f'const float *pixel_{pixel}_{j} = '+pointer('in_base',i+pixels[pixel],slot,step_in)+';')
                assembly([load(candidate),f'vmflt.vv v0, v{maximum}, v{candidate}',
                          f'vmerge.vim v{index}, v{index}, {pixel}, v0',
                          f'vmerge.vvm v{maximum}, v{maximum}, v{candidate}, v0'],
                         f'[pixel] "r"(pixel_{pixel}_{j})'+extra,
                         ['v0',*members(candidate),*members(index),*members(maximum)])
        for j,(i,o,slot) in enumerate(points):
            maximum=(1+j)*self.m;index=(1+q+j)*self.m
            self.line(depth,f'float *out_{j} = '+pointer('out_base',o,slot,step_out)+';')
            self.line(depth,f'int *idx_{j} = '+pointer('idx_base',o,slot,step_out)+';')
            assembly([f'vse32.v v{maximum}, (%[out])',f'vse32.v v{index}, (%[idx])'],
                     f'[out] "r"(out_{j}), [idx] "r"(idx_{j})',[])

    def vector_loop(self,depth,coords,active):
        axis='out_x' if self.row['layout']=='NCHW' else 'c'
        length=self.O if axis=='out_x' else self.C
        self.line(depth,'size_t '+axis+' = 0;')
        vu=self.f['v']
        if vu>1:
            span=vu*(self.vlen*self.m//32)
            self.line(depth,f'for (; {axis} + {vu} * vl <= {length}; {axis} += {vu} * vl) {{')
            self.block(depth+1,coords,active,vu)
            self.line(depth,'}')
            if length%span==0:
                return
        self.line(depth,f'for (; {axis} < {length}; {axis} += vl) {{')
        self.block(depth+1,coords,active,1)
        self.line(depth,'}')

    def config(self,depth,avl):
        self.line(depth,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma"')
        self.line(depth+1,': "=r"(vl) : "r"((size_t)('+avl+')) : "memory");')

    def nest(self,depth,level,coords,active):
        if level==len(self.axes):
            return self.vector_loop(depth,coords,active)
        axis=self.axes[level];factor=self.f[axis];limit=self.limits[axis]
        full=limit//factor*factor;name=axis+'_base'
        self.line(depth,f'for (int {name} = 0; {name} < {full}; {name} += {factor}) {{')
        self.nest(depth+1,level+1,dict(coords,**{axis:name}),dict(active,**{axis:factor}))
        self.line(depth,'}')
        if full<limit:
            self.line(depth,'{')
            self.line(depth+1,f'const int {name} = {full}; /* Exact remainder, no padded work. */')
            self.nest(depth+1,level+1,dict(coords,**{axis:name}),dict(active,**{axis:limit-full}))
            self.line(depth,'}')

    def emit(self):
        self.lines=['#include <stddef.h>','#include <stdint.h>','',
                    '/* Generated unroll of the handwritten four-pixel mask/merge algorithm.',
                    ' * LLC tiling is unchanged. No host model; exact spatial/batch remainders.',
                    ' * Aligned LMUL groups hold max/index pairs and one shared candidate.',
                    ' * All scalar address/offset calculations are C; asm is RVV only.',
                    ' */']
        self.line(0,f'void {self.row["function"]}(const float input[restrict {self.row["input_elements"]}],')
        self.line(1,f'float output[restrict {self.row["output_elements"]}], int indices[restrict {self.row["output_elements"]}]) {{')
        length=self.O if self.row['layout']=='NCHW' else self.C
        assert length>0 and length&(length-1)==0
        self.line(1,'size_t vl;')
        self.config(1,str(length if self.f['v']==1 else self.vlen*self.m//32))
        self.line(1,'/* Power-of-two pooling spans have only full strips at the selected profiles. */')
        self.line(1,f'for (int tile_n = 0; tile_n < {32//self.tile}; tile_n++) {{')
        self.nest(2,0,{},{});self.line(1,'}');self.line(0,'}')
        return '\n'.join(self.lines)+'\n'


def main():
    rows=json.loads((HERE/'CASES.json').read_text());catalogue=[];decisions=[]
    for row in rows:
        cell=(ROOT/row['source']).parent.parent
        folder=cell/'generated'
        simple=folder/'simple.c'
        if not simple.exists():simple=cell/'rvv'/'simple.c'
        variants={('simple',):dict(kind='simple',source=str(simple.relative_to(ROOT)),lmul=1,
                    source_sha256=sha(simple),factors={},live_pairs=1,peak_registers=4,
                    actual_vector_writes=4,vlens=list(VLENS))}
        axes=('n','c','out_y') if row['layout']=='NCHW' else ('n','out_y','out_x')
        limits=[8 if row['layer']=='pool1' else 16,
                row['channels'] if row['layout']=='NCHW' else row['height']//2,
                row['height']//2]
        for vlen,lmul in itertools.product(VLENS,LMULS):
            length=row['height']//2 if row['layout']=='NCHW' else row['channels']
            if not blocking.useful_lmul(length,vlen,lmul):
                decisions.append(dict(layer=row['layer'],layout=row['layout'],vlen=vlen,lmul=lmul,
                                      span=length,status='SKIPPED',reason='Half LMUL already covers the vector span'))
                continue
            strips=max(1,length//(vlen*lmul//32));extents=dict(zip((*axes,'v'),[*limits,strips]))
            capacity=(32//lmul-2)//2
            candidates=list(blocking.tuples(extents,capacity))
            feasible={tuple(f[a] for a in extents) for f in candidates}
            maximal_count=0
            for factors in candidates:
                values=tuple(factors[a] for a in extents);q=math.prod(values)
                if q==1:continue
                if any(tuple(x+int(i==j) for j,x in enumerate(values)) in feasible for i in range(len(values))):continue
                maximal_count+=1
                key=(values,lmul,vlen if factors['v']>1 else 0)
                if key in variants:
                    variants[key]['vlens'].append(vlen);continue
                stem='unroll_m'+str(lmul)+'_'+'_'.join(a+str(factors[a]) for a in (*axes,'v') if factors[a]>1)
                if factors['v']>1:stem+='_vlen'+str(vlen)
                target=folder/'unrolls'/stem/'kernel.c'
                target.parent.mkdir(parents=True,exist_ok=True)
                text=Emitter(row,factors,vlen,lmul).emit()
                if target.exists() and target.read_text()!=text:
                    raise RuntimeError('Refusing to overwrite edited unroll '+str(target))
                target.write_text(text)
                entry=dict(kind='unroll',source=str(target.relative_to(ROOT)),source_sha256=sha(target),
                           factors=factors,lmul=lmul,live_pairs=q,peak_registers=(2*q+2)*lmul,vlens=[vlen],
                           actual_vector_writes=1+(2*q+1)*lmul,maximal=True,
                           candidate_register=32-lmul,mask_register=0,
                           clobbers_complete=True,scalar_assembly=False,
                           fixed_vlmax=vlen*lmul//32 if factors['v']>1 else None,
                           exact_remainders=True,overcomputation=False)
                variants[key]=entry
            decisions.append(dict(layer=row['layer'],layout=row['layout'],vlen=vlen,lmul=lmul,span=length,
                                  status='SELECTED',point_extents=extents,feasible=len(candidates),
                                  maximal=maximal_count,register_pair_capacity=capacity))
        for entry in variants.values():
            record=dict(row,**entry,handwritten_base_sha256=sha(simple),
                        tiled_sha256=sha(cell/'pluto'/'tiled.c'),generator_sha256=sha(Path(__file__)))
            catalogue.append(record)
            if entry['kind']=='unroll':
                (ROOT/entry['source']).with_name('provenance.json').write_text(json.dumps(record,indent=2)+'\n')
        print(row['layer'],row['layout'],len(variants),'physical sources',flush=True)
    tasks=sum(2 if v==4096 else 1 for r in catalogue for v in r['vlens'])
    (HERE/'UNROLL_CATALOGUE.json').write_text(json.dumps(catalogue,indent=2)+'\n')
    (HERE/'PROFILE_DECISIONS.json').write_text(json.dumps(decisions,indent=2)+'\n')
    (HERE/'UNROLL_PLAN.json').write_text(json.dumps(dict(status='GENERATED',sources=len(catalogue),
         fpga_runs=tasks,lmuls=LMULS,register_budget=32,cache_tiling='Unchanged LLC-only',
         enumeration='All componentwise-maximal feasible blocks at useful LMULs, plus handwritten m1 simple baselines',
         policy_source='experiments/tilemind_flow/operators/fpga_register_sweep_20261117/README.md',
         scalar_assembly=False,double_buffer=False,include_nonmaximal=False,include_simd_strips=True,
         rvv_generated=True,fpga_executed=False),indent=2)+'\n')
    print('TOTAL',len(catalogue),'sources;',tasks,'FPGA runs',flush=True)


if __name__=='__main__':
    main()
