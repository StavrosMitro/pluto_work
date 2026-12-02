"""Conservative exact proof of all C*R*S terms before direct bias init."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/pluto_unroll_flow/fpga/layers/conv2_2/nchw'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from collections import defaultdict
from itertools import product


def covers(group, channels=64):
    env={f't{i}':0 for i in range(1,80)}
    terms=defaultdict(list)
    count=0
    def value(expr):
        if expr is None: raise ValueError('unknown expression')
        return eval(expr.replace('&&',' and ').replace('||',' or '), {'__builtins__':{},'min':min,'max':max,'floord':lambda a,b:a//b,'ceild':lambda a,b:-(-a//b)},env)
    def walk(nodes):
        nonlocal count
        for n in nodes:
            kind=type(n).__name__
            if kind=='Init':env[n.var]=value(n.val)
            elif kind=='If':
                if value(n.cond):walk(n.body)
            elif kind=='Loop':
                begin=value(n.start_expr()) if n.init else env[n.var]
                end=value(n.ub)
                if end-begin>4096:raise ValueError('large region')
                for i in range(begin,end+1,n.stepval):
                    env[n.var]=i;walk(n.body)
                env[n.var]=end+1
            elif kind=='Vec':
                for s in n.stmts:
                    if s['kind']!='acc':raise ValueError('bias in reduction')
                    key=(s['k'],s['p'])
                    terms[key].append(tuple(value(s[x]) for x in ('c','r','s')))
                    count+=1
                    if count>100000:raise ValueError('large proof')
            else:raise ValueError('unknown node')
    try:
        walk(group)
        expected=set(product(range(channels),range(3),range(3)))
        return bool(terms) and all(len(v)==len(expected) and set(v)==expected for v in terms.values())
    except (ValueError,TypeError,NameError,KeyError,ZeroDivisionError):return False
