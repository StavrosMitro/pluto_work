#!/usr/bin/env python3
"""Dependence-checked unskewed unrolling and direct dynamic-strip RVV lowering.

Custom output-loop unroll-and-jam uses independent factors. Reduction unroll
duplicates complete iteration bodies, preserving per-output k/r/s order.
The full finite parameter space is catalogued; source is instantiated on demand.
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

import argparse
import copy
import csv
import gzip
import hashlib
import itertools
import json
import math
from pathlib import Path
import re
import sys

import prepare as base
sys.path.insert(0,str(_ws.resource(base.ROOT/'input_stationary')))
import ir
from lift import substitute
from budget import strip_empty_loops
from pycparser import c_ast as ca, c_parser

OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation')


def load(path):
    source=gzip.open(path,'rt').read() if str(path).endswith('.gz') else _ws.resource(Path(path)).read_text()
    clean,removed=strip_empty_loops(source)
    start=re.search(r'\bint t1\b',clean).start()
    body=clean[start:clean.rfind('}')]
    body='\n'.join(x for x in body.splitlines() if not x.lstrip().startswith('#'))
    tree=c_parser.CParser().parse('void kernel(void) {\n'+body+'\n}').ext[0].body
    return clean[:start],ir.prune(tree),removed


def jam(nodes):
    """Jam identical control skeletons of independent output copies only."""
    first=nodes[0]
    if all(isinstance(n,ca.Compound) for n in nodes):
        lengths={len(ir.children(n)) for n in nodes}
        if len(lengths)!=1:raise ValueError('Output copies have different skeletons')
        items=[]
        for group in zip(*(ir.children(n) for n in nodes)):
            merged=jam(list(group))
            items.extend(ir.children(merged) if isinstance(merged,ca.Compound) else [merged])
        return ca.Compound(items)
    if all(isinstance(n,ca.For) for n in nodes):
        headers={(ir.code(n.init) if n.init else '',ir.code(n.cond),ir.code(n.next)) for n in nodes}
        if len(headers)!=1:raise ValueError('Dependent loop bounds prevent custom jam')
        result=copy.deepcopy(first);result.stmt=jam([n.stmt for n in nodes]);return result
    if all(ir.mac(n) is not None for n in nodes):return ca.Compound(nodes)
    if all(isinstance(n,(ca.Assignment,ca.Decl,ca.EmptyStatement)) for n in nodes) and len({ir.code(n) for n in nodes})==1:
        if isinstance(first,ca.Assignment) and (not isinstance(first.lvalue,ca.ID) or first.op!='='):
            raise ValueError('Unsafe scalar assignment while jamming')
        return copy.deepcopy(first)
    raise ValueError('Unhandled output-copy skeleton '+type(first).__name__)


def custom_tree(tree,metadata,factors):
    assert metadata['mode']=='noskew','Custom unroll is restricted to unskewed sources'
    coords=metadata['final_schedule'][1:-1].split(', ')
    names={f't{i+1}':v for i,v in enumerate(coords) if v in factors}
    output_axes={'n','c'} if metadata['layout']=='flat' else {'n','c','h'} if metadata['layout']=='nchw' else {'n','h','w'}
    applied={}
    def visit(n):
        if isinstance(n,ca.Compound):n.block_items=[visit(x) for x in ir.children(n)];return n
        if not isinstance(n,ca.For):return n
        n.stmt=visit(n.stmt)
        var,lo,hi,step=ir.loop(n);axis=names.get(var);factor=factors.get(axis,1)
        if factor==1:return n
        if lo is None or step!=1:raise ValueError('Unexpected custom-unroll loop')
        if axis in output_axes:
            # Check all descendant loop bounds and guards before jamming.
            def check(child):
                if isinstance(child,ca.For) and var in ir.dependencies(child.init)|ir.dependencies(child.cond):raise ValueError('Dependent output-loop bound')
                if isinstance(child,ca.If) and var in ir.dependencies(child.cond):raise ValueError('Dependent output-loop guard')
                for _,sub in child.children():check(sub)
            check(n.stmt)
        copies=[substitute(n.stmt,{var:ca.BinaryOp('+',ca.ID(var),ca.Constant('int',str(j)))}) if j else copy.deepcopy(n.stmt) for j in range(factor)]
        main=copy.deepcopy(n)
        main.cond=ca.BinaryOp('<=',ca.ID(var),ca.BinaryOp('-',copy.deepcopy(n.cond.right),ca.Constant('int',str(factor-1))))
        main.next=ca.Assignment('+=',ca.ID(var),ca.Constant('int',str(factor)))
        main.stmt=jam(copies) if axis in output_axes else ca.Compound(copies)
        tail=copy.deepcopy(n);tail.init=None
        applied[axis]=factor
        return ca.Compound([main,tail])
    result=visit(copy.deepcopy(tree))
    assert {k:v for k,v in factors.items() if v>1}==applied,(factors,applied)
    return result


def prepare_simd(tree,layout):
    """Replace independent scalar SIMD loops by a common symbolic lane origin.

    Bounds are resolved from adjacent lbv/ubv assignments. Dynamic strips are
    subsequently inserted outside invariant-output reduction regions.
    """
    bounds=[];axes=set()
    streamed='W' if layout=='nhwc' else 'I'
    def vector(n):
        if not isinstance(n,ca.For):return False
        var,lo,hi,step=ir.loop(n);ms=ir.macs(n.stmt)
        if not ms or step!=1:return False
        for m in ms:
            for ref in (m.output,m.input,m.weight):
                for d in range(len(ref.dims)):
                    expected=int(d==len(ref.dims)-1 and ref.array in ('O',streamed))
                    if ref.coefficient(var,d)!=expected:return False
        return True
    def visit(n,env):
        if isinstance(n,ca.Compound):
            result=[];env=dict(env)
            for x in ir.children(n):
                if isinstance(x,ca.Assignment) and isinstance(x.lvalue,ca.ID) and x.lvalue.name in ('lbv','ubv') and x.op=='=':
                    env[x.lvalue.name]=substitute(x.rvalue,env);continue
                result.append(visit(x,env))
            n.block_items=result;return n
        if isinstance(n,ca.For):
            if vector(n):
                var,lo,hi,step=ir.loop(n)
                assert n.init is not None and n.cond.op=='<='
                lower=substitute(n.init.rvalue,env);upper=substitute(n.cond.right,env)
                assert not {'lbv','ubv'} & (ir.dependencies(lower)|ir.dependencies(upper))
                bounds.append((ir.code(lower),ir.code(upper),ir.dependencies(lower)|ir.dependencies(upper)))
                axes.add(var)
                return substitute(n.stmt,{var:ca.ID('di_x')})
            n.stmt=visit(n.stmt,dict(env));return n
        if isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue,dict(env))
            if n.iffalse:n.iffalse=visit(n.iffalse,dict(env))
        return n
    result=visit(copy.deepcopy(tree),{})
    assert bounds,'No recognized independent SIMD loop'
    assert len({(a,b) for a,b,_ in bounds})==1,'Different SIMD bounds require scoped lowering'
    return result,bounds[0],axes


class Emitter:
    def __init__(self,layout,lmul,host=False):
        self.layout=layout;self.m=lmul;self.host=host;self.lines=[];self.regions=0;self.peak=0
    def e(self,ind,text):self.lines.append('  '*ind+text)
    def clobber(self,reg):return ', '.join('"v'+str(i)+'"' for i in range(reg,reg+self.m))
    def load(self,ind,reg,ref):
        if self.host:self.e(ind,f'di_load(di_regs[{reg}], &{ref.text}, vl);')
        else:self.e(ind,f'asm volatile("vle32.v v{reg}, (%0)" :: "r"(&{ref.text}) : "memory", {self.clobber(reg)});')
    def store(self,ind,reg,ref):
        if self.host:self.e(ind,f'di_store(&{ref.text}, di_regs[{reg}], vl);')
        else:self.e(ind,f'asm volatile("vse32.v v{reg}, (%0)" :: "r"(&{ref.text}) : "memory");')
    def block(self,ms,ind,targets):
        temp=len(targets)*self.m;previous=None
        for mac in ms:
            operand=mac.weight if self.layout=='nhwc' else mac.input
            scalar=mac.input if self.layout=='nhwc' else mac.weight
            if operand.key!=previous:self.load(ind,temp,operand);previous=operand.key
            reg=targets[mac.output.key]
            if self.host:self.e(ind,f'di_fma(di_regs[{reg}], {scalar.text}, di_regs[{temp}], vl);')
            else:self.e(ind,f'asm volatile("vfmacc.vf v{reg}, %0, v{temp}" :: "f"({scalar.text}) : {self.clobber(reg)});')
    def nodes(self,nodes,ind,targets,bounds):
        batch=[]
        for n in nodes:
            mac=ir.mac(n)
            if mac:
                if targets is None:raise ValueError('MAC outside retained-output region')
                batch.append(mac);continue
            if batch:self.block(batch,ind,targets);batch=[]
            self.node(n,ind,targets,bounds)
        if batch:self.block(batch,ind,targets)
    def region(self,n,ind,bounds):
        ms=ir.macs(n)
        if not ms:return False
        inside=ir.defined(n)
        refs=list({m.output.key:m.output for m in ms}.values())
        if any(r.deps & inside for r in refs) or bounds[2] & inside:return False
        count=len(refs)
        if (count+1)*self.m>32:raise ir.NoFit(f'{count} output vectors +1 operand at m{self.m}')
        self.peak=max(self.peak,(count+1)*self.m);self.regions+=1
        lo,hi,_=bounds
        self.e(ind,f'for (di_x = {lo}; di_x <= ({hi}); di_x += (long)vl) {{')
        self.e(ind+1,f'size_t di_avl = (size_t)(({hi}) - di_x + 1);')
        if self.host:self.e(ind+1,'vl = di_avl < DI_HOST_VLMAX ? di_avl : DI_HOST_VLMAX;')
        else:self.e(ind+1,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma" : "=r"(vl) : "r"(di_avl));')
        targets={r.key:i*self.m for i,r in enumerate(refs)}
        for ref in refs:self.load(ind+1,targets[ref.key],ref)
        self.node(n,ind+1,targets,bounds)
        for ref in refs:self.store(ind+1,targets[ref.key],ref)
        self.e(ind,'}')
        return True
    def node(self,n,ind,targets,bounds):
        # Preserve declarations at function scope rather than hiding them in a
        # strip whose bounds may refer to surrounding schedule iterators.
        if targets is None and not isinstance(n,ca.Decl) and self.region(n,ind,bounds):return
        if isinstance(n,ca.Compound):self.nodes(ir.children(n),ind,targets,bounds)
        elif isinstance(n,ca.For):
            self.e(ind,f'for ({ir.code(n.init) if n.init else ""}; {ir.code(n.cond)}; {ir.code(n.next)}) {{')
            self.node(n.stmt,ind+1,targets,bounds);self.e(ind,'}')
        elif isinstance(n,ca.If):
            self.e(ind,'if ('+ir.code(n.cond)+') {');self.node(n.iftrue,ind+1,targets,bounds);self.e(ind,'}')
            if n.iffalse:self.e(ind,'else {');self.node(n.iffalse,ind+1,targets,bounds);self.e(ind,'}')
        elif isinstance(n,(ca.Decl,ca.Assignment,ca.UnaryOp)):self.e(ind,ir.code(n)+';')
        elif not isinstance(n,(ca.Pragma,ca.EmptyStatement)):raise ValueError('Unsupported emitted node '+type(n).__name__)


HOST_HELPERS='''
#ifndef DI_HOST_VLMAX
#define DI_HOST_VLMAX 16
#endif
static __attribute__((noinline)) void di_load(float *d,const float *s,size_t vl) { for(size_t j=0;j<vl;j++)d[j]=s[j]; }
static __attribute__((noinline)) void di_store(float *d,const float *s,size_t vl) { for(size_t j=0;j<vl;j++)d[j]=s[j]; }
static __attribute__((noinline)) void di_fma(float *d,float s,const float *v,size_t vl) { for(size_t j=0;j<vl;j++)d[j]=__builtin_fmaf(s,v[j],d[j]); }
'''

