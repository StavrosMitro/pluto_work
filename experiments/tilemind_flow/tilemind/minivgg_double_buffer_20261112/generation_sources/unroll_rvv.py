"""New lowering of real Pluto tiles, based on the project's older RVV emitters.

Output regions follow dinput/custom_rvv.py and rvv_schedule.py; double-buffer
ordering follows fc/unroll.py. Reduction regions follow dweights/rvv_lower.py:
immutable zero seed, tu tails, restore initialized span, one horizontal sum.
Only the small conservative AST helpers in input_stationary are imported.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import copy
import json
import math
import re
import sys
from functools import lru_cache
from pathlib import Path

ROOT = _ws.resource(_workspace_root)
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')))
sys.path.insert(0,str(_ws.resource(_workspace_root / 'tools/tilemind')))
import ir
from kernel import parse_c, require
from pycparser import c_ast as ca


def substitute(node,values):
    """The old pool_emit single-pass clone, with nonrecursive ID replacement."""
    if node is None:return None
    if isinstance(node,ca.ID) and node.name in values:return substitute(values[node.name],{})
    out=type(node).__new__(type(node))
    for field in node.__slots__:
        if field=='__weakref__':continue
        value=getattr(node,field)
        if isinstance(value,ca.Node):value=substitute(value,values)
        elif isinstance(value,list):value=[substitute(v,values) if isinstance(v,ca.Node) else v for v in value]
        setattr(out,field,value)
    return out


def clone(node):return substitute(node,{})


def jam(nodes):
    first=nodes[0]
    if all(isinstance(n,ca.Compound) for n in nodes):
        require(len({len(ir.children(n)) for n in nodes})==1,'Different output skeletons')
        return ca.Compound([child for group in zip(*(ir.children(n) for n in nodes))
                            for child in ir.children(jam(list(group)))])
    if all(isinstance(n,ca.For) for n in nodes):
        require(len({(ir.code(n.init),ir.code(n.cond),ir.code(n.next)) for n in nodes})==1,
                'Unroll-dependent loop bounds')
        out=clone(first);out.stmt=jam([n.stmt for n in nodes]);return out
    if all(ir.mac(n) is not None for n in nodes):return ca.Compound(nodes)
    require(all(ir.code(n)==ir.code(first) for n in nodes),'Unhandled output-copy skeleton')
    return clone(first)


def unroll(tree,variable,factor,output):
    if factor==1:return tree
    def visit(node):
        if isinstance(node,ca.Compound):node.block_items=[visit(x) for x in ir.children(node)]
        elif isinstance(node,ca.For):
            if ir.loop(node)[0]!=variable:
                node.stmt=visit(node.stmt);return node
            require(node.init is not None,'Cannot unroll an existing cleanup loop')
            copies=[substitute(node.stmt,{variable:ca.BinaryOp('+',ca.ID(variable),ca.Constant('int',str(i)))})
                    if i else clone(node.stmt) for i in range(factor)]
            main=clone(node)
            main.cond.right=ca.BinaryOp('-',main.cond.right,ca.Constant('int',str(factor-1)))
            main.next=ca.Assignment('+=',ca.ID(variable),ca.Constant('int',str(factor)))
            main.stmt=jam(copies) if output else ca.Compound(copies)
            if trip(node) is not None and trip(node)%factor==0:return main
            tail=clone(node);tail.init=None
            return ca.Compound([main,tail])
        return node
    return visit(clone(tree))


def all_loops(node):
    return ([node] if isinstance(node,ca.For) else [])+[n for _,child in node.children() for n in all_loops(child)]


def trip(loop):
    a=ir.poly(loop.init.rvalue);b=ir.poly(loop.cond.right)
    if a is None or b is None:return None
    delta=dict(b)
    for k,v in a.items():delta[k]=delta.get(k,0)-v
    return delta.get('',0)+1 if not any(v for k,v in delta.items() if k) else None


def load(path,model,case):
    ast=parse_c(path.read_text())
    fn=next(x for x in ast.ext if isinstance(x,ca.FuncDef) and x.decl.name=='kernel')
    tree=ir.prune(fn.body)
    log=_ws.resource(path.with_name('pluto.log')).read_text()
    schedule=re.findall(r'^T\(S1\): \((.*)\)$',log,re.M)[-1].split(', ')
    old=model['generated_to_original'];mapping={};point={}
    for i,coord in enumerate(schedule,1):
        match=re.fullmatch(r'(\w+)(?:(/\d+)|(//1))?',coord)
        if match and match[1] in old:
            mapping['t'+str(i)]=old[match[1]]
            if match[2] is None and match[3] is None:point[old[match[1]]]='t'+str(i)
    require(case['vector_axis'] in point,'Selected vector coordinate disappeared')
    vector=point[case['vector_axis']]
    require(old[model['vector_axis']]==case['vector_axis'],'Pluto chose a different vector axis')
    return tree,mapping,point,vector


def remove_vector(tree,vector):
    bounds=[]
    def visit(node,env):
        if isinstance(node,ca.Compound):
            result=[]
            for child in ir.children(node):
                if isinstance(child,ca.Decl):continue
                if isinstance(child,ca.Assignment) and isinstance(child.lvalue,ca.ID) and child.lvalue.name in ('lbv','ubv'):
                    env[child.lvalue.name]=substitute(child.rvalue,env);continue
                result.append(visit(child,dict(env)))
            return ca.Compound(result)
        if isinstance(node,ca.For):
            if ir.loop(node)[0]==vector:
                lo=substitute(node.init.rvalue,env);hi=substitute(node.cond.right,env)
                bounds.append((ir.code(lo),ir.code(hi),ir.dependencies(lo)|ir.dependencies(hi)))
                return substitute(visit(node.stmt,dict(env)),{vector:ca.ID('v_origin')})
            node.stmt=visit(node.stmt,dict(env))
        return node
    tree=visit(clone(tree),{})
    require(bounds and len({(a,b) for a,b,_ in bounds})==1,'Expected common SIMD bounds')
    return tree,bounds[0]


class VectorLoop(ca.Compound):
    """Retains the reduction SIMD loop without hiding its MACs from analysis."""


def ref_node(ref,offset=0):
    node=ca.ID(ref.array)
    repl=ca.ID('v_origin') if not offset else ca.BinaryOp('+',ca.ID('v_origin'),ca.Constant('int',str(offset)))
    for dim in ref.dims:node=ca.ArrayRef(node,substitute(dim,{'v_origin':repl}))
    return node


def shifted(left,right):
    if left.array!=right.array or len(left.dims)!=len(right.dims):return False
    if any(ir.poly(a)!=ir.poly(b) for a,b in zip(left.dims[:-1],right.dims[:-1])):return False
    a,b=ir.poly(left.dims[-1]),ir.poly(right.dims[-1])
    if a is None or b is None:return False
    return b.get('',0)-a.get('',0)==1 and all(a.get(k,0)==b.get(k,0) for k in a.keys()|b.keys() if k)


def address_order(ref):
    # Keep zero offsets explicit in the ordering key. Adding a SIMD-strip
    # offset must not turn a 2-tap run into a 3-tap run after buffer allocation.
    return tuple((tuple(sorted((k,v) for k,v in ir.poly(d).items() if k)),ir.poly(d).get('',0))
                 for d in ref.dims)


def expanded(macs,offset):
    return [ir.mac(ca.Assignment('+=',ref_node(m.output,offset),
                    ca.BinaryOp('*',ref_node(m.input,offset),ref_node(m.weight,offset)))) for m in macs]


class Emitter:
    def __init__(self,case,mapping,lmul,vlen,mode,strips,host=False):
        self.case=case;self.mapping=mapping;self.m=lmul;self.host=host
        self.mode=mode;self.strips=strips;self.step=vlen*lmul//32
        self.span=case['ranges'][case['vector_axis']];self.init=min(self.span,self.step)
        self.fixed=self.span%self.step==0 or self.span<self.step
        self.reduction=case['vector_kind']=='reduction'
        self.lines=[];self.stack=[];self.regions=0;self.peak=0;self.widths=[]
        self.red_phase=None;self.strand_base=0
        self.metrics=dict(vector_setup_sites=0,operand_load_sites=0,output_load_sites=0,
                          output_store_sites=0,early_load_sites=0,slide_sites=0,horizontal_reductions=0)
    def e(self,i,text):self.lines.append('  '*i+text)
    def asm(self,i,text,output='',inputs='',writes=(),memory=False):
        clobbers=[f'"v{r}"' for s in writes for r in range(s,s+self.m)]
        if memory:clobbers.append('"memory"')
        self.e(i,'asm volatile("'+text+'" : '+output+' : '+inputs+' : '+', '.join(clobbers)+');')
    def setvl(self,i,width):
        self.metrics['vector_setup_sites']+=1
        if self.host:self.e(i,f'vl={width};')
        else:self.asm(i,f'vsetvli %0, %1, e32, m{self.m}, '+('tu' if self.reduction else 'ta')+', ma',
                      '"=r"(vl)',f'"r"((size_t)({width}))',memory=True)
    def strand_vl(self,i,j):
        require(len(set(self.widths))==1,'Mixed VL must be outside the unrolled body')
    def load(self,i,reg,ref,kind='operand'):
        self.metrics['output_load_sites' if kind=='output' else 'operand_load_sites']+=1
        if self.host:self.e(i,f'for(size_t z=0;z<vl;z++) vr[{reg}][z]=(&{ref})[z];')
        else:self.asm(i,f'vle32.v v{reg}, (%0)',inputs=f'"r"(&{ref})',writes=(reg,),memory=True)
    def zero(self,i,reg,bias=None):
        if self.host:self.e(i,f'for(size_t z=0;z<vl;z++) vr[{reg}][z]={bias or "0.0f"};')
        else:self.asm(i,f'vfmv.v.f v{reg}, %0' if bias else f'vmv.v.i v{reg}, 0',
                      inputs=f'"f"({bias})' if bias else '',writes=(reg,))
    def store(self,i,reg,ref):
        self.metrics['output_store_sites']+=1
        if self.host:self.e(i,f'for(size_t z=0;z<vl;z++) (&{ref})[z]=vr[{reg}][z];')
        else:self.asm(i,f'vse32.v v{reg}, (%0)',inputs=f'"r"(&{ref})',memory=True)
    def fma(self,i,reg,vec,scalar):
        if self.host:self.e(i,f'for(size_t z=0;z<vl;z++) vr[{reg}][z]=__builtin_fmaf({scalar},vr[{vec}][z],vr[{reg}][z]);')
        else:self.asm(i,f'vfmacc.vf v{reg}, %0, v{vec}',inputs=f'"f"({scalar})',writes=(reg,))
    def slide(self,i,dest,src,ref):
        self.metrics['slide_sites']+=1;tail=f'*(&{ref.text}+vl-1)'
        if self.host:
            if dest==src:self.e(i,f'for(size_t z=0;z+1<vl;z++) vr[{dest}][z]=vr[{src}][z+1]; vr[{dest}][vl-1]={tail};')
            else:self.e(i,f'for(size_t z=0;z+1<vl;z++) vr[{dest}][z]=vr[{src}][z+1]; vr[{dest}][vl-1]={tail};')
        else:self.asm(i,f'vfslide1down.vf v{dest}, v{src}, %0',inputs=f'"f"({tail})',writes=(dest,))
    def events(self,macs):
        events=[]
        for m in macs:
            vector=m.input if m.input.coefficient('v_origin',-1)==1 else m.weight
            scalar=m.weight if vector is m.input else m.input
            require(vector.coefficient('v_origin',-1)==1 and 'v_origin' not in scalar.deps,'Unsupported SIMD address')
            if events and events[-1][0].key==vector.key:events[-1][1].append((m,scalar))
            else:events.append((vector,[(m,scalar)]))
        return events
    def block(self,macs,i,targets,temps,gtemps):
        for j,width in enumerate(self.widths):
            self.strand_vl(i,j)
            batch=expanded(macs,j*self.step)
            if self.reduction:
                self.reduction_block(batch,i,targets,temps,gtemps,j+self.strand_base);continue
            plan=self.events(batch)
            def fmas(items,r):
                for m,s in items:self.fma(i,targets[m.output.key],r,s.text)
            if self.mode=='ld':
                for ref,items in plan:self.load(i,temps[0],ref.text);fmas(items,temps[0])
            elif self.mode=='sp':
                self.stream_slides(i,plan,temps,fmas)
            elif self.mode=='sc':
                previous=None
                for ref,items in plan:
                    if previous is not None and shifted(previous,ref):
                        self.slide(i,temps[0],temps[0],ref)
                    elif previous is None or previous.key!=ref.key:
                        self.load(i,temps[0],ref.text)
                    previous=ref;fmas(items,temps[0])
            elif self.mode=='db':
                self.load(i,temps[0],plan[0][0].text)
                for k,(_,items) in enumerate(plan):
                    r=temps[k%2];fmas(items[:1],r)
                    if k+1<len(plan):self.load(i,temps[(k+1)%2],plan[k+1][0].text);self.metrics['early_load_sites']+=1
                    fmas(items[1:],r)
            else:
                # The old dInput cached-slides order: MAC before the next load.
                cache={}
                def future(ref,start):
                    return next((k for k in range(start,len(plan)) if plan[k][0].key==ref.key or shifted(ref,plan[k][0])),len(plan)+1)
                def obtain(k,protect=()):
                    ref=plan[k][0]
                    for r,v in cache.items():
                        if v.key==ref.key:return r
                    prev=next((r for r,v in cache.items() if shifted(v,ref)),None)
                    choices=[r for r in temps if r not in protect and r!=prev]
                    dest=next((r for r in choices if r not in cache),None)
                    if dest is None:dest=max(choices,key=lambda r:future(cache[r],k))
                    if prev is None:self.load(i,dest,ref.text)
                    else:self.slide(i,dest,prev,ref)
                    cache[dest]=ref;return dest
                for k,(_,items) in enumerate(plan):
                    r=obtain(k);fmas(items[:1],r)
                    if k+1<len(plan):obtain(k+1,(r,));self.metrics['early_load_sites']+=1
                    fmas(items[1:],r)
    def stream_slides(self,i,plan,temps,fmas):
        """Two input streams: consume/slide current, preload the next row.

        Only one base vector per horizontal run is loaded. The current run
        slides in place, preserving the second buffer for the next base.
        """
        rows=[]
        for event in plan:
            if rows and shifted(rows[-1][-1][0],event[0]):rows[-1].append(event)
            else:rows.append([event])
        current=0;self.load(i,temps[current],rows[0][0][0].text)
        for k,row in enumerate(rows):
            other=1-current
            fmas(row[0][1][:1],temps[current])
            if k+1<len(rows):
                self.load(i,temps[other],rows[k+1][0][0].text)
                self.metrics['early_load_sites']+=1
            fmas(row[0][1][1:],temps[current])
            for ref,items in row[1:]:
                self.slide(i,temps[current],temps[current],ref)
                fmas(items,temps[current])
            current=other
    def reduction_block(self,macs,i,targets,temps,gtemps,j):
        # Independent output copies can be grouped in address order, as in old dW.
        gs={m.weight.key:m.weight for m in macs}
        regs=gtemps[j]
        if self.mode=='sp':
            channels=list(dict.fromkeys(ir.code(ref.dims[1]) for ref in gs.values()))
            require(len(channels)==len(regs),'Unexpected number of live dY channels')
            channel_regs=dict(zip(channels,regs))
            gmap={key:channel_regs[ir.code(ref.dims[1])] for key,ref in gs.items()}
        else:
            require(len(gs)==len(regs),'Unexpected number of distinct dY vectors')
            gmap=dict(zip(gs,regs))
        loaded={}
        events={}
        for m in macs:events.setdefault(m.input.key,(m.input,[]))[1].append(m)
        plan=sorted(events.values(),key=lambda e:address_order(e[0]))
        def fmas(items,r):
            for m in items:
                reg=targets[(m.output.key,j)];g=gmap[m.weight.key]
                if loaded.get(g)!=m.weight.key:
                    self.load(i,g,m.weight.text);loaded[g]=m.weight.key
                if self.host:self.e(i,f'for(size_t z=0;z<vl;z++) vr[{reg}][z]=__builtin_fmaf(vr[{r}][z],vr[{g}][z],vr[{reg}][z]);')
                else:self.asm(i,f'vfmacc.vv v{reg}, v{r}, v{g}',writes=(reg,))
        if self.mode=='sp':
            self.stream_slides(i,[(ref,items) for ref,items in plan],temps,fmas)
        elif len(temps)>1:
            rows=[]
            for event in plan:
                if rows and len(rows[-1])<3 and shifted(rows[-1][-1][0],event[0]):rows[-1].append(event)
                else:rows.append([event])
            current=0;self.load(i,temps[current],rows[0][0][0].text)
            for k,row in enumerate(rows):
                other=[x for x in range(len(temps)) if x!=current];regs=[current]
                fmas(row[0][1][:1],temps[current])
                for x,(ref,_) in enumerate(row[1:]):self.slide(i,temps[other[x]],temps[regs[-1]],ref);regs.append(other[x])
                if k+1<len(rows):self.load(i,temps[other[-1]],rows[k+1][0][0].text);self.metrics['early_load_sites']+=1
                fmas(row[0][1][1:],temps[current])
                for (_,items),r in zip(row[1:],regs[1:]):fmas(items,temps[r])
                current=other[-1]
        else:
            previous=None
            for ref,items in plan:
                if self.mode=='sl' and previous is not None and shifted(previous,ref):self.slide(i,temps[0],temps[0],ref)
                else:self.load(i,temps[0],ref.text)
                previous=ref;fmas(items,temps[0])
    def strips_loop(self,i,body):
        s=self.strips;count,tail=divmod(self.span,self.step);groups,rest=divmod(count,s)
        self.strand_base=0
        if self.red_phase!='tail' and count:
            if not self.fixed and not self.reduction:self.setvl(i,self.step)
            if groups:
                self.e(i,f'for(v_origin=0;v_origin<={(groups-1)*s*self.step};v_origin+={s*self.step}) {{')
                self.widths=[self.step]*s;body(i+1,self.widths);self.e(i,'}')
            if rest:
                self.e(i,f'v_origin={groups*s*self.step};');self.e(i,'{')
                self.widths=[self.step]*rest;body(i+1,self.widths);self.e(i,'}')
        if self.red_phase!='full' and tail:
            self.e(i,f'v_origin={count*self.step};');self.e(i,'{')
            if not self.fixed and not self.reduction:self.setvl(i+1,tail)
            self.strand_base=rest if self.reduction else 0
            self.widths=[tail];body(i+1,self.widths);self.e(i,'}')
        self.strand_base=0
    def region(self,node,i,bounds):
        macs=ir.macs(node)
        if not macs:return False
        base=list({m.output.key:m.output for m in macs}.values());inside=ir.defined(node)
        if any(ref.deps & inside for ref in base) or bounds[2] & inside:return False
        self.regions+=1
        guards=[v for v in self.stack if self.mapping.get(v) in self.case['reduction_axes']]
        first=' && '.join(v+' == 0' for v in guards)
        if self.reduction:
            seed_groups=0 if self.mode=='sp' else 1
            targets={(ref.key,j):(seed_groups+j*len(base)+k)*self.m for j in range(self.strips) for k,ref in enumerate(base)}
            gcount=len({ir.code(m.weight.dims[1]) for m in macs}) if self.mode=='sp' else len({m.weight.key for m in macs})
            start=seed_groups+len(targets)
            gtemps=[[self.m*(start+k) for k in range(gcount)] for j in range(self.strips)]
            inputs=sorted({m.input.key:m.input for m in macs}.values(),key=address_order)
            runs=[]
            for ref in inputs:
                if runs and len(runs[-1])<3 and shifted(runs[-1][-1],ref):runs[-1].append(ref)
                else:runs.append([ref])
            forward=max(map(len,runs))+1
            nt=2 if self.mode=='sp' else forward if self.mode=='sl' and len(runs)>1 and (start+gcount+forward)*self.m<=32 else 1
            temps=[self.m*(start+gcount+k) for k in range(nt)]
            used=start+gcount+nt
            require(used*self.m<=32,'Reduction register block exceeds VRF')
            self.peak=max(self.peak,used*self.m)
            # Entry and every previous region leave VL at init. Seed all lanes.
            for reg in targets.values():self.zero(i,reg)
            if self.span>=self.step:
                self.red_phase='full'
                self.node(node,i,targets,bounds,temps,gtemps)
            if self.span%self.step:
                if not self.fixed:self.setvl(i,self.span%self.step)
                self.red_phase='tail'
                self.node(node,i,targets,bounds,temps,gtemps)
            self.red_phase=None
            if not self.fixed:self.setvl(i,self.init)
            seed=0
            if self.mode=='sp':
                # Input operands are dead now. Reuse one group as immutable
                # scalar zero seed, and the other as reduction destination.
                seed=temps[0]
                if self.host:self.e(i,f'vr[{seed}][0]=0.0f;')
                else:self.asm(i,f'vmv.s.x v{seed}, zero',writes=(seed,))
            for k,ref in enumerate(base):
                self.e(i,f'float sum_{k}=0.0f;')
                for j in range(self.strips):
                    reg=targets[(ref.key,j)];dest=temps[1] if self.mode=='sp' else temps[0];self.metrics['horizontal_reductions']+=1
                    self.e(i,f'float reduced_{k}_{j};')
                    if self.host:self.e(i,f'reduced_{k}_{j}=0; for(size_t z=0;z<{self.init};z++) reduced_{k}_{j}+=vr[{reg}][z];')
                    else:self.asm(i,f'vfredusum.vs v{dest}, v{reg}, v{seed}\\n\\tvfmv.f.s %0, v{dest}',
                                  output=f'"=f"(reduced_{k}_{j})',writes=(dest,))
                    self.e(i,f'sum_{k}+=reduced_{k}_{j};')
                value=f'({first}) ? sum_{k} : {ref.text}+sum_{k}' if first else f'sum_{k}'
                self.e(i,f'{ref.text}={value};')
            return True
        def body(depth,widths):
            refs=[[ir.reference(ref_node(ref,j*self.step)) for ref in base] for j in range(len(widths))]
            targets={ref.key:(j*len(base)+k)*self.m for j,row in enumerate(refs) for k,ref in enumerate(row)}
            ntemp={'ld':1,'sc':1,'sl':4,'db':2,'sp':2}[self.mode]
            temps=[(len(targets)+k)*self.m for k in range(ntemp)]
            require((len(targets)+ntemp)*self.m<=32,'Output register block exceeds VRF')
            self.peak=max(self.peak,(len(targets)+ntemp)*self.m)
            if first:self.e(depth,f'if({first}) {{')
            indent=depth+int(bool(first))
            for j,row in enumerate(refs):
                self.strand_vl(indent,j)
                for k,ref in enumerate(row):
                    reg=targets[ref.key]
                    if self.case['operation']=='fwd' and self.case['layout']=='nhwc':
                        seed=targets[row[0].key]
                        if not k:self.load(indent,reg,f'bias[v_origin+{j*self.step}]')
                        elif self.host:self.e(indent,f'for(size_t z=0;z<vl;z++) vr[{reg}][z]=vr[{seed}][z];')
                        else:self.asm(indent,f'vmv.v.v v{reg}, v{seed}',writes=(reg,))
                    else:self.zero(indent,reg,'bias['+ir.code(ref.dims[1])+']' if self.case['operation']=='fwd' else None)
            if first:
                self.e(depth,'} else {')
                for j,row in enumerate(refs):
                    self.strand_vl(depth+1,j)
                    for ref in row:self.load(depth+1,targets[ref.key],ref.text,'output')
                self.e(depth,'}')
            self.node(node,depth,targets,bounds,temps,None)
            for j,row in enumerate(refs):
                self.strand_vl(depth,j)
                for ref in row:self.store(depth,targets[ref.key],ref.text)
        self.strips_loop(i,body)
        return True
    def node(self,node,i,targets,bounds,temps=None,gtemps=None):
        if targets is None and not isinstance(node,(ca.Decl,ca.Assignment)) and self.region(node,i,bounds):return
        if isinstance(node,VectorLoop):
            self.strips_loop(i,lambda depth,widths:self.node(ca.Compound(node.block_items),depth,targets,bounds,temps,gtemps))
        elif isinstance(node,ca.Compound):
            batch=[]
            for child in ir.children(node):
                mac=ir.mac(child)
                if mac:batch.append(mac);continue
                if batch:self.block(batch,i,targets,temps,gtemps);batch=[]
                self.node(child,i,targets,bounds,temps,gtemps)
            if batch:self.block(batch,i,targets,temps,gtemps)
        elif isinstance(node,ca.For):
            var,_,_,_=ir.loop(node)
            self.e(i,f'for({ir.code(node.init) if node.init else ""};{ir.code(node.cond)};{ir.code(node.next)}) {{')
            self.stack.append(var);self.node(node.stmt,i+1,targets,bounds,temps,gtemps);self.stack.pop();self.e(i,'}')
        elif ir.mac(node):self.block([ir.mac(node)],i,targets,temps,gtemps)
        elif isinstance(node,ca.Assignment):self.e(i,ir.code(node)+';')
        elif not isinstance(node,(ca.Pragma,ca.EmptyStatement,ca.Decl)):raise ValueError(type(node).__name__)


def flatten(node):
    if isinstance(node,ca.Compound):
        children=[flatten(x) for x in ir.children(node)]
        node.block_items=[part for child in children for part in (ir.children(child) if type(child) is ca.Compound else [child])]
    elif isinstance(node,ca.For):node.stmt=flatten(node.stmt)
    return node


def expose(tree,variables):
    def visit(n):
        if isinstance(n,ca.Compound):n.block_items=[visit(x) for x in ir.children(n)]
        elif isinstance(n,ca.For):
            var,_,_,step=ir.loop(n)
            if var in variables:
                lo=ir.constant(n.init.rvalue);hi=ir.constant(n.cond.right)
                require(lo is not None and hi is not None and hi-lo==2,'Expected full three-tap point loop')
                return ca.Compound([visit(substitute(n.stmt,{var:ca.Constant('int',str(x))})) for x in range(lo,hi+1)])
            n.stmt=visit(n.stmt)
        return n
    return visit(tree)


@lru_cache(maxsize=24)
def prepared(path,model_text,case_text,factors_text,stream_pipeline=False):
    model=json.loads(model_text);case=json.loads(case_text);factors=json.loads(factors_text)
    tree,mapping,point,vector=load(_ws.resource(Path(path)),model,case)
    for axis,u in factors.items():
        if axis!='v' and u>1:tree=unroll(tree,point[axis],u,True)
    taps={}
    if case['operation']!='dweights':
        taps={'r':3,'s':3};tree=expose(tree,{point[a] for a in taps})
    pipeline={}
    if case['layout']=='nhwc':
        # Two exposed iterations make both DB operand groups live. This is a
        # fixed access-schedule transformation, not an independent reduction sweep.
        axis=case['reduction_axes'][-1]
        pipeline={axis:2};tree=unroll(tree,point[axis],2,False)
    elif stream_pipeline and case['vector_kind']=='reduction':
        # Expose two reduction iterations into the SAME vector-loop body.
        # This creates a next stream even with just one output accumulator.
        axis=next(a for a in reversed(case['reduction_axes']) if a!=case['vector_axis'])
        pipeline={axis:2};tree=unroll(tree,point[axis],2,True)
    if case['vector_kind']=='reduction':
        bounds=[]
        def replace(n):
            if isinstance(n,ca.Compound):n.block_items=[replace(x) for x in ir.children(n) if not isinstance(x,ca.Decl)]
            elif isinstance(n,ca.For):
                if ir.loop(n)[0]==vector:
                    lo=ir.code(n.init.rvalue);hi=ir.code(n.cond.right)
                    bounds.append((lo,hi,ir.dependencies(n.init.rvalue)|ir.dependencies(n.cond.right)))
                    return VectorLoop(ir.children(substitute(n.stmt,{vector:ca.ID('v_origin')})))
                n.stmt=replace(n.stmt)
            return n
        tree=replace(tree);require(bounds and len({(a,b) for a,b,_ in bounds})==1,'Different SIMD bounds');bounds=bounds[0]
    else:tree,bounds=remove_vector(tree,vector)
    require(not bounds[2] and int(bounds[0])==0 and int(bounds[1])+1==case['ranges'][case['vector_axis']], 'Unsupported vector tile bounds')
    return flatten(tree),mapping,bounds,taps,pipeline


def dimensions(path,model,case,vlen,lmul):
    tree,_,point,vector=load(path,model,case)
    out=ir.macs(tree)[0].output
    dims={}
    for axis,var in point.items():
        if var==vector or var not in out.deps:continue
        loop=next(x for x in all_loops(tree) if ir.loop(x)[0]==var)
        length=trip(loop);require(length is not None and length>0,'Nonconstant output point extent: '+axis)
        dims[axis]=length
    dims['v']=(case['ranges'][case['vector_axis']]+vlen*lmul//32-1)//(vlen*lmul//32)
    return dims


def generate(path,model,case,vlen,lmul,factors,mode,host=False):
    tree,mapping,bounds,taps,pipeline=prepared(str(path),json.dumps(model),json.dumps(case),json.dumps(factors,sort_keys=True),mode=='sp')
    ir.analysis_cache(True)
    emitter=Emitter(case,mapping,lmul,vlen,mode,factors['v'],host)
    emitter.node(tree,1,None,bounds)
    require(emitter.regions>0,'No retained accumulator region')
    decls=['extern float '+name+''.join(f'[{n}]' for n in shape)+';' for name,shape in case['arrays'].items()]
    names=sorted(set(re.findall(r'\bt\d+\b',path.read_text())),key=lambda s:int(s[1:]))
    header=['#include <stddef.h>','#define min(a,b) ((a)<(b)?(a):(b))','#define max(a,b) ((a)>(b)?(a):(b))',*decls,
            'void kernel(void) {','  int '+','.join(names)+';','  long v_origin; size_t vl;']
    if host:header += [f'  float vr[32][{vlen*lmul//32}];']
    setup=[];old=emitter.lines;emitter.lines=setup
    if emitter.fixed or emitter.reduction:emitter.setvl(1,emitter.init)
    if emitter.reduction and not host and mode!='sp':emitter.asm(1,'vmv.s.x v0, zero',writes=(0,))
    source='\n'.join(header+setup+old+['}'])+'\n'
    info=dict(lmul=lmul,vlen=vlen,factors=factors,tap_unroll=taps,pipeline_unroll=pipeline,strip_unroll=factors['v'],mode=mode,
              registers_reserved=emitter.peak,regions=emitter.regions,vector_kind=case['vector_kind'],
              simd_bounds=list(bounds[:2]),invariant_configuration=emitter.fixed,metrics=emitter.metrics,
              double_buffered=mode in ('sp','db'),seed_reuses_dead_input=emitter.reduction and mode=='sp',
              partial_sums='Bias/zero for first reduction tile; retain VRF within region, memory partials between tiles')
    ir.analysis_cache(False)
    return source,info
