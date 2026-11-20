#!/usr/bin/env python3
"""Enumerate every e32/m1 register-blocking tuple of the handwritten pooling.

All factors, not only maximal ones. No scalar host model. LLC tiles stay fixed.
Hold maximum + argmax for Q independent vector streams, using 2*Q+2 physical
registers including v0 mask and v31 candidate. Q<=15. Exact cleanup blocks avoid
overcomputation when a factor does not divide an extent.
"""
import hashlib
import itertools
import json
import math
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
VLENS = (512,1024,2048,4096)


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


class Emitter:
    def __init__(self,row,factors,vlen):
        self.row=row;self.f=factors;self.vlen=vlen
        self.C=row['channels'];self.H=row['height'];self.O=self.H//2
        self.tile=8 if row['layer']=='pool1' else 16
        self.axes=('n','c','out_y') if row['layout']=='NCHW' else ('n','out_y','out_x')
        self.limits=dict(n=self.tile,c=self.C,out_y=self.O,out_x=self.O)
        self.lines=[]

    def line(self,depth,text=''):
        self.lines.append('    '*depth+text)

    def block(self,depth,coords,active,vu):
        q=math.prod(active.values())*vu
        assert 1<=q<=15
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
        self.line(depth,'uintptr_t address, offset;')
        points=[]
        for point in itertools.product(*(range(active[a]) for a in self.axes),range(vu)):
            pos=dict(zip(self.axes,point[:-1]));vslot=point[-1]
            points.append((sum(pos[a]*input_coeff[a] for a in self.axes)+vslot*(self.vlen//32)*step_in,
                           sum(pos[a]*output_coeff[a] for a in self.axes)+vslot*(self.vlen//32)*step_out))
        instructions=[]

        def address_of(base,byte_offset):
            if -2048<=byte_offset<2048:
                instructions.append(f'addi %[address], %[{base}], {byte_offset}')
            else:
                instructions.extend([f'li %[offset], {byte_offset}',f'add %[address], %[{base}], %[offset]'])

        def load(reg,offset):
            address_of('input',offset*4)
            instructions.append((f'vle32.v v{reg}, (%[address])' if stride is None else
                                 f'vlse32.v v{reg}, (%[address]), %[stride]'))

        # Every stream remains live across all four pixel phases.
        for j,(i,o) in enumerate(points):
            load(1+j,i)
            instructions.append(f'vmv.v.i v{1+q+j}, 0')
        for pixel in (1,2,3):
            for j,(i,o) in enumerate(points):
                load(31,i+pixels[pixel])
                instructions.extend([f'vmflt.vv v0, v{1+j}, v31',
                                     f'vmerge.vim v{1+q+j}, v{1+q+j}, {pixel}, v0',
                                     f'vmerge.vvm v{1+j}, v{1+j}, v31, v0'])
        for j,(i,o) in enumerate(points):
            address_of('output',o*4);instructions.append(f'vse32.v v{1+j}, (%[address])')
            address_of('indices',o*4);instructions.append(f'vse32.v v{1+q+j}, (%[address])')
        self.line(depth,f'/* {q} live maximum/index pairs; {2*q+2} physical vector registers. */')
        self.line(depth,'asm volatile(')
        for instruction in instructions:
            self.line(depth+1,json.dumps(instruction+'\n\t'))
        self.line(depth+1,': [address] "=&r"(address), [offset] "=&r"(offset)')
        self.line(depth+1,': [input] "r"(in_base), [output] "r"(out_base), [indices] "r"(idx_base)'+
                  (f', [stride] "r"((ptrdiff_t){stride})' if stride else ''))
        clobbers=['v0',*('v'+str(r) for r in range(1,2*q+1)),'v31','memory']
        self.line(depth+1,': '+', '.join(json.dumps(r) for r in clobbers)+');')

    def vector_loop(self,depth,coords,active):
        axis='out_x' if self.row['layout']=='NCHW' else 'c'
        length=self.O if axis=='out_x' else self.C
        self.line(depth,'size_t '+axis+' = 0, vl;')
        vu=self.f['v']
        if vu>1:
            span=vu*(self.vlen//32)
            self.line(depth,f'for (; {axis} + {span} <= {length}; {axis} += {span}) {{')
            self.config(depth+1,str(self.vlen//32))
            self.block(depth+1,coords,active,vu)
            self.line(depth,'}')
            if length%span==0:
                return
        self.line(depth,f'for (; {axis} < {length}; {axis} += vl) {{')
        self.config(depth+1,f'{length} - {axis}')
        self.block(depth+1,coords,active,1)
        self.line(depth,'}')

    def config(self,depth,avl):
        self.line(depth,'asm volatile("vsetvli %0, %1, e32, m1, ta, ma"')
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
                    ' * v0 = mask, v31 = candidate, remaining registers = live max/index pairs.',
                    ' * Scalar address temporaries are early-clobber outputs of each asm block.',
                    ' */']
        self.line(0,f'void {self.row["function"]}(const float input[restrict {self.row["input_elements"]}],')
        self.line(1,f'float output[restrict {self.row["output_elements"]}], int indices[restrict {self.row["output_elements"]}]) {{')
        self.line(1,f'for (int tile_n = 0; tile_n < {32//self.tile}; tile_n++) {{')
        self.nest(2,0,{},{});self.line(1,'}');self.line(0,'}')
        return '\n'.join(self.lines)+'\n'


def main():
    rows=json.loads((HERE/'CASES.json').read_text());catalogue=[]
    for row in rows:
        folder=(ROOT/row['source']).parent
        simple=folder/'simple.c'
        variants={('simple',):dict(kind='simple',source=str(simple.relative_to(ROOT)),
                    source_sha256=sha(simple),factors={},live_pairs=1,peak_registers=4,vlens=list(VLENS))}
        axes=('n','c','out_y') if row['layout']=='NCHW' else ('n','out_y','out_x')
        limits=[8 if row['layer']=='pool1' else 16,
                row['channels'] if row['layout']=='NCHW' else row['height']//2,
                row['height']//2]
        for vlen in VLENS:
            length=row['height']//2 if row['layout']=='NCHW' else row['channels']
            strips=max(1,length//(vlen//32))
            for values in itertools.product(*(range(1,min(15,limit)+1) for limit in limits),
                                            range(1,min(15,strips)+1)):
                q=math.prod(values)
                if not 2<=q<=15:continue
                factors=dict(zip((*axes,'v'),values))
                key=(values,vlen if values[-1]>1 else 0)
                if key in variants:
                    variants[key]['vlens'].append(vlen);continue
                stem='unroll_'+'_'.join(a+str(factors[a]) for a in (*axes,'v') if factors[a]>1)
                if factors['v']>1:stem+='_vlen'+str(vlen)
                target=folder/'unrolls'/stem/'kernel.c'
                target.parent.mkdir(parents=True,exist_ok=True)
                text=Emitter(row,factors,vlen).emit()
                if target.exists() and target.read_text()!=text:
                    raise RuntimeError('Refusing to overwrite edited unroll '+str(target))
                target.write_text(text)
                entry=dict(kind='unroll',source=str(target.relative_to(ROOT)),source_sha256=sha(target),
                           factors=factors,live_pairs=q,peak_registers=2*q+2,vlens=[vlen],
                           vector_registers=['v0',*('v'+str(r) for r in range(1,2*q+1)),'v31'],
                           clobbers_complete=True,scalar_early_clobbers=['address','offset'],
                           fixed_vlmax=vlen//32 if factors['v']>1 else None,
                           exact_remainders=True,overcomputation=False)
                variants[key]=entry
        for entry in variants.values():
            record=dict(row,**entry,lmul=1,handwritten_base_sha256=sha(simple),
                        tiled_sha256=sha(folder/'tiled.c'),generator_sha256=sha(Path(__file__)))
            catalogue.append(record)
            if entry['kind']=='unroll':
                (ROOT/entry['source']).with_name('provenance.json').write_text(json.dumps(record,indent=2)+'\n')
        print(row['layer'],row['layout'],len(variants),'physical sources',flush=True)
    tasks=sum(2 if v==4096 else 1 for r in catalogue for v in r['vlens'])
    (HERE/'UNROLL_CATALOGUE.json').write_text(json.dumps(catalogue,indent=2)+'\n')
    (HERE/'UNROLL_PLAN.json').write_text(json.dumps(dict(status='GENERATED',sources=len(catalogue),
         fpga_runs=tasks,lmul=1,max_live_pairs=15,register_budget=32,cache_tiling='Unchanged LLC-only',
         enumeration='All integer factor tuples with product 2..15, plus handwritten simple baselines',
         include_nonmaximal=True,include_simd_strips=True,rvv_generated=True,fpga_executed=False),indent=2)+'\n')
    print('TOTAL',len(catalogue),'sources;',tasks,'FPGA runs',flush=True)


if __name__=='__main__':
    main()
