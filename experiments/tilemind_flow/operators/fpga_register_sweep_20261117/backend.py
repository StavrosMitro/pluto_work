"""Tiled operator RVV assembly, bounded independent streams, ordered seeds.

Local adapter: leaves original generators and their proof bindings unchanged.
"""
import copy
import importlib.util
import re
import sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
def load(name,path):
    spec=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(spec)
    sys.modules[name]=m;spec.loader.exec_module(m);return m
original=load('sweep_original_backend',HERE.parent/'softmax_original_20261117/vectorize.py')
prior=original.prior;v=prior.v;ca=v.ca;a=prior.a
run=prior.s.oldrun
# The configuration optimizer is forked locally; widths >31 require register AVL.
config=load('operator_sweep_config',HERE/'config.py')

def expression(text):
    return run.function(run.parse('void f(){int x;x='+text+';}')).body.block_items[-1].rvalue

def replace(node,values):
    if isinstance(node,ca.ID) and node.name in values:return copy.deepcopy(values[node.name])
    n=copy.copy(node)
    for key in n.__slots__:
        if key in ('coord','__weakref__'):continue
        x=getattr(n,key,None)
        if isinstance(x,ca.Node):setattr(n,key,replace(x,values))
        elif isinstance(x,list):setattr(n,key,[replace(z,values) if isinstance(z,ca.Node) else z for z in x])
    return n

def clean(tree):
    """Forward only immutable lbv/ubv expressions within their lexical block."""
    def visit(n,env):
        if isinstance(n,ca.Compound):
            env=dict(env);items=[]
            for x in n.block_items or []:
                if isinstance(x,ca.Assignment) and isinstance(x.lvalue,ca.ID):
                    env.pop(x.lvalue.name,None)
                    if x.lvalue.name in ('lbv','ubv') and x.op=='=':
                        env[x.lvalue.name]=replace(x.rvalue,env);continue
                items.append(visit(x,env))
            n.block_items=items;return n
        if isinstance(n,ca.For):
            n.init=replace(n.init,env);n.cond=replace(n.cond,env)
            n.stmt=visit(n.stmt,{});return n
        if isinstance(n,ca.TernaryOp) and v.GEN.visit(n.iftrue)==v.GEN.visit(n.iffalse):
            return visit(n.iftrue,env)
        for key in n.__slots__:
            if key in ('coord','__weakref__'):continue
            x=getattr(n,key,None)
            if isinstance(x,ca.Node):setattr(n,key,visit(x,env))
            elif isinstance(x,list):setattr(n,key,[visit(z,env) if isinstance(z,ca.Node) else z for z in x])
        return n
    tree=visit(copy.deepcopy(tree),{})
    # Hoist integer declarations once, so jamming separate phase blocks cannot
    # redeclare Pluto's t1..tN. No initialized data declaration is discarded.
    fn=run.function(tree);names=set()
    def decls(n):
        if isinstance(n,ca.Compound):
            out=[]
            for x in n.block_items or []:
                if isinstance(x,ca.Decl) and isinstance(x.type,ca.TypeDecl) and x.type.type.names==['int']:
                    names.add(x.name)
                    if x.init:out.append(ca.Assignment('=',ca.ID(x.name),x.init))
                else:out.append(decls(x))
            n.block_items=out
        elif isinstance(n,ca.For):
            if isinstance(n.init,ca.DeclList):
                assert len(n.init.decls)==1
                d=n.init.decls[0];names.add(d.name);n.init=ca.Assignment('=',ca.ID(d.name),d.init)
            n.stmt=decls(n.stmt)
        elif isinstance(n,ca.If):
            n.iftrue=decls(n.iftrue)
            if n.iffalse:n.iffalse=decls(n.iffalse)
        return n
    decls(fn.body)
    prefix=run.function(run.parse('void f(){'+''.join('int '+x+';' for x in sorted(names))+'}')).body.block_items
    fn.body.block_items=(prefix or [])+(fn.body.block_items or [])
    return prior.placement.compact_indices(tree)

def extent(loop):
    return a.point_extent(loop)

def marked(tree):
    found=set()
    def walk(n):
        if isinstance(n,ca.Compound):
            items=n.block_items or []
            for i,x in enumerate(items[:-1]):
                if isinstance(x,ca.Pragma) and x.string in ('vector always','tilemind reduction'):
                    j=i+1
                    while j<len(items) and isinstance(items[j],ca.Pragma):j+=1
                    assert j<len(items) and isinstance(items[j],ca.For)
                    found.add(id(items[j]))
        for _,x in n.children():walk(x)
    walk(tree);return found

def axes(tree,row):
    """Independent point loops only; never cache coordinates or reduction axes."""
    mapping={};extents={};vectors=marked(tree)
    for loop in v.nodes(tree,ca.For):
        var=run.iterator(loop);length=extent(loop)
        if id(loop) in vectors or not v.nodes(loop.stmt,ca.For) or not length:continue
        writes=[s for s in a.array_assignments(loop.stmt) if isinstance(s.lvalue,ca.ArrayRef)]
        if not writes or any(var not in run.names(s.lvalue) for s in writes):continue
        labels=set()
        for stmt in writes:
            name,dims=v.ref(stmt.lvalue)
            shape=row['arrays'][name][1]
            logical=(('n',) if len(shape)==1 else ('n','i')) if row['family'].startswith('softmax') else ('c',) if len(shape)==1 else ('n','c') if len(shape)==2 else ('n','c','y','x') if row['layout']=='NCHW' else ('n','y','x','c')
            for label,dim in zip(logical,dims):
                try:d=v.sp.diff(v.index(dim),v.sp.Symbol(var,integer=True))
                except v.Unsupported:continue
                if d.is_Integer and int(d) in (1,2):labels.add(label)
        if len(labels)==1:
            label=next(iter(labels));mapping[id(loop)]=label;extents[label]=max(extents.get(label,1),length)
    return mapping,extents

def unroll(tree,row,factors):
    mapping,_=axes(tree,row);notes=[]
    def walk(n):
        if isinstance(n,ca.For):
            label=mapping.get(id(n));count=min(factors.get(label,1),extent(n) or 1)
            n.stmt=walk(n.stmt)
            if count<=1:return n
            var=run.iterator(n);main=copy.deepcopy(n)
            main.cond.right=ca.BinaryOp('-',copy.deepcopy(n.cond.right),ca.Constant('int',str(count-1)))
            main.next=ca.Assignment('+=',ca.ID(var),ca.Constant('int',str(count)))
            main.stmt=a.jam([replace(n.stmt,{var:expression(var+'+'+str(k))}) for k in range(count)])
            notes.append(dict(axis=label,iterator=var,factor=count,extent=extent(n)))
            if extent(n)%count==0:return main
            tail=copy.deepcopy(n);tail.init=ca.Assignment('=',ca.ID(var),ca.ID(var))
            return ca.Compound([main,tail])
        if isinstance(n,ca.Compound):n.block_items=[walk(x) for x in n.block_items or []]
        elif isinstance(n,ca.If):
            n.iftrue=walk(n.iftrue)
            if n.iffalse:n.iffalse=walk(n.iffalse)
        return n
    walk(run.function(tree).body);return tree,notes

# Reuse the proven typed instruction emitter, fixing LMUL scratch release.
assembly_source=Path(prior.__file__).read_text()
start=assembly_source.index('class Assembly(');end=assembly_source.index('\n\nclass Lower(',start)
assembly_source=assembly_source[start:end].replace('class Assembly(', 'class StreamAssembly(')
assembly_source=assembly_source.replace('self.busy.difference_update(r for r, _ in scratch)',
    'self.busy.difference_update(q for r, width in scratch for q in range(r,r+width))')
exec(assembly_source,globals())
class Assembly(StreamAssembly):
    # original.Assembly handles masked backward ops/index; StreamAssembly emits
    # all common operations and returns every physical scratch register.
    def __init__(self,lines,seeds,lmul):
        super().__init__(lines,seeds);self.m=lmul
        self.special={}
        for i,(name,typ,fn,args) in enumerate(self.ops):
            if fn in ('f_msub','f_mmul','f_index'):
                self.special[i]=(fn,args)
                self.ops[i]=(name,typ,'f_splat' if fn=='f_index' else 'f_maskadd',args)
    exp=StreamAssembly.exp
    def emit(self):
        super().emit()
        for i,(fn,args) in self.special.items():
            if fn in ('f_msub','f_mmul'):
                self.lines[i]=self.lines[i].replace('vfadd.vv','vfsub.vv' if fn=='f_msub' else 'vfmul.vv')
            else:
                dest=int(re.search(r'vfmv\.v\.f v(\d+)',self.lines[i])[1])
                ins=f'vid.v v{dest}\\n\\tvadd.vx v{dest}, v{dest}, %0\\n\\tvfcvt.f.x.v v{dest}, v{dest}'
                self.lines[i]=a.assembly(ins,inputs='"r"((long)('+args[0]+'))',writes=[(dest,self.m)])
        return '\n'.join(self.lines)

class Packet(original.Packet):
    def __init__(self,*args,**kwargs):
        super().__init__(*args,**kwargs);self.forwarded={}
    def typ(self,node):
        if isinstance(node,ca.ID) and node.name==self.axis:return 'f'
        return super().typ(node)
    def value(self,node,want=None):
        key=(v.GEN.visit(node),want or self.typ(node))
        if key in self.forwarded:return self.forwarded[key]
        return super().value(node,want)
    def assignment(self,node):
        # Independent in-place normalization, with one invariant scalar factor.
        rhs=node.rvalue;target=v.GEN.visit(node.lvalue)
        if (node.op=='=' and isinstance(rhs,ca.BinaryOp) and rhs.op=='*'
                and v.GEN.visit(rhs.left)==target and self.scalar(rhs.right)
                and self.stride(node.lvalue)!=0):
            value=self.value(rhs,'f')
            self.lines.append(f'f_store(&{target},{self.stride(node.lvalue)},{value},{self.vl});')
            self.stores+=1;self.cache={};self.loads={}
            return
        super().assignment(node)
        # Xnorm has independent point destinations in these kernels; preserving
        # exact producer expressions lets each Y use its own normalized value.
        if v.ref(node.lvalue)[0]=='Xnorm':
            key=(v.GEN.visit(node.lvalue),'f')
            if key in self.cache:self.forwarded[key]=self.cache[key]

class Lower(original.Lower):
    def __init__(self,tree,vlen=512,lmul=1,strips=1,host=False,markers=True):
        # Avoid marker requirement for stock fused BN (no prevector pragmas).
        prior.Lower.__init__(self,tree,host=host)
        self.vlen=vlen;self.lmul=lmul;self.cap=vlen*lmul//32;self.strips=strips
        self.marked=marked(tree) if markers else {id(x) for x in v.nodes(tree,ca.For) if not v.nodes(x.stmt,ca.For)}
        self.packet_details=[]
    def packet(self,statements,axis,step,vl):
        p=Packet(self,axis,step,vl)
        for stmt in statements:
            if not isinstance(stmt,ca.EmptyStatement):p.assignment(stmt)
        # Keep all independent results live until the packet's stores. SSA data
        # dependencies (e.g. Xnorm -> Y) already forward the producing register.
        # A deferred store is allowed only if no following memory operation can
        # observe its array. Otherwise retain the original packet order.
        lines=p.lines;stores=[];body=[];safe=True
        written=[]
        def location(pointer,stride):
            node=expression(pointer)
            if not isinstance(node,ca.UnaryOp) or node.op!='&':raise v.Unsupported('Non-array pointer')
            name,dims=v.ref(node.expr);offset=v.sp.Integer(0)
            for dim,size in zip(dims,self.arrays[name][0]):offset=offset*size+v.index(dim)
            return name,offset*4,int(stride)
        def disjoint(left,right):
            if left[0]!=right[0]:return True
            delta=v.sp.simplify(right[1]-left[1])
            if not delta.is_Integer:return False
            delta=int(delta);s1=left[2];s2=right[2]
            if s1==s2 and s1 and delta%s1:return True
            return abs(delta)>=(self.active_width-1)*max(abs(s1),abs(s2))+4
        for line in lines:
            store=re.match(r'(?:f_mstore|[fi]_store)\(&([A-Za-z_]\w*)\[',line)
            if store:
                params=a.args(line[line.index('(')+1:line.rindex(')')])
                written.append(location(params[0],params[1]));stores.append(line)
            else:
                load=re.match(r'(?:fv|iv) rv_v\d+=(?:f_mload|[fi]_load)\((.*)\);',line)
                if load:
                    params=a.args(load[1]);current=location(params[0],params[1])
                    if any(not disjoint(old,current) for old in written):safe=False
                body.append(line)
        if safe:lines=body+stores
        detail=dict(axis=axis,stores=p.stores,reductions=p.reductions,retained_seeds=len(self.seeds),deferred_stores=safe and len(stores)>1)
        self.rows.append(detail)
        if self.host:return '{\n'+'\n'.join(lines)+'\n}'
        assembler=Assembly(lines,self.seeds,self.lmul);text=assembler.emit()
        self.packet_peak=max(self.packet_peak,assembler.peak);detail['peak']=assembler.peak
        self.packet_details.append(detail)
        return '{\n'+text+'\n}'
    def cfg(self,width):
        return config.fixed_config(self.lmul,width,'ta')
    def statement(self,node):
        if isinstance(node,ca.For) and not self.seeds:
            aa=[x for x in a.array_assignments(node.stmt) if isinstance(x.lvalue,ca.ArrayRef)]
            reduced=[x.lvalue for x in aa if x.op=='+=' or (
                x.op=='=' and isinstance(x.rvalue,ca.TernaryOp)
                and v.GEN.visit(x.rvalue.iffalse)==v.GEN.visit(x.lvalue)
                and not isinstance(x.rvalue.iftrue,ca.BinaryOp))]
            internal={run.iterator(x) for x in [node]+v.nodes(node.stmt,ca.For)}
            calls=[x.name.name for x in v.nodes(node,ca.FuncCall) if x.name.name not in ('min','max','floord','ceild','exp','expf')]
            if reduced and not calls and all(not run.names(x).intersection(internal) for x in reduced):
                targets=list(dict.fromkeys(v.GEN.visit(x) for x in reduced))
                if len(targets)>=31:raise v.Unsupported('Too many ordered seeds')
                self.seeds={t:31-i for i,t in enumerate(targets)}
                self.retained.append(dict(seeds=targets,scope_iterator=run.iterator(node)))
                body=self.for_loop(node)
                if self.host:self.seeds={};return body
                seed='\n'.join(a.assembly(f'vfmv.s.f v{r}, %0',inputs='"f"('+t+')',writes=[(r,1)]) for t,r in self.seeds.items())
                finish='\n'.join(a.assembly(f'vfmv.f.s %0, v{r}',outputs='"=f"('+t+')') for t,r in self.seeds.items())
                leaves=[x for x in v.nodes(node,ca.For) if id(x) in self.marked and not v.nodes(x.stmt,ca.For)]
                first=extent(leaves[0]) if leaves else None
                initial_width=min(self.cap,first) if first else self.cap
                self.seeds={};return '{'+self.cfg(initial_width)+seed+body+finish+'}'
        return v.Lower.statement(self,node)
    def for_loop(self,node):
        if id(node) not in self.marked or v.nodes(node.stmt,ca.For):
            init=v.GEN.visit(node.init) if node.init else ''
            return 'for('+init+';'+v.GEN.visit(node.cond)+';'+v.GEN.visit(node.next)+')'+self.statement(node.stmt)
        if any(x.name.name in ('sqrtf','logf') for x in v.nodes(node,ca.FuncCall)):
            return v.GEN.visit(node)
        axis,lo,hi,step=v.loop_info(node);count=extent(node)
        width=self.name('vl');ordered=any(axis not in run.names(x.lvalue) for x in a.array_assignments(node.stmt))
        strips=1 if ordered else self.strips
        def packet(offsets):
            items=[]
            for offset in offsets:
                body=replace(node.stmt,{axis:expression(axis+'+'+str(offset*step))}) if offset else node.stmt
                items.extend(run.items(body))
            return self.leaf_body(ca.Compound(items),axis,step,width)
        def chunk(n,offsets):
            self.active_width=n
            return '{size_t '+width+'='+str(n)+';'+('' if self.host else self.cfg(n))+packet(offsets)+'}'
        init=v.GEN.visit(node.init)+';'
        if count and count<=self.cap:
            return '{'+init+chunk(count,[0])+axis+'+='+str(count*step)+';}'
        if count:
            full=count//self.cap;strips=min(strips,max(1,full));group=self.cap*strips
            out='{'+init
            if full//strips:
                out+='for(;'+axis+'+'+str((group-1)*step)+'<=('+hi+');'+axis+'+='+str(group*step)+')'+chunk(self.cap,[i*self.cap for i in range(strips)])
            remaining=full%strips
            if remaining:
                out+=chunk(self.cap,[i*self.cap for i in range(remaining)])+axis+'+='+str(remaining*self.cap*step)+';'
            if count%self.cap:
                out+=chunk(count%self.cap,[0])+axis+'+='+str((count%self.cap)*step)+';'
            return out+'}'
        # Unknown trip count: one strip-mined body, no cloned full/tail body.
        cfg='size_t '+width+'=min((size_t)((('+hi+')-'+axis+')/'+str(step)+'+1),(size_t)'+str(self.cap)+');'
        self.active_width=self.cap
        if not self.host:cfg+=a.assembly('vsetvli zero, %0, e32, m'+str(self.lmul)+', ta, ma',inputs='"r"('+width+')')
        return '{'+init+'while('+axis+'<=('+hi+')){'+cfg+packet([0])+axis+'+=(int)'+width+'*'+str(step)+';}}'
    def generate(self):
        text=v.Lower.generate(self).replace('void forward_relu_bn_pool(void)','void kernel(void)')
        if self.host:
            return text.replace('#include "fusion_rvv.h"','#include "fusion_rvv.h"\n#include <string.h>\n'+prior.HOST+original.HOST),{}
        text=text.replace('#include "fusion_rvv.h"','#include <stddef.h>\n#include <stdint.h>')
        return config.configure(text,vlen=self.vlen)
