#!/usr/bin/env python3
"""Shared AST helpers; the default CLI emits assembly via asm_flow.py.

The original intrinsic lowering below is retained for historical checks and
as a typed operation IR for the assembly packet allocator. Its old CLI runs
only with --legacy-intrinsics. Active vector code has no intrinsic wrappers.
"""
import argparse
import copy
import json
from pathlib import Path
import re
import shutil

import sympy as sp
from pycparser import c_ast as ca, c_generator

import run

HERE = Path(__file__).resolve().parent
GEN = c_generator.CGenerator()


class Unsupported(ValueError): pass


def nodes(node, kind):
    result = []
    class V(ca.NodeVisitor):
        def generic_visit(self, n):
            if isinstance(n, kind): result.append(n)
            super().generic_visit(n)
    V().visit(node)
    return result


def index(node):
    if isinstance(node, ca.ID): return sp.Symbol(node.name, integer=True)
    if isinstance(node, ca.Constant): return sp.Integer(int(node.value))
    if isinstance(node, ca.UnaryOp) and node.op in ('+','-'):
        return index(node.expr)*(1 if node.op=='+' else -1)
    if isinstance(node, ca.BinaryOp):
        a,b=index(node.left),index(node.right)
        if node.op=='+':return a+b
        if node.op=='-':return a-b
        if node.op=='*':return a*b
        if node.op=='/':return sp.floor(a/b)
    raise Unsupported('Unsupported subscript '+GEN.visit(node))


def ref(node):
    dims=[]
    while isinstance(node,ca.ArrayRef):dims.insert(0,node.subscript);node=node.name
    if not isinstance(node,ca.ID):raise Unsupported('Indirect array')
    return node.name,dims


def loop_info(node):
    var=run.iterator(node)
    lo=node.init.decls[0].init if isinstance(node.init,ca.DeclList) else node.init.rvalue
    if not isinstance(node.cond,ca.BinaryOp) or node.cond.op not in ('<','<='):
        raise Unsupported('Loop condition')
    hi=GEN.visit(node.cond.right)
    if node.cond.op=='<':hi='('+hi+')-1'
    if isinstance(node.next,ca.UnaryOp) and node.next.op in ('p++','++'):step=1
    elif isinstance(node.next,ca.Assignment) and node.next.op=='+=':step=int(node.next.rvalue.value)
    else:raise Unsupported('Loop step')
    if step<=0:raise Unsupported('Non-increasing loop')
    return var,GEN.visit(lo),hi,step


class Packet:
    def __init__(self, owner, axis, step, vl):
        self.owner,self.axis,self.step,self.vl=owner,axis,step,vl
        self.lines=[];self.cache={};self.loads={};self.reductions=0;self.stores=0
    def emit(self,typ,expression):
        name=self.owner.name('v')
        self.lines.append(f'{typ} {name}={expression};')
        return name
    def stride(self,node):
        array,dims=ref(node);shape,typ=self.owner.arrays[array]
        offset=sp.Integer(0)
        for dim,size in zip(dims,shape):offset=offset*size+index(dim)
        var=sp.Symbol(self.axis,integer=True)
        value=sp.simplify(offset.subs(var,var+self.step)-offset)
        if not value.is_Integer and self.step>1:
            q=sp.Dummy('lane',integer=True)
            possibilities=[sp.simplify(value.subs(var,self.step*q+r)) for r in range(self.step)]
            if all(v.is_Integer and v==possibilities[0] for v in possibilities):
                value=possibilities[0]
        if not value.is_Integer:raise Unsupported('Nonconstant lane stride '+GEN.visit(node))
        return int(value)*4
    def scalar(self,node):
        return self.axis not in run.names(node)
    def typ(self,node):
        if isinstance(node,ca.ArrayRef):return self.owner.arrays[ref(node)[0]][1]
        if isinstance(node,ca.Constant):
            if node.type in ('float','double'):
                return 'f' if node.value.lower().endswith('f') else 'd'
            return 'i'
        if isinstance(node,ca.Cast):
            names=node.to_type.type.type.names
            return 'f' if names==['float'] else 'i'
        if isinstance(node,ca.UnaryOp):return self.typ(node.expr)
        if isinstance(node,ca.TernaryOp):
            ts={self.typ(node.iftrue),self.typ(node.iffalse)}
            return 'd' if 'd'in ts else 'f' if 'f'in ts else 'i'
        if isinstance(node,ca.BinaryOp):
            if node.op in ('<','<=','>','>=','==','!=','&&','||'):return 'm'
            ts={self.typ(node.left),self.typ(node.right)}
            return 'd' if 'd'in ts else 'f' if 'f'in ts else 'i'
        raise Unsupported('Expression type '+GEN.visit(node))
    def value(self,node,want=None):
        typ=want or self.typ(node);key=(GEN.visit(node),typ)
        if key in self.cache:return self.cache[key]
        if self.scalar(node):
            if typ=='m':
                a=self.emit('fv',f'f_splat(({GEN.visit(node)})?1.0f:0.0f,{self.vl})')
                z=self.emit('fv',f'f_splat(0.0f,{self.vl})')
                result=self.emit('mv',f'f_ne({a},{z},{self.vl})')
            else:
                if typ not in ('i','f'):raise Unsupported('FP64 vector arithmetic')
                result=self.emit(typ+'v',f'{typ}_splat(({"float" if typ=="f" else "int32_t"})({GEN.visit(node)}),{self.vl})')
        elif isinstance(node,ca.ArrayRef):
            stride=self.stride(node)
            if stride==0:
                result=self.emit(typ+'v',f'{typ}_splat({GEN.visit(node)},{self.vl})')
            else:
                result=self.loads.get(key)
                if result is None:
                    result=self.emit(typ+'v',f'{typ}_load(&{GEN.visit(node)},{stride},{self.vl})')
                    self.loads[key]=result
        elif isinstance(node,ca.BinaryOp):
            if node.op in ('&&','||'):
                a,b=self.value(node.left,'m'),self.value(node.right,'m')
                result=self.emit('mv',f'm_{"and" if node.op=="&&" else "or"}({a},{b},{self.vl})')
            elif node.op in ('<','<=','>','>=','==','!='):
                a,b=self.value(node.left,'f'),self.value(node.right,'f')
                op={'<':'lt','<=':'le','>':'gt','>=':'ge','==':'eq','!=':'ne'}[node.op]
                result=self.emit('mv',f'f_{op}({a},{b},{self.vl})')
            elif node.op in ('+','-','*','/') and typ=='f':
                if self.typ(node)=='d':raise Unsupported('FP64 vector arithmetic')
                a,b=self.value(node.left,'f'),self.value(node.right,'f')
                op={'+':'add','-':'sub','*':'mul','/':'div'}[node.op]
                result=self.emit('fv',f'f_{op}({a},{b},{self.vl})')
            else:raise Unsupported('Vector arithmetic '+node.op)
        elif isinstance(node,ca.TernaryOp):
            m=self.value(node.cond,'m');yes=self.value(node.iftrue,typ);no=self.value(node.iffalse,typ)
            result=self.emit(typ+'v',f'{typ}_sel({no},{yes},{m},{self.vl})')
        elif isinstance(node,ca.UnaryOp) and node.op=='-' and typ=='f':
            a=self.value(node.expr,'f');z=self.emit('fv',f'f_splat(0.0f,{self.vl})')
            result=self.emit('fv',f'f_sub({z},{a},{self.vl})')
        else:raise Unsupported('Vector expression '+GEN.visit(node))
        self.cache[key]=result
        return result
    def assignment(self,node):
        if not isinstance(node.lvalue,ca.ArrayRef):raise Unsupported('Non-array statement')
        name,_=ref(node.lvalue);typ=self.owner.arrays[name][1]
        target=GEN.visit(node.lvalue);stride=self.stride(node.lvalue)
        # Reject intra-statement recurrences other than the explicit += seed.
        for a in nodes(node.rvalue,ca.ArrayRef):
            try:array,_=ref(a)
            except Unsupported:continue
            if array==name and GEN.visit(a)!=target:
                raise Unsupported('Cross-lane recurrence')
        value=self.value(node.rvalue,typ)
        if stride==0:
            if node.op!='+=' or typ!='f':raise Unsupported('Invariant non-reduction destination')
            self.lines.append(f'{target}=f_red({value},{target},{self.vl});')
            self.reductions+=1
        else:
            if node.op=='+=':
                old=self.value(node.lvalue,typ)
                value=self.emit('fv',f'f_add({old},{value},{self.vl})')
            elif node.op!='=':raise Unsupported('Assignment '+node.op)
            self.lines.append(f'{typ}_store(&{target},{stride},{value},{self.vl});')
            self.stores+=1
        self.cache={};self.loads={}
        if stride!=0:self.cache[(target,typ)]=value


class Lower:
    def __init__(self,ast):
        self.ast=ast;self.serial=0;self.rows=[];self.arrays={}
        for d in ast.ext:
            if not isinstance(d,ca.Decl) or not isinstance(d.type,ca.ArrayDecl):continue
            shape=[];t=d.type
            while isinstance(t,ca.ArrayDecl):shape.append(int(t.dim.value));t=t.type
            self.arrays[d.name]=(shape,'f' if t.type.names==['float'] else 'i')
    def name(self,prefix):
        self.serial+=1;return 'rv_'+prefix+str(self.serial)
    def packet(self,statements,axis,step,vl):
        p=Packet(self,axis,step,vl)
        for s in statements:
            if isinstance(s,ca.EmptyStatement):continue
            if not isinstance(s,ca.Assignment):raise Unsupported('Unsupported leaf statement')
            p.assignment(s)
        self.rows.append(dict(axis=axis,step=step,ordered_reductions=p.reductions,stores=p.stores,
                              source=[GEN.visit(x) for x in statements if not isinstance(x,ca.EmptyStatement)]))
        return '{\n'+'\n'.join(p.lines)+'\n}'
    def leaf_body(self,node,axis,step,vl):
        items=run.items(node);result=[];pending=[]
        def flush():
            if pending:result.append(self.packet(pending,axis,step,vl));pending.clear()
        for child in items:
            if isinstance(child,(ca.Assignment,ca.EmptyStatement)):pending.append(child);continue
            flush()
            if not isinstance(child,ca.If):raise Unsupported('Leaf control flow')
            if axis not in run.names(child.cond):
                branch=self.leaf_body(child.iftrue,axis,step,vl)
                result.append('if('+GEN.visit(child.cond)+'){\n'+branch+'\n}')
                if child.iffalse:raise Unsupported('Else control flow')
                continue
            # The observed FLAT pooling guards select odd x positions.
            cond=GEN.visit(child.cond)
            allowed=re.sub(r'[\s()]','',cond)==axis+'+1%2==0'
            if not allowed or step!=1 or child.iffalse:
                raise Unsupported('Unsupported lane-dependent guard '+cond)
            begin,end,width,saved=self.name('odd'),self.name('end'),self.name('vl'),self.name('saved')
            result.append('{\n'+f'int {saved}={axis};int {end}={axis}+(int){vl}-1;\n'
                +f'for(int {begin}={axis}+(({axis}%2)==0);{begin}<={end};){{\n'
                +f'size_t {width}=f_vl((size_t)(({end}-{begin})/2+1));{axis}={begin};\n'
                +self.leaf_body(child.iftrue,axis,2,width)+'\n'
                +f'{begin}+=2*(int){width};}}\n{axis}={saved};\n}}')
        flush();return '\n'.join(result)
    def for_loop(self,node):
        axis,lo,hi,step=loop_info(node)
        if nodes(node.stmt,ca.For):
            return f'for({GEN.visit(node.init)};{GEN.visit(node.cond)};{GEN.visit(node.next)})'+self.statement(node.stmt)
        before=len(self.rows);serial=self.serial
        try:
            if nodes(node.stmt,ca.FuncCall):raise Unsupported('Scalar function/finalization')
            vl=self.name('vl')
            body=self.leaf_body(node.stmt,axis,step,vl)
            # Preserve the visible scalar iterator's value after the loop.
            if isinstance(node.init,ca.DeclList):init=GEN.visit(node.init)
            else:init=GEN.visit(node.init)
            text='{\n'+f'{init};\nwhile({axis}<=({hi})){{\n'
            text+=f'size_t {vl}=f_vl((size_t)((({hi})-{axis})/{step}+1));\n'+body+'\n'
            text+=f'{axis}+=(int){vl}*{step};\n}}\n}}'
            return text
        except Unsupported as e:
            del self.rows[before:];self.serial=serial
            self.rows.append(dict(axis=axis,scalar_fallback=str(e),source=GEN.visit(node.stmt)))
            return GEN.visit(node)
    def statement(self,node):
        if isinstance(node,ca.Compound):return '{\n'+'\n'.join(self.statement(x) for x in node.block_items or [])+'\n}'
        if isinstance(node,ca.For):return self.for_loop(node)
        if isinstance(node,ca.If):
            out='if('+GEN.visit(node.cond)+')'+self.statement(node.iftrue)
            if node.iffalse:out+='else '+self.statement(node.iffalse)
            return out
        if isinstance(node,ca.Decl):return GEN.visit(node)+';'
        if isinstance(node,ca.Pragma):return ''
        return GEN.visit(node)+('' if isinstance(node,ca.EmptyStatement) else ';')
    def generate(self):
        fn=run.function(self.ast)
        globals_='\n'.join(GEN.visit(x)+';' for x in self.ast.ext if not isinstance(x,ca.FuncDef))
        body=self.statement(fn.body)
        return '#include <math.h>\n#include "fusion_rvv.h"\n'+'''#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
'''+globals_+'\nvoid forward_relu_bn_pool(void)\n'+body+'\n'


def generate(source,target):
    tree=run.parse(source.read_text());lower=Lower(tree)
    target.parent.mkdir(parents=True,exist_ok=True)
    target.write_text(lower.generate())
    shutil.copyfile(HERE/'fusion_rvv.h',target.parent/'fusion_rvv.h')
    meta=dict(source=str(source.relative_to(run.ROOT)),source_sha256=run.sha(source),
              output_sha256=run.sha(target),header_sha256=run.sha(target.parent/'fusion_rvv.h'),
              generator_sha256=run.sha(Path(__file__)),lmul=1,unrolled=False,
              floating_point='separate FP32 multiply/add; ordered reductions; scalar sqrt/finalization',
              sites=lower.rows,vectorized_packets=sum('scalar_fallback'not in r for r in lower.rows),
              scalar_fallbacks=sum('scalar_fallback'in r for r in lower.rows),
              numerical_validation='pending',fpga_executed=False)
    run.write(target.with_suffix('.json'),meta)
    return meta


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--layouts',nargs='+',default=['NCHW','FLAT','NHWC'])
    args=p.parse_args();cases=json.loads((HERE/'cases.json').read_text());rows=[]
    for c in cases:
        if c['layout']not in args.layouts:continue
        source=run.ROOT/c['directory']/'tiled.c'
        assert c['tiled_numerical_validation']=='PASS' and run.sha(source)==c['tiled_sha256']
        target=source.parent/'rvv/simple.c';m=generate(source,target)
        rows.append(dict(layout=c['layout'],variant=c['variant'],directory=c['directory'],
                         source=str(target.relative_to(run.ROOT)),metadata=m))
        print(c['layout'],c['variant'],'packets',m['vectorized_packets'],'fallbacks',m['scalar_fallbacks'],flush=True)
    run.write(HERE/'RVV.json',rows)


if __name__=='__main__':
    import subprocess
    import sys
    if '--legacy-intrinsics' in sys.argv:
        sys.argv.remove('--legacy-intrinsics');main()
    else:
        raise SystemExit(subprocess.call([sys.executable,'-B',str(HERE/'asm_flow.py'),'simple']+sys.argv[1:]))
