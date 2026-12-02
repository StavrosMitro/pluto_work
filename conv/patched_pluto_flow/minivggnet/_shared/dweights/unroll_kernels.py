#!/usr/bin/env python3
"""Output unroll-and-jam and RVV lowering of actual batch-only Pluto dW ASTs.

NHWC: SIMD over Pluto's innermost axis. RSCK dW puts k there: one shared G
vector per (n,h,w), I scalars, independent c/r/s outputs (KRSC: c SIMD, I
vectors in two buffers, G scalars, k/r/s outputs).
NCHW/Flat: spatial reductions, independent k/c/r/s outputs, full s3 slides
where feasible. Cache all distinct G vectors. Prefer the forward four-input
pipeline when it fits; otherwise use compact in-place slide reuse.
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

import copy
from collections import Counter
from functools import lru_cache
import hashlib
import itertools
from pathlib import Path
import re
import sys
from pycparser import c_ast as ca, c_parser
import rvv_lower as lower
import format_rvv
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')))
import ir

def substitute(n,values):
    if n is None:return None
    if isinstance(n,ca.ID) and n.name in values:return copy.deepcopy(values[n.name])
    result=type(n).__new__(type(n))
    for field in n.__slots__:
        if field=='__weakref__':continue
        v=getattr(n,field)
        if isinstance(v,ca.Node):v=substitute(v,values)
        elif isinstance(v,list):v=[substitute(x,values) if isinstance(x,ca.Node) else x for x in v]
        setattr(result,field,v)
    return result

def mac(n):
    if not isinstance(n,ca.Assignment) or n.op!='+=' or not isinstance(n.lvalue,ca.ArrayRef):return None
    assert isinstance(n.rvalue,ca.BinaryOp) and n.rvalue.op=='*'
    refs=tuple(ir.reference(x) for x in (n.lvalue,n.rvalue.left,n.rvalue.right))
    assert tuple(r.array for r in refs)==('O','I','G')
    return refs

def macs(n):return [m for x in lower.nodes(n) if (m:=mac(x))]

def jam(nodes):
    first=nodes[0]
    if all(isinstance(n,ca.Compound) for n in nodes):
        assert len({len(n.block_items or []) for n in nodes})==1
        items=[]
        for group in zip(*(n.block_items or [] for n in nodes)):
            merged=jam(list(group));items.extend(merged.block_items if isinstance(merged,ca.Compound) else [merged])
        return ca.Compound(items)
    if all(isinstance(n,ca.For) for n in nodes):
        headers={(lower.code(n.init) if n.init else '',lower.code(n.cond),lower.code(n.next)) for n in nodes}
        assert len(headers)==1,'Dependent output bounds cannot be jammed'
        result=copy.deepcopy(first);result.stmt=jam([n.stmt for n in nodes]);return result
    if all(mac(n) is not None for n in nodes):return ca.Compound(nodes)
    assert len({lower.code(n) for n in nodes})==1,'Unexpected independent-copy skeleton'
    assert isinstance(first,(ca.Assignment,ca.Pragma,ca.EmptyStatement))
    if isinstance(first,ca.Assignment):assert isinstance(first.lvalue,ca.ID) and first.op=='='
    return copy.deepcopy(first)

@lru_cache(maxsize=24)
def parsed(path,digest):
    text=_ws.resource(Path(path)).read_text();assert hashlib.sha256(text.encode()).hexdigest()==digest
    clean='\n'.join(l for l in text.splitlines() if not l.lstrip().startswith('#'))
    tree=c_parser.CParser().parse(clean)
    function=next(x for x in tree.ext if isinstance(x,ca.FuncDef))
    return text, function.body

def prepare(path,meta,factors):
    text,body=parsed(str(path),hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest())
    coords=meta['final_schedule'].strip('()').split(', ')
    axes={f't{i+1}':a for i,a in enumerate(coords) if a in ('k','c','r','s','n','h','w','t')}
    applied=set()
    def visit(n):
        if isinstance(n,ca.Compound):
            n.block_items=[visit(x) for x in n.block_items or []];return n
        if not isinstance(n,ca.For):return n
        axis=axes.get(lower.var(n));factor=factors.get(axis,1)
        n.stmt=visit(n.stmt)
        if factor==1:return n
        assert axis in ('k','c','r','s')
        assert ir.constant(n.init.rvalue)==0 and ir.constant(n.cond.right) is not None
        extent=ir.constant(n.cond.right)+1;name=lower.var(n)
        assert factor<=extent
        for x in lower.nodes(n.stmt):
            if isinstance(x,ca.For):assert name not in ir.dependencies(x.init)|ir.dependencies(x.cond)
        copies=[substitute(n.stmt,{name:ca.BinaryOp('+',ca.ID(name),ca.Constant('int',str(i)))}) if i else copy.deepcopy(n.stmt) for i in range(factor)]
        main=copy.deepcopy(n);main.cond.right=ca.Constant('int',str(extent-factor))
        main.next=ca.Assignment('+=',ca.ID(name),ca.Constant('int',str(factor)));main.stmt=jam(copies)
        applied.add(axis)
        if extent%factor:
            tail=copy.deepcopy(n);tail.init=None
            return ca.Compound([main,tail])
        return main
    result=visit(copy.deepcopy(body))
    assert applied=={a for a,u in factors.items() if u>1}
    return text, result, axes

def shifted(a,b):
    if a.array!=b.array or len(a.dims)!=len(b.dims):return False
    if any(ir.poly(x)!=ir.poly(y) for x,y in zip(a.dims[:-1],b.dims[:-1])):return False
    left,right=ir.poly(a.dims[-1]),ir.poly(b.dims[-1])
    assert left is not None and right is not None
    diff=Counter(right);diff.subtract(left)
    return all(v==0 for k,v in diff.items() if k) and diff.get('',0)==1

HOST='''
#ifndef DW_HOST_VLMAX
#define DW_HOST_VLMAX 7
#endif
static void dw_load(float*d,const float*s,size_t vl) {for(size_t j=0;j<vl;j++)d[j]=s[j];}
static void dw_store(float*d,const float*s,size_t vl) {for(size_t j=0;j<vl;j++)d[j]=s[j];}
static void dw_zero(float*d,size_t vl) {for(size_t j=0;j<vl;j++)d[j]=0;}
static void dw_slide(float*d,const float*s,float last,size_t vl) {for(size_t j=0;j+1<vl;j++)d[j]=s[j+1];d[vl-1]=last;}
static void dw_vv(float*d,const float*x,const float*g,size_t vl) {for(size_t j=0;j<vl;j++)d[j]=__builtin_fmaf(x[j],g[j],d[j]);}
static void dw_vf(float*d,const float*x,float g,size_t vl) {for(size_t j=0;j<vl;j++)d[j]=__builtin_fmaf(x[j],g,d[j]);}
'''

class Emitter:
    def __init__(self,meta,m,un,axes,host):
        self.meta=meta;self.m=m;self.un=un;self.axes=axes;self.host=host;self.lines=[];self.metrics=Counter();self.regions=[]
        self.nhwc=meta['layout']=='nhwc'
        coords=[a for a in meta['final_schedule'].strip('()').split(', ') if a in ('k','c','r','s','n','h','w','t')]
        self.vector=coords[-1]
        assert self.vector==({'nchw':'w','flat':'t'}.get(meta['layout']) or self.vector) and (not self.nhwc or self.vector in 'ck')
        self.span=meta['shape'][self.vector.upper()] if self.nhwc else meta['shape']['Q'] if meta['layout']=='nchw' else meta['shape']['P']*(meta['shape']['Q']+2)
        # VLMAX and the complete NCHW/NHWC vector axes are powers of two.
        # AVL=span therefore selects either span or a divisor of span. Every
        # strip uses the same VL; keep the returned step, configure only once.
        self.fixed_vl=meta['layout']!='flat' and self.span>0 and self.span&(self.span-1)==0
        # Flat: strip-invariant base pointers, declared once per reduction iteration.
        self.bases=None
    def e(self,indent,text):self.lines.extend('  '*indent+l for l in text.splitlines())
    def address(self,ref):
        if self.bases is None or 'dw_x' not in ref.deps:return f'&{ref.text}'
        last=len(ref.dims)-1
        assert ref.coefficient('dw_x',last)==1 and all(ref.coefficient('dw_x',d)==0 for d in range(last)),ref.text
        # One pointer per row; constant shifts (the s taps) become immediate offsets.
        p=ir.poly(ref.dims[last]);offset=p.get('',0)
        inner=' + '.join(k if v==1 else f'{v} * {k}' for k,v in sorted(p.items()) if k not in ('','dw_x')) or '0'
        base=ref.array+''.join(f'[{ir.code(x)}]' for x in ref.dims[:last])+f'[{inner}]'
        return self.bases.setdefault(base,f'dw_p{len(self.bases)}')+' + dw_x'+(f' + {offset}' if offset else '')
    def writes(self,*regs):return ','.join(f'"v{r}"' for r in sorted({b+j for b in regs for j in range(self.m)}))
    def op(self,indent,text,outputs='',inputs='',written=(),memory=False,scalar_dest=False):
        clobbers=','.join(f'"v{r}"' for r in written) if scalar_dest else self.writes(*written)
        if memory:clobbers+=(', ' if clobbers else '')+'"memory"'
        self.e(indent,lower.asm(text,outputs,inputs,clobbers))
    def setvl(self,indent,avl,out='dw_vl',policy='ta'):
        if self.host:self.e(indent,f'{out} = ({avl}) < DW_HOST_VLMAX ? ({avl}) : DW_HOST_VLMAX;')
        else:self.op(indent,f'vsetvli %0, %1, e32, m{self.m}, {policy}, ma',f'"=r"({out})',f'"r"((size_t)({avl}))')
    def load(self,ind,reg,ref):
        self.metrics[ref.array+'_loads']+=1
        if self.host:self.e(ind,f'dw_load(dw_regs[{reg}], {self.address(ref)}, dw_vl);')
        else:self.op(ind,f'vle32.v v{reg}, (%0)',inputs=f'"r"({self.address(ref)})',written=(reg,),memory=True)
    def zero(self,ind,reg):
        if self.host:self.e(ind,f'dw_zero(dw_regs[{reg}], dw_vl);')
        else:self.op(ind,f'vmv.v.i v{reg}, 0',written=(reg,))
    def slide(self,ind,dest,src,ref):
        self.metrics['slides']+=1;fill=f'*({self.address(ref)} + dw_vl - 1)'
        if self.host:self.e(ind,f'dw_slide(dw_regs[{dest}], dw_regs[{src}], {fill}, dw_vl);')
        else:self.op(ind,f'vfslide1down.vf v{dest}, v{src}, %0',inputs=f'"f"({fill})',written=(dest,))
    def fmavv(self,ind,out,x,g):
        self.metrics['fmas']+=1
        if self.host:self.e(ind,f'dw_vv(dw_regs[{out}], dw_regs[{x}], dw_regs[{g}], dw_vl);')
        else:self.op(ind,f'vfmacc.vv v{out}, v{x}, v{g}',written=(out,))
    def fmavf(self,ind,out,x,g):
        self.metrics['fmas']+=1
        if self.host:self.e(ind,f'dw_vf(dw_regs[{out}], dw_regs[{x}], {g}, dw_vl);')
        else:self.op(ind,f'vfmacc.vf v{out}, %0, v{x}',inputs=f'"f"({g})',written=(out,))
    def chunk(self,ms,ind,targets,temps,gtemps,pipeline):
        assert len({o.key for o,_,_ in ms})==len(ms),'Chunk must contain independent output updates'
        grouped={}
        for out,inp,g in ms:
            grouped.setdefault(inp.key,[inp,[]])[1].append((out,inp,g))
        events=list(grouped.values())
        if self.nhwc:
            # The operand indexed by the SIMD axis is the vector, the other a scalar.
            def split(item):
                _,i,g=item;return (i,g) if 'dw_x' in i.deps else (g,i)
            grouped={}
            for item in ms:
                vec,_=split(item);grouped.setdefault(vec.key,[vec,[]])[1].append(item)
            events=list(grouped.values())
            # Explicit scalar reuse is bounded; avoid holding every scalar
            # in large output blocks after the forward scalar-spill finding.
            cache={};counts=Counter(split(x)[1].key for x in ms)
            for x in ms:
                s=split(x)[1]
                if counts[s.key]>1 and s.key not in cache and len(cache)<8:
                    name=f'dw_{s.array.lower()}{len(cache)}';cache[s.key]=name;self.e(ind,f'float {name} = {s.text};')
            def fmas(items,reg):
                for x in items:s=split(x)[1];self.fmavf(ind,targets[x[0].key],reg,cache.get(s.key,s.text))
            self.load(ind,temps[0],events[0][0])
            for i,(_,items) in enumerate(events):
                reg=temps[i%2];fmas(items[:1],reg)
                if i+1<len(events):self.load(ind,temps[(i+1)%2],events[i+1][0]);self.metrics['early_loads']+=1
                fmas(items[1:],reg)
            return
        # Output-loop jamming can interleave filter rows before columns.
        # Each output is updated once here, so group adjacent I taps freely.
        def address_order(event):
            result=[]
            for dim in event[0].dims:
                p=ir.poly(dim);assert p is not None
                result.append((tuple(sorted((k,v) for k,v in p.items() if k)),p.get('',0)))
            return tuple(result)
        events.sort(key=address_order)
        gs={g.key:g for _,_,g in ms}
        assert len(gs)==len(gtemps)
        gmap={key:reg for key,reg in zip(gs,gtemps)}
        for key,g in gs.items():self.load(ind,gmap[key],g)
        def fmas(items,reg):
            for o,_,g in items:self.fmavv(ind,targets[o.key],reg,gmap[g.key])
        rows=[]
        for event in events:
            if rows and len(rows[-1])<3 and shifted(rows[-1][-1][0],event[0]):rows[-1].append(event)
            else:rows.append([event])
        if pipeline:
            current=0;self.load(ind,temps[current],rows[0][0][0])
            for i,row in enumerate(rows):
                other=[j for j in range(4) if j!=current];regs=[current]
                fmas(row[0][1][:1],temps[current])
                for j,(ref,_) in enumerate(row[1:]):self.slide(ind,temps[other[j]],temps[regs[-1]],ref);regs.append(other[j])
                if i+1<len(rows):self.load(ind,temps[other[2]],rows[i+1][0][0]);self.metrics['early_loads']+=1
                fmas(row[0][1][1:],temps[current])
                for (_,items),reg in zip(row[1:],regs[1:]):fmas(items,temps[reg])
                current=other[2]
        else:
            for row in rows:
                self.load(ind,temps[0],row[0][0]);fmas(row[0][1],temps[0])
                for ref,items in row[1:]:self.slide(ind,temps[0],temps[0],ref);fmas(items,temps[0])
    def region(self,n,ind):
        vector=self.vector
        def remove_simd(x):
            if isinstance(x,ca.For):
                if self.axes.get(lower.var(x))==vector:
                    return substitute(x.stmt,{lower.var(x):ca.ID('dw_x')})
                x.stmt=remove_simd(x.stmt)
            elif isinstance(x,ca.Compound):x.block_items=[remove_simd(c) for c in x.block_items or []]
            return x
        tree=remove_simd(copy.deepcopy(n));ms=macs(tree)
        outs={o.key:o for o,_,_ in ms};gs={g.key:g for _,_,g in ms}
        assert ms and not any(o.deps & ir.defined(tree) for o in outs.values())
        a=len(outs);ng=len(gs);stream_count=len({i.key for _,i,_ in ms})//3
        pipeline=not self.nhwc and stream_count>=2 and (a+ng+4)*self.m<=32
        vectors={(i if 'dw_x' in i.deps else g).key for _,i,g in ms}
        nt=(2 if len(vectors)>1 else 1) if self.nhwc else 4 if pipeline else 1
        used=(a+nt+(0 if self.nhwc else ng))*self.m;assert used<=32
        targets={key:i*self.m for i,key in enumerate(outs)}
        temps=[(a+i)*self.m for i in range(nt)]
        gtemps=[] if self.nhwc else [(a+nt+i)*self.m for i in range(ng)]
        self.regions.append(dict(accumulators=a,G_vectors=0 if self.nhwc else ng,input_buffers=nt,
                                 registers_reserved=used,forward_pipeline=pipeline))
        self.e(ind,'{');ind+=1
        self.e(ind,'size_t dw_vl;')
        if self.nhwc:
            if self.fixed_vl and not self.host:self.e(ind,'dw_vl = dw_fixed_vl;')
            self.e(ind,f'for (long dw_x=0; dw_x<{self.span}; dw_x+=(long)dw_vl) {{');ind+=1
            if not self.fixed_vl or self.host:self.setvl(ind,f'{self.span}-dw_x')
            self.e(ind,f'if ({lower.code(n.init.rvalue)} == 0) {{')
            for reg in targets.values():self.zero(ind+1,reg)
            self.e(ind,'} else {')
            for key,ref in outs.items():self.load(ind+1,targets[key],ref)
            self.e(ind,'}')
        else:
            self.e(ind,'dw_vl = dw_max;')
            for reg in targets.values():self.zero(ind,reg)
        def emit(x,depth):
            if isinstance(x,ca.For):
                if self.axes.get(lower.var(x))=='n' and self.un==2:
                    name=lower.var(x);end=lower.code(x.cond.right)
                    self.e(depth,f'for ({lower.code(x.init)}; {name}+1<=({end}); {name}+=2) {{')
                    emit(x.stmt,depth+1)
                    emit(substitute(x.stmt,{name:ca.BinaryOp('+',ca.ID(name),ca.Constant('int','1'))}),depth+1)
                    self.e(depth,'}')
                    self.e(depth,f'for (; {lower.code(x.cond)}; {lower.code(x.next)}) {{');emit(x.stmt,depth+1);self.e(depth,'}')
                else:
                    self.e(depth,(lower.header(x) if x.init else f'for (; {lower.code(x.cond)}; {lower.code(x.next)})')+' {')
                    emit(x.stmt,depth+1);self.e(depth,'}')
                return
            if isinstance(x,ca.Compound):
                batch=[]
                def flush():
                    if not batch:return
                    hoist=self.meta['layout']=='flat'
                    if hoist:saved,self.lines,self.bases=self.lines,[],{}
                    if not self.nhwc:
                        self.e(depth,f'for (long dw_x=0; dw_x<{self.span}; dw_x+=(long)dw_vl) {{')
                        if not self.fixed_vl or self.host:self.setvl(depth+1,f'{self.span}-dw_x',policy='tu')
                    self.chunk(batch,depth if self.nhwc else depth+1,targets,temps,gtemps,pipeline)
                    if not self.nhwc:self.e(depth,'}')
                    if hoist:
                        # Without this the compiler rebuilds every address (mul) in each strip.
                        strip,self.lines=self.lines,saved
                        self.e(depth,'{')
                        for base,name in self.bases.items():self.e(depth+1,f'const float *{name} = &{base};')
                        # Opaque value: the compiler cannot rebuild it inside the strip loop.
                        if not self.host:
                            for name in self.bases.values():self.e(depth+1,f'asm("" : "+r"({name}));')
                        self.lines.extend('  '+l for l in strip)
                        self.e(depth,'}')
                        self.bases=None
                    batch.clear()
                def flat(items):
                    for child in items:
                        if isinstance(child,ca.Compound):yield from flat(child.block_items or [])
                        else:yield child
                for child in flat(x.block_items or []):
                    m=mac(child)
                    if m:batch.append(m)
                    elif isinstance(child,(ca.Pragma,ca.EmptyStatement)):continue
                    elif isinstance(child,ca.Assignment) and isinstance(child.lvalue,ca.ID) and child.lvalue.name in ('lbv','ubv'):continue
                    else:flush();emit(child,depth)
                flush();return
            if isinstance(x,(ca.Assignment,ca.Decl)):self.e(depth,lower.code(x)+';')
            elif not isinstance(x,(ca.Pragma,ca.EmptyStatement)):raise ValueError(type(x))
        emit(tree,ind)
        if self.nhwc:
            for key,ref in outs.items():
                self.metrics['O_stores']+=1
                if self.host:self.e(ind,f'dw_store(&{ref.text}, dw_regs[{targets[key]}], dw_vl);')
                else:self.op(ind,f'vse32.v v{targets[key]}, (%0)',inputs=f'"r"(&{ref.text})',memory=True)
            ind-=1;self.e(ind,'}')
        else:
            if not self.fixed_vl or self.host:self.setvl(ind,'dw_max',policy='tu')
            seed=temps[0];dest=gtemps[0]
            if not self.host:self.op(ind,f'vmv.s.x v{seed}, zero',written=(seed,),scalar_dest=True)
            for j,(key,ref) in enumerate(outs.items()):
                self.metrics['reductions']+=1;self.e(ind,f'float dw_sum{j};')
                if self.host:
                    self.e(ind,f'dw_sum{j}=0; for(size_t dw_j=0; dw_j<dw_max; dw_j++) dw_sum{j}+=dw_regs[{targets[key]}][dw_j];')
                else:self.op(ind,f'vfredusum.vs v{dest}, v{targets[key]}, v{seed}\n\tvfmv.f.s %0, v{dest}',outputs=f'"=f"(dw_sum{j})',written=(dest,),scalar_dest=True)
                self.e(ind,f'{ref.text} += dw_sum{j};')
        ind-=1;self.e(ind,'}')
    def node(self,n,ind):
        if isinstance(n,ca.For):
            if n.init and self.axes.get(lower.var(n))=='n':self.region(n,ind);return
            head=lower.header(n) if n.init else f'for (; {lower.code(n.cond)}; {lower.code(n.next)})'
            self.e(ind,head+' {');self.node(n.stmt,ind+1);self.e(ind,'}')
        elif isinstance(n,ca.Compound):
            for x in n.block_items or []:self.node(x,ind)
        elif isinstance(n,(ca.Decl,ca.Assignment)):self.e(ind,lower.code(n)+';')
        elif not isinstance(n,(ca.Pragma,ca.EmptyStatement)):raise ValueError(type(n))

def generate(path,meta,lmul,factors,un=1,host=False):
    assert un in (1,2)
    text,tree,axes=prepare(path,meta,factors)
    scalar=text[:text.index('void dweight(void) {')]+'void dweight(void) '+lower.code(tree)+'\n'
    if meta['layout']=='nhwc':tree.block_items=[n for n in tree.block_items if not(isinstance(n,ca.For) and n.init and lower.var(n)=='k')]
    e=Emitter(meta,lmul,un,axes,host)
    if not e.nhwc:
        if host:e.e(1,f'size_t dw_max=DW_HOST_VLMAX<{e.span}?DW_HOST_VLMAX:{e.span};')
        else:
            e.e(1,'size_t dw_max;')
            if e.fixed_vl:e.setvl(1,str(e.span),'dw_max','tu')
            else:
                e.setvl(1,'(size_t)-1','dw_max','tu')
                e.e(1,f'if (dw_max>{e.span}) {{');e.setvl(2,str(e.span),'dw_max','tu');e.e(1,'}')
    elif e.fixed_vl and not host:
        e.e(1,'size_t dw_fixed_vl;');e.setvl(1,str(e.span),'dw_fixed_vl')
    setup=e.lines;e.lines=[]
    e.node(tree,1);assert e.regions
    if setup:
        # Scalar O initialization may compile to memset. Configure VL after
        # that initialization, immediately before the first scheduled loop.
        at=next(i for i,line in enumerate(e.lines) if re.match(r'\s*for \(t\d+',line))
        e.lines[at:at]=setup
    source='/* Output-unrolled RVV from batch-only Pluto AST; numerical checks sampled. */\n#include <stddef.h>\n'
    source+=text[:text.index('void dweight(void) {')]
    if host:source+=HOST
    source+='void dweight(void) {\n'
    if host:source+='  float dw_regs[32][DW_HOST_VLMAX];\n'
    source+='\n'.join(e.lines)+'\n}\n'
    info=dict(layout=meta['layout'],lmul=lmul,unroll_s=factors['s'],factors=factors,reduction_unroll_n=un,
              mode=('db' if max(r['input_buffers'] for r in e.regions)>1 else 'ld') if e.nhwc else 'sl' if factors['s']==3 else 'ld',
              vector_axis=e.vector,
              horizontal_reduction=not e.nhwc,registers_reserved=max(r['registers_reserved'] for r in e.regions),
              regions=e.regions,metrics=dict(e.metrics),batch_tile=meta['batch_tile'],
              source_sha256=hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest(),
              strip_mining='One dynamic strip loop per reduction body; no static full/tail split',
              reduction_seed='Dead I operand reused once per output region; result in dead G operand' if not e.nhwc else 'No horizontal reduction')
    if meta['layout']=='flat':info.update(strip_addresses='Strip-invariant base pointers per reduction iteration; one add per access in the strip')
    if e.nhwc:info.update(vector_operand='G' if e.vector=='k' else 'I',scalar_operand='I' if e.vector=='k' else 'G')
    if e.fixed_vl:info.update(vector_configuration='Once per function; power-of-two full axis; dynamic returned-VL step retained',
                             invariant_vl=True,final_vl_restore=False)
    source=format_rvv.present(source,meta,lmul,factors,un,info,'host' if host else 'rvv')
    return source,scalar,info
