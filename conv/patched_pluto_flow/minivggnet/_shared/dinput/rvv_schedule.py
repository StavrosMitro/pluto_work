#!/usr/bin/env python3
"""Scheduled dInput RVV lowering: output seeding, load reuse, slides and DB.

The original custom_rvv.py and its checked artifacts remain a frozen baseline.
This module keeps every output's MAC sequence while scheduling independent
outputs together. The forward four-input-group slide pipeline is used for
visible contiguous tap runs; an ordered cache handles interleaved tap streams.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from collections import Counter, defaultdict
import copy
import hashlib
import heapq
import json
import math
import re

import custom_rvv as basegen
from custom_rvv import ca, ir, base

TEMP_GROUPS={'ld':1,'sl':4,'db':2}


def hoist_constant_configuration(source,span,lmul):
    """Remove only full-axis strip setup; leave all MAC/control text intact.

    Also supports refreshing previously generated sources without rebuilding
    their expensive unrolled ASTs. Fresh generation uses this exact pass.
    """
    assert span>0 and span&(span-1)==0
    marker='size_t vl; long di_x;\n'
    setup=f'asm volatile("vsetvli %0, %1, e32, m{lmul}, ta, ma" : "=r"(vl) : "r"((size_t){span}));\n'
    assert source.count(marker)==1
    if marker+setup in source:
        assert source.count('vsetvli')==1
        return source
    pattern=re.compile(r'^[ \t]*size_t di_avl = ([^\n]+)\n[ \t]*(asm volatile\("vsetvli[^\n]+\);)\n',re.M)
    removed=[]
    def replace(match):
        assert re.sub(r'\s+','',match[1])==f'(size_t)(({span-1})-di_x+1);'
        assert f'e32, m{lmul}, ta, ma' in match[2] and '"=r"(vl)' in match[2]
        removed.append(match[0]);return ''
    result=pattern.sub(replace,source)
    assert removed and 'vsetvli' not in result
    return result.replace(marker,marker+setup)


def operand(mac,layout):return mac.weight if layout=='nhwc' else mac.input


def events(macs,layout):
    """Topologically group equal operands without changing any output sum."""
    groups={};position={};edges=defaultdict(set);degree=Counter();last={}
    for i,mac in enumerate(macs):
        key=operand(mac,layout).key
        if key not in groups:groups[key]=[operand(mac,layout),[]];position[key]=i
        groups[key][1].append(mac)
        previous=last.get(mac.output.key)
        if previous is not None and previous!=key and key not in edges[previous]:
            edges[previous].add(key);degree[key]+=1
        last[mac.output.key]=key
    ready=[(position[k],k) for k in groups if degree[k]==0];heapq.heapify(ready);order=[]
    while ready:
        adjacent=[item for item in ready if order and layout!='nhwc' and shifted(order[-1][0],groups[item[1]][0])]
        if adjacent:
            item=min(adjacent);ready.remove(item);heapq.heapify(ready);_,key=item
        else:_,key=heapq.heappop(ready)
        order.append(groups[key])
        for nxt in edges[key]:
            degree[nxt]-=1
            if degree[nxt]==0:heapq.heappush(ready,(position[nxt],nxt))
    def sequences(items):
        out=defaultdict(list)
        for m in items:out[m.output.key].append((m.input.key,m.weight.key))
        return dict(out)
    if len(order)!=len(groups) or sequences(m for _,ms in order for m in ms)!=sequences(macs):
        # Conservative fallback for a repeated operand in incompatible phases.
        order=[]
        for mac in macs:
            ref=operand(mac,layout)
            if order and order[-1][0].key==ref.key:order[-1][1].append(mac)
            else:order.append([ref,[mac]])
    assert sequences(m for _,ms in order for m in ms)==sequences(macs)
    return order


def shifted(a,b,delta=1):
    if a.array!=b.array or len(a.dims)!=len(b.dims):return False
    if any(ir.poly(x)!=ir.poly(y) for x,y in zip(a.dims[:-1],b.dims[:-1])):return False
    left,right=ir.poly(a.dims[-1]),ir.poly(b.dims[-1])
    if left is None or right is None:return False
    difference=dict(right)
    for k,v in left.items():difference[k]=difference.get(k,0)-v
    return not any(v for k,v in difference.items() if k) and difference.get('',0)==delta


def runs(plan):
    result=[]
    for event in plan:
        if result and len(result[-1])<3 and shifted(result[-1][-1][0],event[0]):result[-1].append(event)
        else:result.append([event])
    return result


def straighten(tree,drop_dead_assignments=False):
    """Flatten synthetic blocks so visible taps reach one scheduling batch."""
    def visit(n):
        if isinstance(n,ca.Compound):
            items=[]
            for child in ir.children(n):
                child=visit(child)
                if isinstance(child,ca.Compound) and not any(isinstance(x,ca.Decl) for x in ir.children(child)):items.extend(ir.children(child))
                else:items.append(child)
            n.block_items=items
        elif isinstance(n,ca.For):n.stmt=visit(n.stmt)
        elif isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue)
            if n.iffalse:n.iffalse=visit(n.iffalse)
        return n
    result=visit(tree)
    if drop_dead_assignments:
        def reads(n):
            if isinstance(n,ca.Assignment) and n.op=='=' and isinstance(n.lvalue,ca.ID):return ir.dependencies(n.rvalue)
            if isinstance(n,ca.ID):return {n.name}
            return set().union(*(reads(c) for _,c in n.children()))
        used=reads(result)
        def prune(n):
            if isinstance(n,ca.Compound):
                n.block_items=[prune(c) for c in ir.children(n) if not (isinstance(c,ca.Assignment) and c.op=='=' and isinstance(c.lvalue,ca.ID) and c.lvalue.name not in used)]
            elif isinstance(n,ca.For):n.stmt=prune(n.stmt)
            return n
        result=prune(result)
    return result


def normalize_taps(tree,metadata,mode,tap_unroll=(3,3)):
    """Expose small unskewed taps without changing their iteration order.

    By default all modes expose all rows/columns, including2+1 cleanups.
    The NHWC tap experiment can retain either axis as a runtime loop.
    NHWC DB alternates two physical groups over that possibly odd stream;
    it never speculatively loads a nonexistent final weight.
    Skewed reduction loops are never custom-unrolled by this pass.
    """
    assert tuple(tap_unroll) in ((1,1),(1,3),(3,1),(3,3))
    if tuple(tap_unroll)!=(3,3):
        assert metadata['layout']=='nhwc','Partial taps are currently an NHWC-only experiment'
    if metadata['mode']!='noskew':return tree,0
    expanded={axis for axis,factor in zip(('r','s'),tap_unroll) if factor==3}
    coords=metadata['final_schedule'][1:-1].split(', ')
    axes={f't{i+1}':v for i,v in enumerate(coords) if v in ('r','s')}
    changed=[0]
    def visit(n,known):
        if isinstance(n,ca.Compound):
            state=dict(known);items=[]
            for child in ir.children(n):
                value=visit(child,state);items.append(value)
                if isinstance(value,ca.Assignment) and isinstance(value.lvalue,ca.ID):
                    v=ir.constant(value.rvalue)
                    if v is not None:state[value.lvalue.name]=v
                if isinstance(value,ca.Compound) and ir.children(value):
                    last=ir.children(value)[-1]
                    if isinstance(last,ca.Assignment) and isinstance(last.lvalue,ca.ID):
                        v=ir.constant(last.rvalue)
                        if v is not None:state[last.lvalue.name]=v
            n.block_items=items;return n
        if not isinstance(n,ca.For):return n
        var,lo,hi,step=ir.loop(n);axis=axes.get(var)
        start=ir.constant(n.init.rvalue) if n.init is not None else known.get(var)
        end=ir.constant(n.cond.right)
        if axis in expanded and start is not None and end is not None:
            values=list(range(start,end+1,step))
            if len(values)<=3:
                changed[0]+=1
                copies=[visit(basegen.substitute(n.stmt,{var:ca.Constant('int',str(v))}),{**known,var:v}) for v in values]
                copies.append(ca.Assignment('=',ca.ID(var),ca.Constant('int',str(start+len(values)*step))))
                return ca.Compound(copies)
        env=dict(known);env.pop(var,None);n.stmt=visit(n.stmt,env);return n
    return visit(copy.deepcopy(tree),{}),changed[0]


HOST=r'''
#include <assert.h>
#include <stdio.h>
#ifndef DI_HOST_VLMAX
#define DI_HOST_VLMAX 7
#endif
static unsigned long long di_ni,di_nw,di_or,di_ow,di_ns,di_nf,di_nz;
static __attribute__((noinline)) void dq_load(float*d,const float*s,size_t n,const float*base,size_t count,unsigned char*seen,int kind) {
  assert(s>=base && s+n<=base+count);
  for(size_t j=0;j<n;j++){if(seen)assert(seen[s-base+j]);d[j]=s[j];}
  if(kind==0)di_ni+=n;else if(kind==1)di_nw+=n;else di_or+=n;
}
static __attribute__((noinline)) void dq_store(float*d,const float*s,size_t n,float*base,size_t count,unsigned char*seen) {
  assert(d>=base && d+n<=base+count);
  for(size_t j=0;j<n;j++){d[j]=s[j];seen[d-base+j]=1;}di_ow+=n;
}
static __attribute__((noinline)) void dq_zero(float*d,size_t n){for(size_t j=0;j<n;j++)d[j]=0;di_nz+=n;}
static __attribute__((noinline)) void dq_fma(float*d,float w,const float*s,size_t n){for(size_t j=0;j<n;j++)d[j]=__builtin_fmaf(w,s[j],d[j]);di_nf+=n;}
static __attribute__((noinline)) void dq_slide(float*d,const float*s,float last,size_t n){for(size_t j=0;j+1<n;j++)d[j]=s[j+1];d[n-1]=last;di_ns++;di_ni++;}
'''


class Emitter(basegen.Emitter):
    def __init__(self,metadata,lmul,mode,host=False):
        super().__init__(metadata['layout'],lmul,host)
        if mode not in TEMP_GROUPS or (mode=='sl' and self.layout=='nhwc') or (mode=='db' and self.layout!='nhwc'):raise ValueError('Inapplicable input mode')
        self.metadata=metadata;self.mode=mode;self.temp_groups=TEMP_GROUPS[mode]
        self.metrics=Counter();self.stack=[];self.scalar_uid=0
        self.fixed_span=None
        self.preserved_tap_vars=set()
        coords=metadata['final_schedule'][1:-1].split(', ')
        # Bare k/r/s as well as2k+r and6k+2r+s are reduction coordinates;
        # numerator constants and scalar gaps do not become live guard inputs.
        self.reduction_vars={f't{i+1}' for i,c in enumerate(coords) if re.search(r'(?:^|[^A-Za-z_])[0-9]*[krs](?:[^A-Za-z_]|$)',c)}
    def load(self,ind,reg,ref):
        self.metrics[ref.array+'_load_statements']+=1
        if self.host:
            kind={'I':0,'W':1,'O':2}[ref.array]
            seen='di_seen' if ref.array=='O' else '0'
            self.e(ind,f'dq_load(di_regs[{reg}], &{ref.text}, vl, (const float*){ref.array}, sizeof({ref.array})/sizeof(float), {seen}, {kind});')
        else:super().load(ind,reg,ref)
    def store(self,ind,reg,ref):
        self.metrics['O_store_statements']+=1
        if self.host:self.e(ind,f'dq_store(&{ref.text}, di_regs[{reg}], vl, (float*)O, sizeof(O)/sizeof(float), di_seen);')
        else:super().store(ind,reg,ref)
    def zero(self,ind,reg):
        self.metrics['zero_statements']+=1
        if self.host:self.e(ind,f'dq_zero(di_regs[{reg}], vl);')
        else:self.e(ind,f'asm volatile("vmv.v.i v{reg}, 0" ::: {self.clobber(reg)});')
    def slide(self,ind,dest,src,ref):
        tail=f'*(&{ref.text} + vl - 1)'
        self.metrics['slide_statements']+=1
        if self.host:
            self.e(ind,f'assert(&{ref.text} + vl <= (float*)I + sizeof(I)/sizeof(float));')
            self.e(ind,f'dq_slide(di_regs[{dest}], di_regs[{src}], {tail}, vl);')
        else:self.e(ind,f'asm volatile("vfslide1down.vf v{dest}, v{src}, %0" :: "f"({tail}) : {self.clobber(dest)});')
    def fmas(self,ind,macs,targets,reg):
        for mac in macs:
            scalar=mac.input if self.layout=='nhwc' else mac.weight
            expression=scalar.text
            if scalar.key in self.scalar_cache:
                expression=self.scalar_cache[scalar.key];self.metrics['scalar_reuses']+=1
            else:
                self.metrics['scalar_load_expressions']+=1
                if self.scalar_remaining[scalar.key]>1 and len(self.scalar_cache)<16:
                    self.scalar_uid+=1;expression=f'dq_scalar_{self.scalar_uid}'
                    self.e(ind,f'float {expression} = {scalar.text};')
                    self.scalar_cache[scalar.key]=expression
                    self.metrics['scalar_cache_peak']=max(self.metrics['scalar_cache_peak'],len(self.scalar_cache))
            out=targets[mac.output.key];self.metrics['fma_statements']+=1
            if self.host:self.e(ind,f'dq_fma(di_regs[{out}], {expression}, di_regs[{reg}], vl);')
            else:self.e(ind,f'asm volatile("vfmacc.vf v{out}, %0, v{reg}" :: "f"({expression}) : {self.clobber(out)});')
            self.scalar_remaining[scalar.key]-=1
            if not self.scalar_remaining[scalar.key]:self.scalar_cache.pop(scalar.key,None)
    def block(self,macs,ind,targets):
        plan=events(macs,self.layout);self.metrics['original_operand_loads']+=len(macs)
        self.metrics['grouped_operands']+=len(plan)
        self.scalar_remaining=Counter((m.input if self.layout=='nhwc' else m.weight).key for m in macs)
        self.scalar_cache={}
        temps=[(len(targets)+j)*self.m for j in range(self.temp_groups)]
        if self.mode=='ld':
            for ref,ms in plan:self.load(ind,temps[0],ref);self.fmas(ind,ms,targets,temps[0])
        elif self.mode=='db':
            if len(plan)%2:self.metrics['odd_weight_stream_blocks']+=1
            self.load(ind,temps[0],plan[0][0])
            for i,(_,ms) in enumerate(plan):
                self.fmas(ind,ms[:1],targets,temps[i%2])
                if i+1<len(plan):
                    self.load(ind,temps[(i+1)%2],plan[i+1][0]);self.metrics['prefetch_statements']+=1
                self.fmas(ind,ms[1:],targets,temps[i%2])
        else:
            rows=runs(plan)
            if any(len(row)>1 for row in rows):
                self.metrics['forward_slide_pipeline_blocks']+=1
                current=0;self.load(ind,temps[current],rows[0][0][0])
                for i,row in enumerate(rows):
                    other=[j for j in range(4) if j!=current]
                    self.fmas(ind,row[0][1][:1],targets,temps[current])
                    registers=[current]
                    for j,(ref,_) in enumerate(row[1:]):
                        self.slide(ind,temps[other[j]],temps[registers[-1]],ref);registers.append(other[j])
                    if i+1<len(rows):
                        self.load(ind,temps[other[2]],rows[i+1][0][0]);self.metrics['prefetch_statements']+=1
                    self.fmas(ind,row[0][1][1:],targets,temps[current])
                    for (_,ms),r in zip(row[1:],registers[1:]):self.fmas(ind,ms,targets,temps[r])
                    current=other[2]
            else:self.cached_slides(plan,ind,targets,temps)
        assert not self.scalar_cache and not any(self.scalar_remaining.values())
    def cached_slides(self,plan,ind,targets,temps):
        """Preserve interleaved reduction order; retain up to4 adjacent streams."""
        cache={}
        def future(ref,start):
            return next((j for j in range(start,len(plan)) if plan[j][0].key==ref.key or shifted(ref,plan[j][0])),len(plan)+1)
        def obtain(i,protect=()):
            ref=plan[i][0]
            for r,v in cache.items():
                if v.key==ref.key:return r
            previous=next((r for r,v in cache.items() if shifted(v,ref)),None)
            choices=[r for r in temps if r not in protect and r!=previous]
            assert choices
            dest=next((r for r in choices if r not in cache),None)
            if dest is None:dest=max(choices,key=lambda r:future(cache[r],i))
            if previous is None:self.load(ind,dest,ref)
            else:self.slide(ind,dest,previous,ref)
            cache[dest]=ref;return dest
        for i,(_,ms) in enumerate(plan):
            r=obtain(i);self.fmas(ind,ms[:1],targets,r)
            if i+1<len(plan):obtain(i+1,(r,));self.metrics['prefetch_statements']+=1
            self.fmas(ind,ms[1:],targets,r)
    def region(self,n,ind,bounds):
        ms=ir.macs(n)
        if not ms:return False
        inside=ir.defined(n);refs=list({m.output.key:m.output for m in ms}.values())
        if any(r.deps & inside for r in refs) or bounds[2] & inside:return False
        count=len(refs);used=(count+self.temp_groups)*self.m
        if used>32:raise ir.NoFit(f'{count} outputs +{self.temp_groups} operands at m{self.m}')
        self.peak=max(self.peak,used);self.regions+=1
        guards=[v for v in self.stack if v in self.reduction_vars]
        first=' && '.join(v+' == 0' for v in guards)
        lo,hi,_=bounds
        self.e(ind,f'for (di_x = {lo}; di_x <= ({hi}); di_x += (long)vl) {{')
        self.e(ind+1,f'size_t di_avl = (size_t)(({hi}) - di_x + 1);')
        if self.host:self.e(ind+1,'vl = di_avl < DI_HOST_VLMAX ? di_avl : DI_HOST_VLMAX;')
        else:self.e(ind+1,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma" : "=r"(vl) : "r"(di_avl));')
        targets={r.key:i*self.m for i,r in enumerate(refs)}
        if first:self.e(ind+1,'if ('+first+') {')
        for ref in refs:self.zero(ind+2 if first else ind+1,targets[ref.key])
        if first:
            self.e(ind+1,'} else {')
            for ref in refs:self.load(ind+2,targets[ref.key],ref)
            self.e(ind+1,'}');self.metrics['partial_regions']+=1
        else:self.metrics['complete_reduction_regions']+=1
        self.node(n,ind+1,targets,bounds)
        for ref in refs:self.store(ind+1,targets[ref.key],ref)
        self.e(ind,'}')
        return True
    def node(self,n,ind,targets,bounds):
        # Only genuinely enclosing loops contribute to the initial-partial test.
        if isinstance(n,ca.For):
            if targets is None and self.region(n,ind,bounds):return
            var,_,_,_=ir.loop(n)
            if var in self.preserved_tap_vars:
                self.e(ind,'#pragma clang loop unroll(disable)')
            self.e(ind,f'for ({ir.code(n.init) if n.init else ""}; {ir.code(n.cond)}; {ir.code(n.next)}) {{')
            self.stack.append(var);self.node(n.stmt,ind+1,targets,bounds);self.stack.pop()
            self.e(ind,'}')
        else:super().node(n,ind,targets,bounds)


_PREPARED_KEY=None
_PREPARED=None


def generate(path,metadata,lmul,factors=None,mode='ld',host=False,tap_unroll=(3,3)):
    global _PREPARED_KEY,_PREPARED
    ir.analysis_cache(False)
    source_hash=hashlib.sha256(path.read_bytes()).hexdigest()
    key=(str(path),source_hash,metadata['layout'],metadata['mode'],metadata['final_schedule'],mode,tuple(sorted(factors.items())) if factors else None,tuple(tap_unroll))
    if key==_PREPARED_KEY:
        prefix,tree,scalar,bounds,axes,tap_changes=_PREPARED
    else:
        prefix,tree,removed=basegen.load(path)
        if factors is not None:tree=basegen.custom_tree(tree,metadata,factors)
        scalar=prefix+ir.code(tree)+'\n}\n'
        tree,bounds,axes=basegen.prepare_simd(tree,metadata['layout'])
        tree=straighten(tree)
        tree,tap_changes=normalize_taps(tree,metadata,mode,tap_unroll)
        tree=straighten(tree,True)
        _PREPARED_KEY=key;_PREPARED=(prefix,tree,scalar,bounds,axes,tap_changes)
    ir.analysis_cache(True)
    emitter=Emitter(metadata,lmul,mode,host)
    if tuple(tap_unroll)!=(3,3):
        retained={a for a,f in zip(('r','s'),tap_unroll) if f==1}
        emitter.preserved_tap_vars={f't{i+1}' for i,a in enumerate(metadata['final_schedule'][1:-1].split(', ')) if a in retained}
    # Only complete, constant axes qualify. Skewed or tiled/vector bounds
    # continue through the generic dynamic strip setup. Host VLMAX=7 is an
    # intentionally non-RVV test value, so host models retain dynamic tails.
    if metadata['layout'] in ('nchw','nhwc') and metadata['mode']=='noskew' and not bounds[2]:
        span=metadata['shape']['Q' if metadata['layout']=='nchw' else 'C']
        if bounds[:2]==('0',str(span-1)) and span>0 and span&(span-1)==0:emitter.fixed_span=span
    emitter.node(tree,1,None,bounds)
    ir.analysis_cache(False)
    assert emitter.regions
    # Zero stores were outside the SCoP. Seeding above replaces that complete
    # initialization nest; keep the global declarations and function signature.
    marker='void dinput(void) {'
    assert marker in prefix
    prefix=prefix[:prefix.index(marker)+len(marker)]+'\n'
    source='// Scheduled dInput RVV; source-per-output MAC order preserved.\n#include <stddef.h>\n'
    if host:source+=HOST
    source+=prefix+'size_t vl; long di_x;\n'
    if host:source+='float di_regs[32][DI_HOST_VLMAX];\nunsigned char di_seen[sizeof(O)/sizeof(float)]={0};\ndi_ni=di_nw=di_or=di_ow=di_ns=di_nf=di_nz=0;\n'
    source+='\n'.join(emitter.lines)+'\n'
    if host:
        source+='for(size_t i=0;i<sizeof(O)/sizeof(float);i++)assert(di_seen[i]);\n'
        source+='printf("QUALITY_TRAFFIC I=%llu W=%llu OREAD=%llu OWRITE=%llu SLIDE=%llu FMA=%llu ZERO=%llu\\n",di_ni,di_nw,di_or,di_ow,di_ns,di_nf,di_nz);\n'
    source+='}\n'
    if emitter.fixed_span is not None and not host:source=hoist_constant_configuration(source,emitter.fixed_span,lmul)
    info=dict(registers_reserved=emitter.peak,retained_output_regions=emitter.regions,mode=mode,temp_groups=emitter.temp_groups,tap_loop_changes=tap_changes,
              metrics=dict(emitter.metrics),simd_bounds=bounds[:2],custom_factors=factors,
              zero_initialization='vmv.v.i in first reduction region; only subsequent regions load partial O',
              arithmetic='Each output retains its exact scalar-source MAC order',
              scalar_cache_limit=16,scalar_cache_bank='separate FP register bank; actual spills audited after compilation',
              source_sha256=source_hash)
    if emitter.fixed_span is not None:info.update(vector_configuration='Once per function; power-of-two full axis; dynamic returned-VL step retained',invariant_vl=True)
    if tuple(tap_unroll)!=(3,3):info['tap_unroll']=dict(zip(('r','s'),tap_unroll))
    return source,scalar,info
