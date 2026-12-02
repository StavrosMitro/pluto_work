"""Placement optimizations scoped to the twelve non-unrolled bases.

The exhaustive unroll pool retains its previous generator policy and bytes.
"""
import copy
from collections import Counter
import re

import sympy as sp
from pycparser import c_ast as ca
import run
import vectorize as v
import asm_backend as a
import rvv_code

def poly_node(coeff):
    result=None
    for name,value in sorted(coeff.items()):
        if not value:continue
        term=ca.Constant('int',str(abs(value))) if not name else ca.ID(name)
        if name and abs(value)!=1:term=ca.BinaryOp('*',ca.Constant('int',str(abs(value))),term)
        if result is None:result=ca.UnaryOp('-',term) if value<0 else term
        else:result=ca.BinaryOp('-' if value<0 else '+',result,term)
    return result or ca.Constant('int','0')

def compact_indices(tree):
    for node in v.nodes(tree,ca.ArrayRef):
        p=a.ir.poly(node.subscript)
        if p is not None:node.subscript=poly_node(p)
    return tree

def key(node,planar):
    name,dims=v.ref(node)
    if name=='R':name='O'
    return (name,tuple('*' if planar and i==len(dims)-1 else
        tuple(sorted(a.ir.poly(d).items())) for i,d in enumerate(dims)))

def full_products(region):
    """Prove every (c,r,s) of W is visited once for this invariant output.

    External bounds (e.g. the peeled NHWC cache-tile portions) are rejected.
    No product is discarded or reduced in a different order.
    """
    env={};seen=Counter();shape=region.lower.arrays['W'][0]
    planar=shape[-1]==3;positions=(1,2,3) if planar else (2,0,1)
    def value(n):
        p=a.ir.poly(n)
        if p is None:raise ValueError('Non-affine product coordinate')
        return sum(c if not x else c*env[x] for x,c in p.items())
    def visit(n):
        if isinstance(n,ca.For):
            var,_,_,step=v.loop_info(n)
            if var==region.axis and not region.reduction:visit(n.stmt);return
            lo=value(n.init.rvalue);hi=value(n.cond.right)-int(n.cond.op=='<')
            if hi-lo>1024:raise ValueError('Unexpected product region')
            for x in range(lo,hi+1,step):env[var]=x;visit(n.stmt)
            env.pop(var,None)
        elif isinstance(n,ca.Compound):
            for c in n.block_items or []:visit(c)
        elif isinstance(n,ca.Assignment):
            if run.array_name(n.lvalue)!='O':raise ValueError('Non-Conv region')
            w=next(x for x in v.nodes(n.rvalue,ca.ArrayRef) if a.ir.reference(x).array=='W' and len(a.ir.reference(x).dims)==4)
            dims=v.ref(w)[1];seen[tuple(value(dims[i]) for i in positions)]+=1
        elif not isinstance(n,(ca.EmptyStatement,ca.Pragma)):raise ValueError('Unsupported product control')
    try:visit(region.tree)
    except (KeyError,ValueError,v.Unsupported):return False
    expected={(c,r,s) for c in range(shape[1] if planar else shape[2]) for r in range(3) for s in range(3)}
    return set(seen)==expected and all(x==1 for x in seen.values())

class PlacementRegion(a.Region):
    def __init__(self,*args,**kwargs):
        super().__init__(*args,**kwargs)
        self.complete=self.kind=='conv' and full_products(self)
        self.emit_relu=self.complete
        self.relu_keep_vl=self.complete and self.reduction
        self.fused_mean=(self.complete and not self.reduction and self.lower.planar and
            key(self.outputs[0],True) in self.lower.mean_fusions)
        compact_indices(self.tree)
        if self.complete:
            self.lower.complete_outputs.update(key(o,self.lower.planar) for o in self.outputs)
    def load(self,r,ref,stride=4):
        if self.complete and ref.startswith('O['):
            channel=a.ir.reference(next(o for o in self.outputs)).dims[1]
            bias='bias['+v.GEN.visit(channel)+']'
            if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++)vr[{r}][z]={bias};')
            else:self.emit(f'vfmv.v.f v{r}, %0',inputs='"f"('+bias+')',regs=(r,))
            return
        super().load(r,ref,stride)
    def seed(self,r,ref):
        if self.complete and ref.startswith('O['):
            channel=a.ir.reference(self.outputs[0]).dims[-1]
            ref='bias['+v.GEN.visit(channel)+']'
            # Define every active lane. TU reductions retain lanes 1..VL-1,
            # making an unmasked full-VL ReLU safe without a VL=1 phase.
            if self.host:self.e(f'for(size_t z=0;z<{self.vl};z++)vr[{r}][z]={ref};')
            else:self.emit(f'vfmv.v.f v{r}, %0',inputs='"f"('+ref+')',regs=(r,))
            return
        super().seed(r,ref)
    def generate(self):
        text=super().generate();m=self.lower.regions[-1]
        if self.kind=='conv' and self.reduction:text=text.replace(', ta, ma',', tu, ma')
        m.update(complete_product_domain=self.complete,bias_seeded_in_registers=self.complete,
            relu_in_accumulator=self.emit_relu,tail_policy='tu' if self.kind=='conv' and self.reduction else 'ta',
            initialized_relu_lanes=self.width if self.relu_keep_vl else 1,
            mean_reuses_relu_register=self.fused_mean)
        if self.complete:m['output_load_sites']=0
        return text
    def body(self,offsets):
        super().body(offsets)
        if self.fused_mean:
            assert len(self.targets)==1 and len(offsets)==1
            target=self.lower.mean_fusions[key(self.outputs[0],True)]
            dead_input=len(self.targets)*self.m
            self.seed(dead_input,target)
            self.reduction_add(dead_input,next(iter(self.targets.values())))
            self.finish_seed(dead_input,target)

class CachedPacket(v.Packet):
    def value(self,node,want=None):
        result=super().value(node,want)
        self.observed_cache.update(self.cache);self.observed_loads.update(self.loads)
        return result
    def assignment(self,node):
        self.observed_cache=dict(self.cache);self.observed_loads=dict(self.loads)
        super().assignment(node)
        written=v.ref(node.lvalue)[0]
        valid=lambda k:not re.search(r'\b'+re.escape(written)+r'\s*\[',k[0])
        saved_cache={k:x for k,x in self.observed_cache.items() if valid(k)}
        saved_loads={k:x for k,x in self.observed_loads.items() if valid(k)}
        saved_cache.update(self.cache);saved_loads.update(self.loads)
        self.cache=saved_cache;self.loads=saved_loads

class Lower(a.Lower):
    region_type=PlacementRegion
    def __init__(self,*args,**kwargs):
        super().__init__(*args,**kwargs)
        self.complete_outputs=set();self.planar=self.arrays['W'][0][-1]==3;self.strips_context=[]
        self.mean_fusions={}
    def packet(self,statements,axis,step,vl):
        nonempty=[s for s in statements if not isinstance(s,ca.EmptyStatement)]
        if not self.host and len(nonempty)==1:
            s=nonempty[0]
            if (isinstance(s,ca.Assignment) and run.array_name(s.lvalue)=='R' and
                isinstance(s.rvalue,ca.TernaryOp) and run.array_name(s.rvalue.iftrue)=='O' and
                isinstance(s.rvalue.cond,ca.BinaryOp) and s.rvalue.cond.op=='>' and
                v.GEN.visit(s.rvalue.cond.left)==v.GEN.visit(s.rvalue.iftrue) and
                v.GEN.visit(s.rvalue.cond.right) in ('0.0f','0') and v.GEN.visit(s.rvalue.iffalse) in ('0.0f','0')):
                p=v.Packet(self,axis,step,vl);src=v.GEN.visit(s.rvalue.iftrue);dst=v.GEN.visit(s.lvalue)
                self.rows.append(dict(axis=axis,step=step,ordered_reductions=0,stores=1,separate_relu=True))
                si,so=p.stride(s.rvalue.iftrue),p.stride(s.lvalue)
                load='vle32.v v1, (%0)' if si==4 else 'vlse32.v v1, (%0), %1'
                store='vse32.v v1, (%0)' if so==4 else 'vsse32.v v1, (%0), %1'
                return '{'+a.assembly(load,inputs='"r"(&'+src+')'+(', "r"((ptrdiff_t)'+str(si)+')' if si!=4 else ''),writes=[(1,1)])+'\n'+\
                    a.assembly('vfmax.vf v1, v1, %0',inputs='"f"(0.0f)',writes=[(1,1)])+'\n'+\
                    a.assembly(store,inputs='"r"(&'+dst+')'+(', "r"((ptrdiff_t)'+str(so)+')' if so!=4 else ''))+'}'
        p=CachedPacket(self,axis,step,vl)
        for s in statements:
            if isinstance(s,ca.EmptyStatement):continue
            if not isinstance(s,ca.Assignment):raise v.Unsupported('Unsupported placement packet')
            p.assignment(s)
        self.rows.append(dict(axis=axis,step=step,ordered_reductions=p.reductions,stores=p.stores))
        if self.host:return '{\n'+'\n'.join(p.lines)+'\n}'
        translated=a.PacketAssembly(p.lines);text=translated.emit();self.packet_peak=max(self.packet_peak,translated.peak)
        return '{\n'+text+'\n}'
    def leaf_body(self,node,axis,step,vl):
        # Fix the observed odd-x pooling strip's VL as well as the parent strip.
        if not self.strips_context:return super().leaf_body(node,axis,step,vl)
        lo,length=self.strips_context[-1]
        parts=[];pending=[]
        def flush():
            if pending:parts.append(self.packet(pending,axis,step,vl));pending.clear()
        for child in run.items(node):
            if isinstance(child,(ca.Assignment,ca.EmptyStatement)):pending.append(child);continue
            flush()
            if not isinstance(child,ca.If):raise v.Unsupported('Leaf control flow')
            if axis not in run.names(child.cond):
                if child.iffalse:raise v.Unsupported('Else control flow')
                parts.append('if('+v.GEN.visit(child.cond)+'){'+self.leaf_body(child.iftrue,axis,step,vl)+'}');continue
            cond=re.sub(r'[\s()]','',v.GEN.visit(child.cond))
            if cond!=axis+'+1%2==0' or step!=1 or child.iffalse:
                raise v.Unsupported('Unproved parity guard')
            expr=run.parse('void f(){int x;x='+lo+';}')
            parity=sp.simplify(sp.Mod(v.index(run.function(expr).body.block_items[-1].rvalue),2))
            if not parity.is_Integer:raise v.Unsupported('Nonconstant strip origin parity')
            width=(length+int(parity))//2;saved=self.name('saved');odd_vl=self.name('vl')
            parts.append('{int '+saved+'='+axis+';'+axis+'+=('+axis+'%2==0);')
            if width:
                parts.append('size_t '+odd_vl+'='+str(width)+';')
                if not self.host:parts.append(a.assembly(f'vsetivli zero, {width}, e32, m1, ta, ma'))
                self.strips_context.append((lo,width))
                parts.append(self.leaf_body(child.iftrue,axis,2,odd_vl));self.strips_context.pop()
            parts.append(axis+'='+saved+';}')
        flush();return '\n'.join(parts)
    def for_loop(self,node):
        if v.nodes(node.stmt,ca.For) or v.nodes(node.stmt,ca.FuncCall):return super().for_loop(node)
        axis,lo,hi,step=v.loop_info(node)
        lo_ast=node.init.rvalue;hi_ast=node.cond.right
        try:length=sp.simplify((v.index(hi_ast)-v.index(lo_ast)-int(node.cond.op=='<'))/step+1)
        except v.Unsupported:return super().for_loop(node)
        if not length.is_Integer or int(length)<=0:return super().for_loop(node)
        length=int(length);maxvl=self.vlen//32;full,tail=divmod(length,maxvl)
        before=len(self.rows);serial=self.serial;vl=self.name('vl');result=['{',v.GEN.visit(node.init)+';']
        def strip(width,origin):
            self.strips_context.append((origin,width))
            try:body=self.leaf_body(node.stmt,axis,step,vl)
            finally:self.strips_context.pop()
            cfg=[] if self.host else [a.assembly(f'vsetivli zero, {width}, e32, m1, ta, ma')]
            return ['{','size_t '+vl+'='+str(width)+';',*cfg,body,'}']
        try:
            if full:
                if full>1:
                    # A fixed VL phase: the configuration will be hoisted out
                    # of this loop and any larger uniform C loop by the CFG pass.
                    result.append('for(;'+axis+'<('+lo+')+'+str(full*maxvl*step)+';'+axis+'+='+str(maxvl*step)+'){')
                    result+=strip(maxvl,lo);result.append('}')
                else:
                    result+=strip(maxvl,lo);result.append(axis+'+='+str(maxvl*step)+';')
            if tail:
                result+=strip(tail,'('+lo+')+'+str(full*maxvl*step));result.append(axis+'+='+str(tail*step)+';')
            result.append('}');return '\n'.join(result)
        except v.Unsupported:
            del self.rows[before:];self.serial=serial
            return super().for_loop(node)

def prepare_tree(source):
    tree=run.parse(source)
    probe_tree=copy.deepcopy(tree);a.remove_separate_relu(probe_tree)
    probe=Lower(probe_tree);probe.generate();complete=probe.complete_outputs
    changes=Counter();mean_fusions={};fused_nodes=set()
    def mean_sites(n,loops):
        if isinstance(n,ca.For):loops=loops+[n]
        if (probe.planar and len(probe.arrays['R'][0])==4 and isinstance(n,ca.Assignment) and
            n.op=='+=' and run.array_name(n.lvalue)=='bn_sum' and run.array_name(n.rvalue)=='R' and loops):
            loop=loops[-1];axis,_,_,step=v.loop_info(loop);_,dims=v.ref(n.rvalue)
            k=key(n.rvalue,True)
            if (k in complete and step==1 and a.ir.constant(loop.init.rvalue)==0 and
                a.point_extent(loop)==probe.arrays['R'][0][-1] and
                a.ir.poly(dims[-1])=={axis:1} and a.ir.poly(n.lvalue.subscript)==a.ir.poly(dims[1])):
                mean_fusions[k]=v.GEN.visit(n.lvalue);fused_nodes.add(id(n))
        for _,child in n.children():mean_sites(child,loops)
    mean_sites(tree,[])
    def visit(n):
        if isinstance(n,ca.Assignment):
            if id(n) in fused_nodes:
                changes['mean_reload_sites_folded_into_conv_epilogue']+=1;return None
            name=run.array_name(n.lvalue)
            if name in ('O','R') and n.op=='=' and key(n.lvalue,probe.planar) in complete:
                if name=='O':
                    assert run.array_name(n.rvalue)=='bias';changes['bias_store_sites_removed']+=1
                else:changes['relu_reload_sites_removed']+=1
                return None
            if name=='bn_invstd':
                _,dims=v.ref(n.lvalue)
                if a.ir.constant(dims[0])!=0:
                    n.rvalue=ca.ArrayRef(ca.ArrayRef(ca.ID('bn_invstd'),ca.Constant('int','0')),copy.deepcopy(dims[1]))
                    changes['repeated_sqrt_sites_replaced_by_copy']+=1
            return n
        if isinstance(n,ca.Compound):
            kept=[visit(x) for x in n.block_items or []]
            n.block_items=[x for x in kept if x is not None and not isinstance(x,ca.EmptyStatement)]
            return n if n.block_items else None
        if isinstance(n,ca.For):
            n.stmt=visit(n.stmt);return n if n.stmt is not None else None
        if isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue)
            if n.iffalse:n.iffalse=visit(n.iffalse)
            if n.iftrue is None:n.iftrue=ca.EmptyStatement()
        return n
    run.function(tree).body=visit(run.function(tree).body)
    return tree,dict(changes),mean_fusions

def generate(source,host=False):
    tree,changes,mean_fusions=prepare_tree(source)
    lower=Lower(tree,host=host);lower.mean_fusions=mean_fusions;text=lower.generate()
    if host:return text,dict(changes=changes,regions=lower.regions,packets=lower.rows)
    text,cfg=rvv_code.configure(text,512)
    return text,dict(changes=changes,config_motion=cfg,regions=lower.regions,
        auxiliary_packet_peak=lower.packet_peak,packets=lower.rows,
        target_vlen=512,minimum_compatible_vlen=512,unrolled=False)
