#!/usr/bin/env python3
"""Assembly-only multidimensional register-blocking CLI.

The default CLI dispatches all maximal blocks to asm_flow.py. The old U2/U4
intrinsic transforms below are retained for historical numerical regression;
their CLI requires --legacy-intrinsics explicitly.
"""
import argparse
import copy
import json
from pathlib import Path
import shutil

from pycparser import c_ast as ca
import sympy as sp
import run
import vectorize as v

HERE=Path(__file__).resolve().parent

def shifted(node,axis,offset):
    result=copy.deepcopy(node)
    if not offset:return result
    def change(n):
        for field in n.__slots__:
            if field in ('coord','__weakref__'):continue
            value=getattr(n,field,None)
            if isinstance(value,ca.ID) and value.name==axis:
                setattr(n,field,ca.BinaryOp('+',ca.ID(axis),ca.Constant('int',str(offset))))
            elif isinstance(value,ca.Node):change(value)
            elif isinstance(value,list):
                for i,x in enumerate(value):
                    if isinstance(x,ca.ID) and x.name==axis:
                        value[i]=ca.BinaryOp('+',ca.ID(axis),ca.Constant('int',str(offset)))
                    elif isinstance(x,ca.Node):change(x)
    change(result);return result

def body_assignments(node):
    result=[]
    class Visit(ca.NodeVisitor):
        def visit_For(self,n):self.visit(n.stmt)
        def visit_Assignment(self,n):result.append(n)
    Visit().visit(node);return result

def pure_mac(node):
    assignments=body_assignments(node)
    return bool(assignments) and all(a.op=='+=' and run.array_name(a.lvalue)=='O' for a in assignments)

def jam(copies,axis):
    """Only common, target-independent loop headers in pure MAC trees."""
    first=copies[0]
    if all(isinstance(x,ca.Compound) for x in copies):
        lists=[x.block_items or [] for x in copies]
        if len(set(map(len,lists)))==1:
            merged=[]
            for items in zip(*lists):
                part=jam(list(items),axis)
                # These scopes were created by this pass and contain no local
                # declarations. Flatten them so the common leaf stays SIMD.
                if isinstance(part,ca.Compound):merged.extend(part.block_items or [])
                else:merged.append(part)
            return ca.Compound(merged)
    if all(isinstance(x,ca.For) for x in copies) and pure_mac(first):
        headers=[tuple(v.GEN.visit(y) for y in (x.init,x.cond,x.next)) for x in copies]
        if len(set(headers))==1 and all(axis not in run.names(x) for x in (first.init,first.cond,first.next)):
            out=copy.deepcopy(first);out.stmt=jam([x.stmt for x in copies],axis);return out
    return ca.Compound(copies)

def transform(tree,layout,factor):
    candidates={};notes=[]
    def discover(n,loops):
        if isinstance(n,ca.For):loops=loops+[n]
        if isinstance(n,ca.Assignment) and n.op=='+=' and run.array_name(n.lvalue)=='O':
            dims=v.ref(n.lvalue)[1]
            logical=dims[-2] if layout=='NCHW' else dims[1] if layout=='FLAT' else dims[-1]
            matches=[l for l in loops[:-1] if run.iterator(l) in run.names(logical)]
            if matches:
                target=matches[-1];axis=run.iterator(target)
                try:
                    var,lo,hi,step=v.loop_info(target)
                    if step!=1:raise v.Unsupported('Nonunit output loop')
                    symbol=sp.Symbol(axis,integer=True)
                    if sp.diff(v.index(logical),symbol)!=1:raise v.Unsupported('Nonunit output coordinate')
                    # Every write must be per-output, or a known BN += reduction.
                    invariant=[]
                    for a in body_assignments(target.stmt):
                        if not isinstance(a.lvalue,ca.ArrayRef):raise v.Unsupported('Scalar body assignment')
                        name,adims=v.ref(a.lvalue)
                        if axis not in run.names(a.lvalue):
                            if name not in ('bn_sum','bn_sqsum') or a.op!='+=':
                                raise v.Unsupported('Shared write '+v.GEN.visit(a.lvalue))
                            invariant.append(a)
                        elif not any(sp.diff(v.index(d),symbol)==1 for d in adims):
                            raise v.Unsupported('Noninjective write')
                    # Multiple shared updates may have ordering across phases.
                    candidates[id(target)]=(axis,len(invariant)<=1,lo,hi)
                except v.Unsupported as e:
                    notes.append(dict(axis=axis,skipped=str(e)))
        for _,child in n.children():discover(child,loops)
    discover(run.function(tree).body,[])
    def rewrite(n):
        if isinstance(n,ca.For) and id(n) in candidates:
            axis,can_jam,lo,hi=candidates[id(n)]
            copies=[shifted(n.stmt,axis,i) for i in range(factor)]
            main=copy.deepcopy(n)
            main.cond.right=ca.BinaryOp('-',copy.deepcopy(n.cond.right),ca.Constant('int',str(factor-1)))
            main.next=ca.Assignment('+=',ca.ID(axis),ca.Constant('int',str(factor)))
            main.stmt=jam(copies,axis) if can_jam else ca.Compound(copies)
            tail=copy.deepcopy(n);tail.init=ca.Assignment('=',ca.ID(axis),ca.ID(axis))
            notes.append(dict(axis=axis,factor=factor,logical_axis='y' if layout=='NCHW' else 'k',
                jammed_pure_mac=can_jam,lower=lo,upper=hi,cleanup=True))
            if isinstance(n.init,ca.DeclList):
                declaration=copy.deepcopy(n.init.decls[0]);main.init=ca.Assignment('=',ca.ID(axis),copy.deepcopy(declaration.init))
                return ca.Compound([declaration,main,tail])
            return ca.Compound([main,tail])
        for field in n.__slots__:
            if field in ('coord','__weakref__'):continue
            value=getattr(n,field,None)
            if isinstance(value,ca.Node):setattr(n,field,rewrite(value))
            elif isinstance(value,list):setattr(n,field,[rewrite(x) if isinstance(x,ca.Node) else x for x in value])
        return n
    rewrite(tree);return notes

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--factors',nargs='+',type=int,choices=[2,4],default=[2,4])
    p.add_argument('--checks',type=Path,default=run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116/rvv/CHECKS.json')
    a=p.parse_args();checks=json.loads(a.checks.read_text());rows=[]
    assert checks['passed']==checks['total']==12,'Simple RVV must pass first'
    for c in json.loads((HERE/'RVV.json').read_text()):
        source=run.ROOT/c['directory']/'tiled.c';baseline=run.ROOT/c['source']
        check=next(x for x in checks['checks'] if x['layout']==c['layout'] and x['variant']==c['variant'])
        assert check['status']=='PASS' and run.sha(baseline)==check['source_sha256']
        assert run.sha(baseline.parent/'fusion_rvv.h')==check['header_sha256']
        assert run.sha(source)==c['metadata']['source_sha256']
        for factor in a.factors:
            tree=run.parse(source.read_text());notes=transform(tree,c['layout'],factor)
            lower=v.Lower(tree);target=baseline.parent/('u'+str(factor)+'.c')
            target.write_text(lower.generate())
            fallbacks=[r for r in lower.rows if 'scalar_fallback'in r]
            assert all(r['scalar_fallback']=='Scalar function/finalization' for r in fallbacks),fallbacks
            meta=dict(layout=c['layout'],variant=c['variant'],source=str(target.relative_to(run.ROOT)),
                tiled_source_sha256=run.sha(source),source_sha256=run.sha(target),
                header_sha256=run.sha(target.parent/'fusion_rvv.h'),unroll_factor=factor,lmul=1,
                vector_axis_unchanged=True,cache_tiles_unchanged=True,transformations=notes,
                generator_sha256=run.sha(Path(__file__)),lowering_sha256=run.sha(Path(v.__file__)),
                scalar_fallbacks=fallbacks,
                numerical_validation='pending',fpga_executed=False)
            run.write(target.with_suffix('.json'),meta);rows.append(meta)
            print(c['layout'],c['variant'],'U'+str(factor),sum('factor'in n for n in notes),'output loops',flush=True)
    run.write(HERE/'UNROLL.json',rows)

if __name__=='__main__':
    import subprocess
    import sys
    if '--legacy-intrinsics' in sys.argv:
        sys.argv.remove('--legacy-intrinsics');main()
    else:
        raise SystemExit(subprocess.call([sys.executable,'-B',str(HERE/'asm_flow.py'),'all']+sys.argv[1:]))
