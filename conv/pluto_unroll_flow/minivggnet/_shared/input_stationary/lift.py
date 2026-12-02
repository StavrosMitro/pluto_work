"""Dependence-safe SIMD loop interchange for independent output coordinates.
Only crosses reduction-only loops; never interchanges an input-channel reduction.
This is an explicit vector-lowering pass, recorded separately from Pluto's schedule.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import copy
from pycparser import c_ast as ca
import ir

def substitute(n,values):
    if isinstance(n,ca.ID) and n.name in values:return copy.deepcopy(values[n.name])
    out=copy.deepcopy(n)
    if out is None:return None
    for name,child in list(out.children()):
        value=substitute(child,values)
        if '[' in name:
            field,index=name[:-1].split('[');getattr(out,field)[int(index)]=value
        else:setattr(out,name,value)
    return out

def transform(tree,variant):
    changes=[0]
    def visit(n):
        if isinstance(n,ca.Compound):n.block_items=[visit(x) for x in n.block_items or []]
        elif isinstance(n,ca.If):
            n.iftrue=visit(n.iftrue)
            if n.iffalse:n.iffalse=visit(n.iffalse)
        elif isinstance(n,ca.For):
            n.stmt=visit(n.stmt)
            if variant=='nchwc_input' or ir.axis(n,variant):return n
            # A cleanup loop carries its starting iterator from the preceding main loop.
            # Moving it inside a SIMD strip would consume that state only for the first strip.
            if n.init is None:return n
            items=ir.children(n.stmt);loops=[x for x in items if isinstance(x,ca.For)]
            if len(loops)!=1:return n
            axis=loops[0]
            if not ir.axis(axis,variant):return n
            index=items.index(axis)
            if index!=len(items)-1:return n
            values={}
            for x in items[:index]:
                if not isinstance(x,ca.Assignment) or x.op!='=' or not isinstance(x.lvalue,ca.ID):return n
                values[x.lvalue.name]=substitute(x.rvalue,values)
            axis=substitute(axis,values)
            pv,_,_,_=ir.loop(n);av,_,_,_=ir.loop(axis)
            if any(pv in m.output.deps for m in ir.macs(n)):return n
            if pv in ir.dependencies(axis.init)|ir.dependencies(axis.cond):return n
            if av in ir.dependencies(n.init)|ir.dependencies(n.cond):return n
            oldbody=axis.stmt
            parent=copy.deepcopy(n);parent.stmt=oldbody
            axis.stmt=ca.Compound([parent]);changes[0]+=1
            return axis
        return n
    return visit(tree),changes[0]
