"""Conservative, real-Pluto C AST inspection shared by the IS lowerings."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from dataclasses import dataclass
from functools import cached_property
from pathlib import Path
import re
from pycparser import c_parser, c_ast as ca, c_generator

GEN = c_generator.CGenerator()
_MACS_CACHE=None

def analysis_cache(enabled):
    """Only enable after the AST transformation; clear between source trees."""
    global _MACS_CACHE
    _MACS_CACHE={} if enabled else None


class Unsupported(ValueError): pass
class NoFit(ValueError): pass


def code(n): return GEN.visit(n)


def poly(n):
    if isinstance(n, ca.Constant):
        try:return {'': int(n.value)}
        except ValueError:return None
    if isinstance(n, ca.ID):return {n.name: 1}
    if isinstance(n, ca.UnaryOp) and n.op in ('+', '-'):
        v = poly(n.expr)
        return None if v is None else {k: a * (-1 if n.op == '-' else 1) for k, a in v.items()}
    if isinstance(n, ca.BinaryOp):
        a, b = poly(n.left), poly(n.right)
        if a is None or b is None:return None
        if n.op in ('+', '-'):
            v = dict(a)
            for k, x in b.items():v[k] = v.get(k, 0) + x * (-1 if n.op == '-' else 1)
            return {k: x for k, x in v.items() if x}
        if n.op == '*':
            if not a.keys() - {''}:return {k: a.get('', 0) * x for k, x in b.items()}
            if not b.keys() - {''}:return {k: b.get('', 0) * x for k, x in a.items()}
    return None


def constant(n):
    p = poly(n)
    return p.get('', 0) if p is not None and not p.keys() - {''} else None


def dependencies(n):
    if isinstance(n, ca.ID):return {n.name}
    return set().union(*(dependencies(c) for _, c in n.children())) if n is not None else set()


def reference(n):
    dims = []
    while isinstance(n, ca.ArrayRef):
        dims.append(n.subscript); n = n.name
    if not isinstance(n, ca.ID):raise Unsupported('non-array access')
    return Ref(n.name, tuple(reversed(dims)))


@dataclass(frozen=True)
class Ref:
    array: str
    dims: tuple

    @cached_property
    def key(self):return self.array, tuple(tuple(sorted(poly(x).items())) if poly(x) is not None else code(x) for x in self.dims)
    @cached_property
    def deps(self):return set().union(*(dependencies(x) for x in self.dims))
    @cached_property
    def text(self):return self.array + ''.join('[' + code(x) + ']' for x in self.dims)
    def coefficient(self, var, dim):
        p = poly(self.dims[dim]);return p.get(var, 0) if p is not None else None


@dataclass
class MAC:
    output: Ref
    input: Ref
    weight: Ref


def mac(n):
    if not isinstance(n, ca.Assignment) or n.op != '+=':return None
    if not isinstance(n.lvalue, ca.ArrayRef):return None
    out = reference(n.lvalue)
    if out.array != 'O' or not isinstance(n.rvalue, ca.BinaryOp) or n.rvalue.op != '*':raise Unsupported('nonconvolution update')
    refs = [reference(n.rvalue.left), reference(n.rvalue.right)]
    if {r.array for r in refs} != {'I', 'W'}:raise Unsupported('unexpected MAC operands')
    return MAC(out, next(r for r in refs if r.array == 'I'), next(r for r in refs if r.array == 'W'))


def children(n):
    if isinstance(n, ca.Compound):return n.block_items or []
    return [n] if n is not None else []


def macs(n):
    if _MACS_CACHE is not None and id(n) in _MACS_CACHE:return _MACS_CACHE[id(n)]
    m = mac(n)
    result=[m] if m else [m for _, c in n.children() for m in macs(c)] if n is not None else []
    if _MACS_CACHE is not None:_MACS_CACHE[id(n)]=result
    return result


def defined(n):
    v = set()
    if isinstance(n,ca.For):v.add(loop(n)[0])
    if isinstance(n,ca.UnaryOp) and n.op in ('p++','++','p--','--') and isinstance(n.expr,ca.ID):v.add(n.expr.name)
    if isinstance(n, ca.Assignment) and isinstance(n.lvalue, ca.ID):v.add(n.lvalue.name)
    if isinstance(n, ca.Decl):v.add(n.name)
    if n is not None:
        for _, c in n.children():v |= defined(c)
    return v


def loop(n):
    if not isinstance(n, ca.For):raise Unsupported('expected loop')
    if not isinstance(n.cond, ca.BinaryOp) or n.cond.op not in ('<', '<=') or not isinstance(n.cond.left, ca.ID):raise Unsupported('loop condition: ' + code(n.cond))
    var = n.cond.left.name
    start = n.init.rvalue if isinstance(n.init, ca.Assignment) else None
    if isinstance(n.next, ca.UnaryOp) and n.next.op in ('p++', '++'):step = 1
    elif isinstance(n.next, ca.Assignment) and n.next.op == '+=':step = constant(n.next.rvalue)
    else:raise Unsupported('loop step: ' + code(n.next))
    if not step or step < 1:raise Unsupported('nonpositive loop step')
    end = code(n.cond.right) + (' - 1' if n.cond.op == '<' else '')
    return var, code(start) if start is not None else None, end, step


def prune(n):
    if isinstance(n, ca.Compound):
        n.block_items = [prune(c) for c in n.block_items or [] if not isinstance(c, (ca.Pragma, ca.EmptyStatement))]
        merged=[]
        for child in n.block_items:
            if isinstance(child,ca.For) and child.init is None and merged:
                prev=merged[-1]
                if isinstance(prev,ca.Assignment) and prev.op=='=' and isinstance(prev.lvalue,ca.ID) and prev.lvalue.name==loop(child)[0]:
                    child.init=merged.pop()
            merged.append(child)
        n.block_items=merged
    elif isinstance(n, ca.For):
        n.stmt = prune(n.stmt)
        if isinstance(n.init, ca.Assignment):
            a, b = poly(n.init.rvalue), poly(n.cond.right)
            if a is not None and b is not None:
                delta = dict(b)
                for k, x in a.items():delta[k] = delta.get(k, 0) - x
                if not any(x for k, x in delta.items() if k):
                    high = delta.get('', 0) - int(n.cond.op == '<')
                    if high < 0:return n.init  # A zero-trip C loop still executes its initializer.
    elif isinstance(n, ca.If):
        n.iftrue = prune(n.iftrue)
        if n.iffalse:n.iffalse = prune(n.iffalse)
    return n


def load(path):
    text = _ws.resource(Path(path)).read_text()
    from budget import strip_empty_loops
    text,_=strip_empty_loops(text)
    start = re.search(r'\bint t1\b', text)
    if not start:raise Unsupported('missing Pluto iterator declarations')
    end = text.index('\nint printf', start.start())
    body = text[start.start():end].rstrip()
    if not body.endswith('}'):raise Unsupported('kernel boundary')
    body = body[:-1]
    body = '\n'.join(line for line in body.splitlines() if not line.lstrip().startswith('#'))
    tree = c_parser.CParser().parse('void kernel(void) {\n' + body + '\n}').ext[0].body
    tree = prune(tree)
    if not macs(tree):raise Unsupported('no convolution MACs')
    return tree


def axis(n, variant):
    if not isinstance(n, ca.For):return False
    var, _, _, _ = loop(n)
    ms = macs(n.stmt)
    if not ms:return False
    spec = {'nchw': {'O': 3, 'I': 3}, 'nchwc_output': {'O': 4, 'W': 5}, 'nchwc_input': {'I': 4, 'W': 4}}[variant]
    for m in ms:
        for ref in (m.output, m.input, m.weight):
            for d in range(len(ref.dims)):
                expected = int(ref.array in spec and d == spec[ref.array])
                if ref.coefficient(var, d) != expected:return False
    return True
