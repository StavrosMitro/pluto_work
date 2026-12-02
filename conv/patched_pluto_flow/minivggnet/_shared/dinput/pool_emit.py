#!/usr/bin/env python3
"""Source-only production helpers; legacy checked emitters remain unchanged."""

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

from contextlib import contextmanager
import hashlib
from pathlib import Path
import re
import rvv_schedule as q
from custom_rvv import ca

def substitute(n,values):
    """Same nonrecursive replacement semantics as lift.substitute, one AST clone.

    The old routine deepcopy-clones the entire remaining subtree at EVERY node.
    Fields (including coordinates) are retained, list containers are independent,
    and each replacement occurrence gets its own copy. No arithmetic is changed.
    """
    if n is None:return None
    if isinstance(n,ca.ID) and n.name in values:return substitute(values[n.name],{})
    out=type(n).__new__(type(n))
    for field in n.__slots__:
        if field=='__weakref__':continue
        value=getattr(n,field)
        if isinstance(value,ca.Node):value=substitute(value,values)
        elif isinstance(value,list):value=[substitute(v,values) if isinstance(v,ca.Node) else v for v in value]
        setattr(out,field,value)
    return out

@contextmanager
def fast_substitution():
    old=q.basegen.substitute;q.basegen.substitute=substitute
    try:yield
    finally:q.basegen.substitute=old

def generate(path,metadata,lmul,factors,mode,host=False,tap_unroll=(3,3)):
    with fast_substitution():return q.generate(path,metadata,lmul,factors,mode,host,tap_unroll)

def linked_source(source,function):
    source=re.sub(r'^float [IWO]\[.*;\n','',source,flags=re.M)
    source=source.replace('void dinput(void)',f'void {function}(void)')
    assert 'void dinput(void)' not in source
    assert len(re.findall(r'void '+re.escape(function)+r'\(void\)',source))==2
    return source
