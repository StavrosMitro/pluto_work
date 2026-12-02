"""Structured RVV configuration motion and a source-level instruction census.

Inline assembly is preserved as opaque calls while C control flow is parsed.
No source regex is used to interchange loops or move memory instructions.
"""
import copy
from collections import Counter
import re
from pycparser import c_ast as ca
import run
import vectorize as v
import asm_backend as a

TYPEDEFS='typedef unsigned long size_t;typedef long ptrdiff_t;typedef int int32_t;\n'

def fixed_config(m,width,policy):
    assert 0 < width
    if width<=31:
        return a.assembly(f'vsetivli zero, {width}, e32, m{m}, {policy}, ma')
    return a.assembly(f'vsetvli zero, %0, e32, m{m}, {policy}, ma',
        inputs='"r"((size_t)'+str(width)+')')

def split_top(text,delimiter):
    parts=[];start=0;depth=0;quote=False;escape=False
    for i,ch in enumerate(text):
        if quote:
            if escape:escape=False
            elif ch=='\\':escape=True
            elif ch=='"':quote=False
        elif ch=='"':quote=True
        elif ch in '([':depth+=1
        elif ch in ')]':depth-=1
        elif ch==delimiter and depth==0:parts.append(text[start:i]);start=i+1
    parts.append(text[start:]);return parts

def extract(source):
    sites=[];out=[];pos=0
    for match in re.finditer(r'\basm\s+volatile\s*\(',source):
        if match.start()<pos:continue
        out.append(source[pos:match.start()]);depth=1;i=match.end();quote=False;escape=False
        while depth:
            ch=source[i]
            if quote:
                if escape:escape=False
                elif ch=='\\':escape=True
                elif ch=='"':quote=False
            elif ch=='"':quote=True
            elif ch=='(':depth+=1
            elif ch==')':depth-=1
            i+=1
        while source[i].isspace():i+=1
        assert source[i]==';';i+=1
        raw=source[match.start():i];parts=split_top(source[match.end():i-2],':')
        ins=re.match(r'\s*"((?:\\.|[^"\\])*)"',parts[0])[1]
        site=dict(raw=raw,ins=ins,cfg=None,output=None,avl=None)
        m=re.match(r'vset(?:i)?vli (?:%0|zero), (?:%1|(\d+)), e32, m(\d+), (ta|tu), ma',ins)
        constant_register=re.fullmatch(r'vsetvli zero, %0, e32, m(\d+), (ta|tu), ma',ins)
        if constant_register:
            operand=parts[2].strip()
            constant=re.fullmatch(r'"r"\(\(size_t\)(\d+)\)',operand)
            if constant:
                site['policy']=constant_register[2]
                site['cfg']=(int(constant_register[1]),int(constant[1]),constant_register[2])
            else:
                site['policy']=constant_register[2]
                site['avl']=operand[operand.index('(')+1:operand.rindex(')')]
                expr=run.parse(TYPEDEFS+'void f(){int avl;avl='+site['avl']+';}')
                site['avl_ast']=run.function(expr).body.block_items[-1].rvalue
        elif m:
            site['policy']=m[3]
            if m[1]:site['cfg']=(int(m[2]),int(m[1]),m[3])
            else:
                site['output']=re.search(r'\((\w+)\)',parts[1])[1]
                operand=parts[2].strip();site['avl']=operand[operand.index('(')+1:operand.rindex(')')]
                expr=run.parse(TYPEDEFS+'void f(){int avl;avl='+site['avl']+';}')
                site['avl_ast']=run.function(expr).body.block_items[-1].rvalue
        sites.append(site);out.append('rvv_opaque_'+str(len(sites)-1)+'();');pos=i
    out.append(source[pos:]);tree=run.parse(TYPEDEFS+''.join(out))
    return tree,sites

def opaque(node):
    if isinstance(node,ca.FuncCall) and isinstance(node.name,ca.ID) and node.name.name.startswith('rvv_opaque_'):
        return int(node.name.name[len('rvv_opaque_'):])
    return None

def integer(node):
    if isinstance(node,ca.Cast):return integer(node.expr)
    try:
        x=v.index(node)
        return int(x) if x.is_Integer else None
    except (v.Unsupported,ValueError):return None

def restore(tree,sites):
    headers='''#include <math.h>
#include <stddef.h>
#include <stdint.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
'''
    text='\n'.join(v.GEN.visit(n)+('' if isinstance(n,ca.FuncDef) else ';') for n in tree.ext if not isinstance(n,ca.Typedef))
    return headers+re.sub(r'rvv_opaque_(\d+)\(\);',lambda m:sites[int(m[1])]['raw'],text)+'\n'

def configure(source,vlen=512):
    tree,sites=extract(source);normalized=0;removed=0;hoisted=0
    def normalize(n):
        nonlocal normalized
        site_id=opaque(n)
        if site_id is not None:
            s=sites[site_id]
            if s['avl'] is not None:
                avl=integer(s['avl_ast'])
                if avl is not None:
                    width=min(avl,vlen*s['m']//32) if 'm'in s else min(avl,vlen*int(re.search(r'e32, m(\d+)',s['ins'])[1])//32)
                    m=int(re.search(r'e32, m(\d+)',s['ins'])[1]);policy=s.get('policy','ta');s['cfg']=(m,width,policy)
                    s['raw']=fixed_config(m,width,policy)
                    s['ins']=f'vsetivli zero, {width}, e32, m{m}, {policy}, ma';s['avl']=None
                    normalized+=1
                    return ca.Compound([ca.Assignment('=',ca.ID(s['output']),ca.Constant('int',str(width))),n])
            return n
        for field in n.__slots__:
            if field in ('coord','__weakref__'):continue
            x=getattr(n,field,None)
            if isinstance(x,ca.Node):setattr(n,field,normalize(x))
            elif isinstance(x,list):setattr(n,field,[normalize(y) if isinstance(y,ca.Node) else y for y in x])
        return n
    normalize(tree)
    def properties(node):
        configs=set();barrier=False;vector=False
        def visit(n):
            nonlocal barrier,vector
            i=opaque(n)
            if i is not None:
                s=sites[i]
                if s['cfg'] is not None:configs.add(s['cfg'])
                elif s['avl'] is not None:barrier=True
                else:vector=True
                return
            if isinstance(n,ca.FuncCall) and n.name.name not in ('min','max','floord','ceild'):
                barrier=True
            for _,c in n.children():visit(c)
        visit(node);return configs,barrier,vector
    def first_dominated(node,configured=False):
        i=opaque(node)
        if i is not None:
            if sites[i]['cfg'] is not None:return True,True
            return configured,configured
        if isinstance(node,ca.Compound):
            for child in node.block_items or []:
                okay,configured=first_dominated(child,configured)
                if not okay:return False,configured
            return True,configured
        if isinstance(node,(ca.For,ca.While)):
            okay,_=first_dominated(node.stmt,configured);return okay,configured
        if isinstance(node,ca.If):
            a1,s1=first_dominated(node.iftrue,configured)
            a2,s2=first_dominated(node.iffalse,configured) if node.iffalse else (True,configured)
            return a1 and a2,s1 and s2
        return True,configured
    def cfg_call(cfg):
        m,width,policy=cfg;sites.append(dict(raw=fixed_config(m,width,policy),
            ins=f'vsetivli zero, {width}, e32, m{m}, {policy}, ma',cfg=cfg,output=None,avl=None,policy=policy))
        return ca.FuncCall(ca.ID('rvv_opaque_'+str(len(sites)-1)),None)
    def motion(node,state):
        nonlocal removed,hoisted
        i=opaque(node)
        if i is not None:
            s=sites[i]
            if s['cfg'] is not None:
                if state==s['cfg']:removed+=1;return ca.EmptyStatement(),state
                return node,s['cfg']
            return node,None if s['avl'] is not None else state
        if isinstance(node,ca.Compound):
            result=[]
            for child in node.block_items or []:
                child,state=motion(child,state)
                if not isinstance(child,ca.EmptyStatement):result.append(child)
            node.block_items=result;return node,state
        if isinstance(node,(ca.For,ca.While)):
            configs,barrier,vector=properties(node.stmt)
            if not barrier and len(configs)==1 and first_dominated(node.stmt)[0]:
                cfg=next(iter(configs));prefix=[];exit_state=state
                if state!=cfg:
                    # Do not introduce a configuration on a zero-trip path.
                    # Evaluate the original initializer once, before the guard.
                    if not isinstance(node,ca.For):
                        node.stmt,_=motion(node.stmt,None);return node,None
                    init=node.init
                    if isinstance(init,ca.DeclList):prefix.extend(init.decls)
                    elif init:prefix.append(init)
                    node.init=None
                    prefix.append(ca.If(copy.deepcopy(node.cond),cfg_call(cfg),None));hoisted+=1
                    exit_state=None
                node.stmt,_=motion(node.stmt,cfg)
                return ca.Compound(prefix+[node]),exit_state
            # Unknown back-edge state: a first-iteration fact cannot justify
            # removing a configuration required by subsequent iterations.
            entry=state if not barrier and (not configs or configs=={state}) else None
            node.stmt,end=motion(node.stmt,entry)
            return node,state if end==state and not barrier else None
        if isinstance(node,ca.If):
            node.iftrue,s1=motion(node.iftrue,state)
            if node.iffalse:node.iffalse,s2=motion(node.iffalse,state)
            else:s2=state
            return node,s1 if s1==s2 else None
        if any(isinstance(x,ca.FuncCall) and opaque(x) is None and x.name.name not in ('min','max','floord','ceild') for x in v.nodes(node,ca.FuncCall)):
            return node,None
        return node,state
    fn=run.function(tree)
    # Bottom-up passes expose larger uniform parent loops after inner motion.
    for _ in range(3):fn.body,_=motion(fn.body,None)
    return restore(tree,sites),dict(constant_configurations_normalized=normalized,
        redundant_config_sites_removed=removed,uniform_loop_configurations_hoisted=hoisted)

class Census:
    def __init__(self,source,vlen=512):
        self.tree,self.sites=extract(source);self.vlen=vlen;self.counts=Counter();self.env={};self.cfg=None
    def value(self,n):
        if n is None:return None
        if isinstance(n,ca.ID):return self.env[n.name]
        if isinstance(n,ca.Constant):return int(re.sub(r'[uUlL]+$','',n.value),0)
        if isinstance(n,ca.Cast):return self.value(n.expr)
        if isinstance(n,ca.UnaryOp):
            x=self.value(n.expr)
            if n.op=='-':return -x
            if n.op=='+':return x
            if n.op=='!':return int(not x)
        if isinstance(n,ca.BinaryOp):
            x,y=self.value(n.left),self.value(n.right)
            return {'+':lambda:x+y,'-':lambda:x-y,'*':lambda:x*y,'/':lambda:int(x/y),'%':lambda:x-int(x/y)*y,
                '<':lambda:int(x<y),'<=':lambda:int(x<=y),'>':lambda:int(x>y),'>=':lambda:int(x>=y),
                '==':lambda:int(x==y),'!=':lambda:int(x!=y),'&&':lambda:int(bool(x) and bool(y)),'||':lambda:int(bool(x) or bool(y))}[n.op]()
        if isinstance(n,ca.FuncCall):
            xx=[self.value(x) for x in n.args.exprs]
            return {'min':min,'max':max,'floord':lambda x:x[0]//x[1],'ceild':lambda x:-(-x[0]//x[1])}[n.name.name](xx)
        raise ValueError(v.GEN.visit(n))
    def control_deps(self,node):
        result=set()
        def visit(n):
            i=opaque(n)
            if i is not None:
                if self.sites[i]['avl'] is not None:result.update(run.names(self.sites[i]['avl_ast']))
                return
            if isinstance(n,ca.Assignment):
                if isinstance(n.lvalue,ca.ID):result.update(run.names(n.rvalue))
                return
            if isinstance(n,ca.Decl):
                if n.init:result.update(run.names(n.init))
                return
            if isinstance(n,(ca.For,ca.While)):
                result.update(run.names(n.cond));visit(n.stmt)
                if isinstance(n,ca.For) and n.init:visit(n.init)
                return
            if isinstance(n,ca.If):
                result.update(run.names(n.cond));visit(n.iftrue)
                if n.iffalse:visit(n.iffalse)
                return
            for _,child in n.children():visit(child)
        visit(node);return result
    def execute(self,n):
        if n is None:return
        i=opaque(n)
        if i is not None:
            s=self.sites[i]
            if s['cfg'] is not None:self.cfg=s['cfg'];self.counts['vset']+=1
            elif s['avl'] is not None:
                m=int(re.search(r'e32, m(\d+)',s['ins'])[1]);vl=min(self.value(s['avl_ast']),self.vlen*m//32)
                self.env[s['output']]=vl;self.cfg=(m,vl,s.get('policy','ta'));self.counts['vset']+=1
            else:
                for ins in re.split(r'\\n\\t',s['ins']):
                    op=ins.split()[0];self.counts[op]+=1
                    if op.startswith(('vle','vlse','vse','vsse')):
                        self.counts['vector_memory_bytes']+=4*self.cfg[1]
            return
        if isinstance(n,ca.Compound):
            for c in n.block_items or []:self.execute(c)
        elif isinstance(n,ca.DeclList):
            for c in n.decls:self.execute(c)
        elif isinstance(n,ca.Decl):
            if n.init and not isinstance(n.type,ca.ArrayDecl):self.env[n.name]=self.value(n.init)
        elif isinstance(n,ca.Assignment):
            if isinstance(n.lvalue,ca.ID):
                x=self.value(n.rvalue);name=n.lvalue.name
                self.env[name]=x if n.op=='=' else self.env[name]+x
            else:self.counts['scalar_assignment']+=1
            if v.nodes(n,ca.FuncCall):self.counts['sqrtf']+=sum(x.name.name=='sqrtf' for x in v.nodes(n,ca.FuncCall))
        elif isinstance(n,ca.If):self.execute(n.iftrue if self.value(n.cond) else n.iffalse)
        elif isinstance(n,ca.For):
            self.execute(n.init)
            if n.next is None:
                iterations=0
                while self.value(n.cond):
                    self.execute(n.stmt);iterations+=1
                    if iterations>100000:raise RuntimeError('Unexpected body-stepped census loop')
                return
            name=n.next.expr.name if isinstance(n.next,ca.UnaryOp) else n.next.lvalue.name
            start=self.env[name];end=self.value(n.cond.right);left=self.value(n.cond.left)
            step=1 if isinstance(n.next,ca.UnaryOp) else self.value(n.next.rvalue)
            count=max(0,(end-left-int(n.cond.op=='<'))//step+1)
            if count and name not in self.control_deps(n.stmt):
                before=Counter(self.counts);self.execute(n.stmt);delta=self.counts-before
                self.counts.update({k:c*(count-1) for k,c in delta.items()})
                self.env[name]=start+count*step
            else:
                for k in range(count):self.env[name]=start+k*step;self.execute(n.stmt)
                self.env[name]=start+count*step
        elif isinstance(n,ca.While):
            loops=0
            while self.value(n.cond):
                self.execute(n.stmt);loops+=1
                if loops>100000:raise RuntimeError('Unexpected census loop')
        elif isinstance(n,ca.UnaryOp) and n.op in ('p++','++'):self.env[n.expr.name]+=1
        elif isinstance(n,(ca.EmptyStatement,ca.Pragma)):pass
        else:raise ValueError(type(n).__name__)
    def run(self):
        self.execute(run.function(self.tree).body)
        return dict(self.counts)
