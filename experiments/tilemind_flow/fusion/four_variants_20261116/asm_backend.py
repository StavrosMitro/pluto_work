"""RVV assembly backend. Host models are separate validation artifacts.

The scalar Pluto control flow stays C. All vector operations are extended
assembly with physical registers, full LMUL clobbers and memory barriers.
"""
import copy
import re
import sys
from pathlib import Path
from collections import Counter

import sympy as sp
from pycparser import c_ast as ca
import run
import vectorize as v

SUITE=run.ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'
sys.path.insert(0,str(SUITE))
import unroll_rvv as old
import ir

def args(text):
    parts=[];start=0;depth=0
    for i,ch in enumerate(text):
        if ch in '([':depth+=1
        elif ch in ')]':depth-=1
        elif ch==',' and depth==0:parts.append(text[start:i].strip());start=i+1
    parts.append(text[start:].strip());return parts

def assembly(ins,outputs='',inputs='',writes=(),memory=True,lmul=1):
    clobbers=sorted({r for start,width in writes for r in range(start,start+width)})
    names=['"v'+str(r)+'"' for r in clobbers]+(['"memory"'] if memory else [])
    return 'asm volatile("'+ins+'" : '+outputs+' : '+inputs+' : '+', '.join(names)+');'

def setvl(name,avl,lmul=1):
    return 'size_t '+name+'; '+assembly('vsetvli %0, %1, e32, m'+str(lmul)+', ta, ma',
        '"=r"('+name+')','"r"((size_t)('+avl+'))')

class PacketAssembly:
    def __init__(self,lines,lmul=1):
        self.m=lmul;self.ops=[];self.reg={};self.busy={0};self.peak=1;self.lines=[]
        for line in lines:
            match=re.fullmatch(r'(fv|iv|mv) (rv_v\d+)=(\w+)\((.*)\);',line)
            if match:
                typ,name,fn,parameters=match.groups();self.ops.append((name,typ,fn,args(parameters)[:-1]));continue
            match=re.fullmatch(r'([fi]_store)\((.*)\);',line)
            if match:self.ops.append((None,None,match[1],args(match[2])[:-1]));continue
            match=re.fullmatch(r'(.+)=f_red\((.*)\);',line)
            if match:self.ops.append((None,None,'f_red',[match[1]]+args(match[2])[:-1]));continue
            raise ValueError('Unknown vector IR: '+line)
        self.last={}
        for i,(_,_,_,aa) in enumerate(self.ops):
            for a in aa:
                if re.fullmatch(r'rv_v\d+',a):self.last[a]=i
    def allocate(self,typ):
        width=1 if typ=='mv' else self.m
        starts=range(31,-1,-1) if typ=='mv' else range(0,33-width,self.m)
        for r in starts:
            if not self.busy.intersection(range(r,r+width)):
                self.busy.update(range(r,r+width));self.peak=max(self.peak,len(self.busy));return r,width
        raise v.Unsupported('Assembly packet exceeds 32 registers')
    def emit(self):
        for i,(name,typ,fn,aa) in enumerate(self.ops):
            dest=self.allocate(typ) if name else None
            if name:self.reg[name]=dest
            rr=lambda x:'v'+str(self.reg[x][0])
            d='v'+str(dest[0]) if dest else None
            writes=[dest] if dest else [];inputs='';outputs=''
            if fn in ('f_splat','i_splat'):
                ins=('vfmv.v.f' if fn=='f_splat' else 'vmv.v.x')+' '+d+', %0'
                inputs=('"f"' if fn=='f_splat' else '"r"')+'('+aa[0]+')'
            elif fn in ('f_load','i_load'):
                stride=int(aa[1]);ins=('vle32.v '+d+', (%0)' if stride==4 else 'vlse32.v '+d+', (%0), %1')
                inputs='"r"('+aa[0]+')'+(', "r"((ptrdiff_t)('+aa[1]+'))' if stride!=4 else '')
            elif fn in ('f_store','i_store'):
                stride=int(aa[1]);ins=('vse32.v '+rr(aa[2])+', (%0)' if stride==4 else 'vsse32.v '+rr(aa[2])+', (%0), %1')
                inputs='"r"('+aa[0]+')'+(', "r"((ptrdiff_t)('+aa[1]+'))' if stride!=4 else '')
            elif fn in ('f_add','f_sub','f_mul','f_div'):
                ins={'f_add':'vfadd','f_sub':'vfsub','f_mul':'vfmul','f_div':'vfdiv'}[fn]+'.vv '+d+', '+rr(aa[0])+', '+rr(aa[1])
            elif fn in ('f_lt','f_le','f_gt','f_ge','f_eq','f_ne'):
                a,b=aa
                if fn in ('f_gt','f_ge'):a,b=b,a
                ins={'f_lt':'vmflt','f_le':'vmfle','f_gt':'vmflt','f_ge':'vmfle','f_eq':'vmfeq','f_ne':'vmfne'}[fn]+'.vv '+d+', '+rr(a)+', '+rr(b)
            elif fn in ('m_and','m_or'):
                ins=('vmand' if fn=='m_and' else 'vmor')+'.mm '+d+', '+rr(aa[0])+', '+rr(aa[1])
            elif fn in ('f_sel','i_sel'):
                ins='vmmv.m v0, '+rr(aa[2])+'\\n\\tvmerge.vvm '+d+', '+rr(aa[0])+', '+rr(aa[1])+', v0';writes.append((0,1))
            elif fn=='f_red':
                temp=self.allocate('fv');seed='v'+str(temp[0]);writes.append(temp)
                target,data,initial=aa
                ins='vfmv.s.f '+seed+', %0\\n\\tvfredosum.vs '+seed+', '+rr(data)+', '+seed+'\\n\\tvfmv.f.s %0, '+seed
                outputs='"+f"('+target+')';self.busy.difference_update(range(temp[0],temp[0]+temp[1]))
            else:raise ValueError(fn)
            self.lines.append(assembly(ins,outputs,inputs,writes))
            for key,(r,width) in list(self.reg.items()):
                if self.last.get(key,-1)<=i:
                    self.busy.difference_update(range(r,r+width));del self.reg[key]
        return '\n'.join(self.lines)

def array_assignments(node):
    found=[]
    class V(ca.NodeVisitor):
        def visit_For(self,n):self.visit(n.stmt)
        def visit_Assignment(self,n):found.append(n)
    V().visit(node);return found

def prune_statements(node,predicate):
    """Retain control for selected array side effects; no loop interchange."""
    n=copy.deepcopy(node)
    def visit(x):
        if isinstance(x,ca.Assignment):return x if predicate(x) else None
        if isinstance(x,ca.Compound):
            kept=[visit(y) for y in x.block_items or []]
            x.block_items=[y for y in kept if y is not None]
            return x if x.block_items else None
        if isinstance(x,ca.For):
            x.stmt=visit(x.stmt);return x if x.stmt is not None else None
        if isinstance(x,ca.If):
            x.iftrue=visit(x.iftrue)
            if x.iffalse:x.iffalse=visit(x.iffalse)
            if x.iftrue is None and x.iffalse is None:return None
            if x.iftrue is None:x.iftrue=ca.EmptyStatement()
            return x
        if isinstance(x,(ca.EmptyStatement,ca.Pragma)):return None
        raise v.Unsupported('Unexpected side effect in blocked producer: '+v.GEN.visit(x))
    return visit(n)

def combined(nodes):
    flat=[]
    for n in nodes:
        if n is None:continue
        flat.extend(n.block_items or [] if isinstance(n,ca.Compound) else [n])
    return ca.Compound(flat)

def jam(nodes):
    first=nodes[0]
    if all(isinstance(n,ca.Compound) for n in nodes) and len({len(n.block_items or []) for n in nodes})==1:
        return combined([jam(list(row)) for row in zip(*(n.block_items or [] for n in nodes))])
    if all(isinstance(n,ca.For) for n in nodes):
        headers=[tuple(v.GEN.visit(y) for y in (n.init,n.cond,n.next)) for n in nodes]
        if len(set(headers))==1:
            out=copy.deepcopy(first);out.stmt=jam([n.stmt for n in nodes]);return out
    if all(isinstance(n,ca.If) for n in nodes) and len({v.GEN.visit(n.cond) for n in nodes})==1 and not any(n.iffalse for n in nodes):
        out=copy.deepcopy(first);out.iftrue=jam([n.iftrue for n in nodes]);return out
    return combined(nodes)

def output_axes(assignment,layout):
    dims=v.ref(assignment.lvalue)[1]
    return dict(zip(('n','k','h','w') if layout=='NCHW' else ('n','k','t') if layout=='FLAT' else ('n','h','w','k'),dims))

def point_extent(loop):
    def alternatives(x):
        if isinstance(x,ca.FuncCall) and isinstance(x.name,ca.ID) and x.name.name in ('min','max'):
            return [y for arg in x.args.exprs for y in alternatives(arg)]
        return [x]
    lengths=[]
    for lo in alternatives(loop.init.rvalue):
        for hi in alternatives(loop.cond.right):
            try:length=sp.simplify(v.index(hi)-v.index(lo)+1-int(loop.cond.op=='<'))
            except v.Unsupported:continue
            if length.is_Integer and int(length)>0:lengths.append(int(length))
    return min(lengths) if lengths else None

def logical_loops(tree,layout):
    mapping={};extents={};vector=None
    def walk(n,loops):
        nonlocal vector
        if isinstance(n,ca.For):loops=loops+[n]
        if isinstance(n,ca.Assignment) and n.op=='+=' and run.array_name(n.lvalue)=='O':
            vector=run.iterator(loops[-1])
            for axis,index in output_axes(n,layout).items():
                for loop in loops[:-1]:
                    var,lo,hi,step=v.loop_info(loop);symbol=sp.Symbol(var,integer=True)
                    if sp.diff(v.index(index),symbol)==1:
                        # Point loops have unit output coefficient; tile loops
                        # have coefficients TN/TK and are never candidates.
                        mapping[id(loop)]=axis
                        length=point_extent(loop)
                        if length is not None:extents[axis]=max(extents.get(axis,1),length)
        for _,child in n.children():walk(child,loops)
    walk(tree,[])
    return mapping,extents

def unroll_outputs(tree,layout,factors,bn_factor=1):
    mapping,_=logical_loops(tree,layout);notes=[]
    def bn_axes(n,loops):
        if isinstance(n,ca.For):loops=loops+[n]
        if isinstance(n,ca.Assignment) and n.op=='+=' and run.array_name(n.lvalue) in ('bn_sum','bn_sqsum'):
            for loop in loops[:-1]:
                var=run.iterator(loop)
                if var in run.names(n.lvalue) and id(loop) not in mapping:
                    if not any(run.array_name(a.lvalue)=='O' for a in array_assignments(loop.stmt)):
                        mapping[id(loop)]='bn_k'
        for _,child in n.children():bn_axes(child,loops)
    bn_axes(tree,[])
    factors=dict(factors,bn_k=bn_factor)
    def visit(n):
        if isinstance(n,ca.For):
            axis=mapping.get(id(n));n.stmt=visit(n.stmt)
            factor=factors.get(axis,1)
            if factor==1:return n
            var=run.iterator(n)
            shared={run.array_name(a.lvalue) for a in array_assignments(n.stmt)
                    if var not in run.names(a.lvalue)}
            if shared-{'bn_sum','bn_sqsum'}:raise v.Unsupported('Shared output write '+str(shared))
            producer=prune_statements(n.stmt,lambda a:run.array_name(a.lvalue) not in shared)
            delayed=prune_statements(n.stmt,lambda a:run.array_name(a.lvalue) in shared) if shared else None
            if shared:
                for a in array_assignments(producer):
                    if run.names(a.rvalue)&shared:raise v.Unsupported('Producer depends on deferred BN reduction')
            repl=lambda x,i:old.substitute(x,{var:ca.BinaryOp('+',ca.ID(var),ca.Constant('int',str(i)))}) if i else copy.deepcopy(x)
            main=copy.deepcopy(n);main.cond.right=ca.BinaryOp('-',main.cond.right,ca.Constant('int',str(factor-1)))
            main.next=ca.Assignment('+=',ca.ID(var),ca.Constant('int',str(factor)))
            producers=jam([repl(producer,i) for i in range(factor)])
            # Process the shared sums copy-by-copy, preserving n/h/w order.
            main.stmt=combined([producers]+([repl(delayed,i) for i in range(factor)] if delayed else []))
            tail=copy.deepcopy(n);tail.init=ca.Assignment('=',ca.ID(var),ca.ID(var))
            notes.append(dict(axis=axis,iterator=var,factor=factor,deferred_bn=sorted(shared)))
            return ca.Compound([main,tail])
        if isinstance(n,ca.Compound):n.block_items=[visit(x) for x in n.block_items or []]
        elif isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue)
            if n.iffalse:n.iffalse=visit(n.iffalse)
        return n
    if isinstance(tree,ca.FileAST):run.function(tree).body=visit(run.function(tree).body)
    else:tree=visit(tree)
    return tree,notes

class Lower(v.Lower):
    def __init__(self,ast,vlen=512,lmul=1,strips=1,host=False,pipeline_c=1):
        super().__init__(ast);self.vlen=vlen;self.m=lmul;self.strips=strips;self.host=host
        self.regions=[];self.packet_peak=0
        self.pipeline_c=pipeline_c
    def packet(self,statements,axis,step,vl):
        p=v.Packet(self,axis,step,vl)
        for s in statements:
            if isinstance(s,ca.EmptyStatement):continue
            if not isinstance(s,ca.Assignment):raise v.Unsupported('Unsupported assembly packet')
            p.assignment(s)
        self.rows.append(dict(axis=axis,step=step,ordered_reductions=p.reductions,stores=p.stores))
        if self.host:return '{\n'+'\n'.join(p.lines)+'\n}'
        translated=PacketAssembly(p.lines);code=translated.emit();self.packet_peak=max(self.packet_peak,translated.peak)
        return '{\n'+code+'\n}'
    def statement(self,node):
        if isinstance(node,(ca.For,ca.Compound)):
            region=mac_region(self,node)
            if region:return region
        return super().statement(node)
    def generate(self):
        text=super().generate()
        if self.host:return text
        text=text.replace('#include "fusion_rvv.h"','#include <stddef.h>\n#include <stdint.h>')
        def setup(m):return setvl(m[1],m[2])
        text=re.sub(r'size_t (rv_vl\d+)=f_vl\((.*)\);',setup,text)
        if re.search(r'\b(?:fv|iv|mv|f_vl|f_load|f_red|__riscv_)\b',text):
            raise ValueError('Vector C leaked into assembly source')
        return text

class Region:
    def __init__(self,lower,tree,axis,lo,span,kind,outputs):
        self.lower=lower;self.tree=tree;self.axis=axis;self.lo=lo;self.span=span;self.kind=kind
        self.outputs=outputs;self.m=lower.m if kind=='conv' else 1
        self.step=min(self.span,lower.vlen*self.m//32);self.width=self.step
        self.lines=[];self.serial=lower.name('region');self.vl=self.serial+'_vl'
        self.origin='v_origin';self.host=lower.host;self.peak=0
        self.reduction=kind!='conv' or all(axis not in ir.reference(a.lvalue).deps for a in array_assignments(tree))
        self.strips=1 if self.reduction else min(lower.strips,(self.span+self.step-1)//self.step)
        self.targets={};self.prefetch=0;self.slides=0;self.output_loads=0;self.output_stores=0
    def e(self,text):self.lines.append(text)
    def emit(self,ins,outputs='',inputs='',regs=()):
        self.e(assembly(ins,outputs,inputs,[(r,self.m) for r in regs]))
    def substitute(self,n,offset=0):
        replacement=ca.ID(self.origin)
        if offset:replacement=ca.BinaryOp('+',replacement,ca.Constant('int',str(offset)))
        return old.substitute(n,{self.axis:replacement})
    def reg(self,i):return 'v'+str(i)
    def load(self,r,ref,stride=4):
        if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++) vr[{r}][z]=*(float*)((char*)(&{ref})+z*({stride}));')
        else:self.emit(('vle32.v '+self.reg(r)+', (%0)' if stride==4 else 'vlse32.v '+self.reg(r)+', (%0), %1'),
            inputs='"r"(&'+ref+')'+(', "r"((ptrdiff_t)('+str(stride)+'))' if stride!=4 else ''),regs=(r,))
    def store(self,r,ref):
        if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++) (&{ref})[z]=vr[{r}][z];')
        else:self.emit('vse32.v '+self.reg(r)+', (%0)',inputs='"r"(&'+ref+')')
    def seed(self,r,ref):
        if self.host:self.e(f'vr[{r}][0]={ref};')
        else:self.emit('vfmv.s.f '+self.reg(r)+', %0',inputs='"f"('+ref+')',regs=(r,))
    def finish_seed(self,r,ref):
        if self.host:self.e(f'{ref}=vr[{r}][0];')
        else:self.emit('vfmv.f.s %0, '+self.reg(r),outputs='"=f"('+ref+')')
    def reduction_add(self,r,data):
        if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++) vr[{r}][0]+=vr[{data}][z];')
        else:self.emit('vfredosum.vs '+self.reg(r)+', '+self.reg(data)+', '+self.reg(r),regs=(r,))
    def stride(self,ref):
        return v.Packet(self.lower,self.origin,1,self.vl).stride(ref)
    def batch(self,assignments,offsets):
        batch=[self.substitute(a,offset) for offset in offsets for a in assignments]
        if self.kind!='conv':return self.bn_batch(batch)
        if self.reduction:return self.dot_batch(batch)
        macs=[ir.mac(a) for a in batch]
        count=len(self.targets);temps=[count*self.m,(count+1)*self.m];product=(count+2)*self.m
        # Reuse the established two-stream slides scheduler, with strict
        # separate multiply/add and explicit accumulator allocation.
        class Stream(old.Emitter):
            def e(stream,indent,text):self.e(text)
            def load(stream,indent,reg,ref,kind='operand'):self.load(reg,ref)
            def slide(stream,indent,dest,src,ref):
                tail=f'*(&{ref.text}+{self.vl}-1)';self.slides+=1
                if self.host:
                    self.e(f'for(size_t z=0;z+1<{self.vl};z++) vr[{dest}][z]=vr[{src}][z+1];vr[{dest}][{self.vl}-1]={tail};')
                else:self.emit(f'vfslide1down.vf v{dest}, v{src}, %0',inputs='"f"('+tail+')',regs=(dest,))
        stream=Stream(dict(vector_kind='output',ranges={'x':self.span},vector_axis='x'),{},self.m,self.lower.vlen,'sp',1,self.host)
        plan=stream.events(macs)
        def compute(items,input_reg):
            for mac,weight in items:
                dest=self.targets[mac.output.key]
                if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++)vr[{dest}][z]=__builtin_fmaf(vr[{input_reg}][z],({weight.text}),vr[{dest}][z]);')
                else:self.emit(f'vfmacc.vf v{dest}, %0, v{input_reg}',inputs='"f"('+weight.text+')',regs=(dest,))
        stream.stream_slides(0,plan,temps,compute)
        self.prefetch+=stream.metrics['early_load_sites']
    def dot_batch(self,batch):
        # c reduction: both I and W are vectors. Budget two PAIRS of operand
        # buffers, not the output-SIMD A+2 formula from the old NHWC emitter.
        count=len(self.targets);buf=[(count+i)*self.m for i in range(4)];product=(count+4)*self.m
        def load_event(a,pair):
            self.load(buf[2*pair],v.GEN.visit(a.rvalue.left),self.stride(a.rvalue.left))
            self.load(buf[2*pair+1],v.GEN.visit(a.rvalue.right),self.stride(a.rvalue.right))
        load_event(batch[0],0)
        for i,a in enumerate(batch):
            left,right=buf[2*(i%2):2*(i%2)+2]
            if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++)vr[{product}][z]=vr[{left}][z]*vr[{right}][z];')
            else:self.emit(f'vfmul.vv v{product}, v{left}, v{right}',regs=(product,))
            if i+1<len(batch):load_event(batch[i+1],(i+1)%2);self.prefetch+=1
            self.reduction_add(self.targets[ir.reference(a.lvalue).key],product)
    def bn_batch(self,batch):
        count=len(self.targets);buffers=[count*self.m,(count+1)*self.m];scratch=(count+2)*self.m
        def operand(a):
            expr=a.rvalue
            return expr.left.left if isinstance(expr,ca.BinaryOp) and expr.op=='*' else expr
        def load_event(a,r):
            x=operand(a);self.load(r,v.GEN.visit(x),self.stride(x))
        load_event(batch[0],buffers[0])
        for i,a in enumerate(batch):
            r=buffers[i%2];data=r
            if isinstance(a.rvalue,ca.BinaryOp) and a.rvalue.op=='*':
                mean=v.GEN.visit(a.rvalue.left.right);data=scratch
                if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++){{float d=vr[{r}][z]-({mean});vr[{scratch}][z]=d*d;}}')
                else:
                    self.emit(f'vfsub.vf v{scratch}, v{r}, %0',inputs='"f"('+mean+')',regs=(scratch,))
                    self.emit(f'vfmul.vv v{scratch}, v{scratch}, v{scratch}',regs=(scratch,))
            if i+1<len(batch):load_event(batch[i+1],buffers[(i+1)%2]);self.prefetch+=1
            self.reduction_add(self.targets[ir.reference(a.lvalue).key],data)
    def node(self,n,offsets):
        if isinstance(n,ca.For):
            if run.iterator(n)==self.axis:
                # The ordered reduction keeps strips here, inside r/s or n/h.
                full,tail=divmod(self.span,self.width)
                end=full*self.width
                self.e(f'for({self.origin}={self.lo};{self.origin}<({self.lo})+{end};{self.origin}+={self.width})'+'{')
                self.node(n.stmt,[0]);self.e('}')
                if tail:
                    def width(value):
                        if self.host:self.e(f'{self.vl}={value};')
                        else:self.e(assembly(f'vsetvli %0, %1, e32, m{self.m}, ta, ma','"=r"('+self.vl+')','"r"((size_t)'+str(value)+')'))
                    self.e(f'{self.origin}=({self.lo})+{end};');width(tail)
                    self.node(n.stmt,[0]);width(self.width)
                return
            self.e(f'for({v.GEN.visit(n.init)};{v.GEN.visit(n.cond)};{v.GEN.visit(n.next)})'+'{')
            self.node(n.stmt,offsets);self.e('}');return
        if isinstance(n,ca.Compound):
            pending=[]
            def flush():
                if pending:self.batch(pending,offsets);pending.clear()
            for c in n.block_items or []:
                if isinstance(c,ca.Assignment):pending.append(c)
                elif not isinstance(c,(ca.EmptyStatement,ca.Pragma)):
                    flush();self.node(c,offsets)
            flush();return
        if isinstance(n,ca.Assignment):self.batch([n],offsets);return
        if not isinstance(n,(ca.EmptyStatement,ca.Pragma)):raise v.Unsupported('Unsupported register region')
    def body(self,offsets):
        refs=[ir.reference(self.substitute(a,offset)) for offset in offsets for a in self.outputs]
        unique={r.key:r for r in refs};self.targets={key:i*self.m for i,key in enumerate(unique)}
        bn_scratch=int(self.kind=='bn' and any(run.array_name(a.lvalue)=='bn_sqsum' for a in array_assignments(self.tree)))
        overhead=5 if self.kind=='conv' and self.reduction else 2 if self.kind=='conv' else 2+bn_scratch
        reserved=(len(unique)+overhead)*self.m
        if reserved>32:raise v.Unsupported('Live accumulator region exceeds budget: '+str(reserved))
        self.peak=max(self.peak,reserved)
        for ref in unique.values():
            if self.reduction:self.seed(self.targets[ref.key],ref.text)
            else:self.load(self.targets[ref.key],ref.text)
            self.output_loads+=1
        self.node(self.tree,offsets)
        for ref in unique.values():
            if self.reduction:self.finish_seed(self.targets[ref.key],ref.text)
            else:self.store(self.targets[ref.key],ref.text)
            self.output_stores+=1
        if self.kind=='conv' and getattr(self,'emit_relu',True):
            # ReLU is an epilogue in the SAME accumulator. Keep the raw O for
            # backward first, then overwrite the dead accumulator and store R.
            if self.reduction and not getattr(self,'relu_keep_vl',False):
                if self.host:self.e(f'{self.vl}=1;')
                else:self.e(assembly(f'vsetivli zero, 1, e32, m{self.m}, ta, ma'))
            for ref in unique.values():
                r=self.targets[ref.key];relu=ir.Ref('R',ref.dims).text
                if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++)vr[{r}][z]=vr[{r}][z]>0.0f?vr[{r}][z]:0.0f;')
                else:self.emit(f'vfmax.vf v{r}, v{r}, %0',inputs='"f"(0.0f)',regs=(r,))
                if self.reduction:self.finish_seed(r,relu)
                else:self.store(r,relu)
    def generate(self):
        self.e('{');self.e(f'long {self.origin};')
        if self.host:self.e(f'size_t {self.vl}={self.width};float vr[32][{max(self.step,self.width)}];')
        else:self.e(setvl(self.vl,str(self.width),self.m))
        if self.reduction:
            self.body([0])
        else:
            full,tail=divmod(self.span,self.step);groups,rest=divmod(full,self.strips)
            if groups:
                if groups==1:
                    self.e(f'{self.origin}={self.lo};');self.body([j*self.step for j in range(self.strips)])
                else:
                    self.e(f'for({self.origin}={self.lo};{self.origin}<=({self.lo})+{(groups-1)*self.strips*self.step};{self.origin}+={self.strips*self.step})'+'{')
                    self.body([j*self.step for j in range(self.strips)]);self.e('}')
            if rest:
                self.e(f'{self.origin}=({self.lo})+{groups*self.strips*self.step};')
                self.body([j*self.step for j in range(rest)])
            if tail:
                self.e(f'{self.origin}=({self.lo})+{full*self.step};')
                if full:
                    if self.host:self.e(f'{self.vl}={tail};')
                    else:self.e(assembly(f'vsetvli %0, %1, e32, m{self.m}, ta, ma','"=r"('+self.vl+')','"r"((size_t)'+str(tail)+')'))
                self.body([0])
        self.e('}')
        self.lower.regions.append(dict(kind=self.kind,vector_axis=self.axis,ordered_reduction=self.reduction,
            span=self.span,lmul=self.m,strip_unroll=self.strips,peak_registers=self.peak,
            double_buffer_pairs=2 if self.kind=='conv' and self.reduction else 1,
            prefetch_sites=self.prefetch,slide_sites=self.slides,
            output_load_sites=self.output_loads,output_store_sites=self.output_stores,
            relu_in_accumulator=self.kind=='conv',relu_extra_registers=0))
        return '\n'.join(self.lines)

def mac_region(lower,node):
    aa=array_assignments(node)
    if not aa or any(a.op!='+=' for a in aa):return None
    kinds={run.array_name(a.lvalue) for a in aa}
    if kinds=={'O'}:kind='conv'
    elif kinds<={'bn_sum','bn_sqsum'}:kind='bn'
    else:return None
    if v.nodes(node,ca.FuncCall) or v.nodes(node,ca.If):return None
    vectors=[]
    def leaf(n,loops):
        if isinstance(n,ca.For):loops=loops+[n]
        if isinstance(n,ca.Assignment):
            if not loops:return
            loop=loops[-1];var,lo,hi,step=v.loop_info(loop)
            try:span=sp.simplify(v.index(loop.cond.right)-v.index(loop.init.rvalue)+1-int(loop.cond.op=='<'))
            except v.Unsupported:return
            if step==1 and span.is_Integer and int(span)>0:vectors.append((var,lo,int(span)))
        for _,child in n.children():
            if not isinstance(n,ca.For) or child is n.stmt:leaf(child,loops)
    leaf(node,[])
    if not vectors or len(set(vectors))!=1:return None
    axis,lo,span=vectors[0]
    targets=[a.lvalue for a in aa]
    if kind=='bn' and any(axis in run.names(x) for x in targets):return None
    inside=ir.defined(node)-{axis}
    if any(run.names(x)&inside for x in targets):return None
    tree=copy.deepcopy(node)
    reduction=all(axis not in run.names(x) for x in targets)
    if not reduction:
        def strip(n):
            if isinstance(n,ca.For):
                if run.iterator(n)==axis:return strip(n.stmt)
                n.stmt=strip(n.stmt)
            elif isinstance(n,ca.Compound):n.block_items=[strip(x) for x in n.block_items or []]
            return n
        tree=strip(tree)
        # Output strips may surround only loops independent of their bounds.
        if run.names(run.parse('int x;void a(){x='+lo+';}').ext[-1].body)&inside:return None
    # Expose exactly the affine three-tap loops, retaining their original order.
    def taps(n):
        if isinstance(n,ca.For):
            var,_,_,step=v.loop_info(n)
            try:length=sp.simplify(v.index(n.cond.right)-v.index(n.init.rvalue)+1-int(n.cond.op=='<'))
            except v.Unsupported:length=None
            if kind=='conv' and var!=axis and length==3:
                return combined([taps(old.substitute(n.stmt,{var:ca.BinaryOp('+',copy.deepcopy(n.init.rvalue),ca.Constant('int',str(i)))})) for i in range(3)])
            n.stmt=taps(n.stmt)
        elif isinstance(n,ca.Compound):n.block_items=[taps(c) for c in n.block_items or []]
        return n
    tree=old.flatten(taps(tree))
    if kind=='conv' and not reduction and lower.pipeline_c>1:
        for loop in old.all_loops(tree):
            if point_extent(loop)==64:
                tree=old.unroll(tree,run.iterator(loop),lower.pipeline_c,False)
                tree=old.flatten(tree);break
    outputs=list({ir.reference(a.lvalue).key:a.lvalue for a in aa}.values())
    return getattr(lower,'region_type',Region)(lower,tree,axis,lo,span,kind,outputs).generate()

def remove_separate_relu(tree):
    def visit(n):
        if isinstance(n,ca.Assignment) and run.array_name(n.lvalue)=='R':return None
        if isinstance(n,ca.Compound):
            n.block_items=[y for x in n.block_items or [] for y in [visit(x)] if y is not None and not isinstance(y,ca.EmptyStatement)]
            return n if n.block_items else None
        if isinstance(n,ca.For):
            n.stmt=visit(n.stmt);return n if n.stmt is not None else None
        if isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue)
            if n.iffalse:n.iffalse=visit(n.iffalse)
            if n.iftrue is None and n.iffalse is None:return None
            if n.iftrue is None:n.iftrue=ca.EmptyStatement()
        return n
    run.function(tree).body=visit(run.function(tree).body);return tree
