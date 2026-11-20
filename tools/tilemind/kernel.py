"""Read a deliberately small affine C subset; build conservative byte boxes."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/tilemind'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import re
from math import prod

import sympy as sp
from pycparser import c_ast, c_parser
from pycparser.plyparser import ParseError


def require(condition, message):
    if not condition:
        raise ValueError(message)


def affine(node):
    if isinstance(node, c_ast.Constant) and node.type in ('int', 'long int'):
        return sp.Integer(int(re.sub(r'[uUlL]+$', '', node.value), 0)
                          if node.value != '0' else 0)
    if isinstance(node, c_ast.ID):
        return sp.Symbol(node.name)
    if isinstance(node, c_ast.UnaryOp) and node.op in ('+', '-'):
        return affine(node.expr) * (-1 if node.op == '-' else 1)
    if isinstance(node, c_ast.BinaryOp) and node.op in ('+', '-', '*'):
        a, b = affine(node.left), affine(node.right)
        return {'+': lambda: a+b, '-': lambda: a-b, '*': lambda: a*b}[node.op]()
    raise ValueError('Unsupported index/bound expression: ' + type(node).__name__)


def integer(node):
    value = sp.expand(affine(node))
    require(not value.free_symbols and value.is_Integer, 'Expected a constant integer bound')
    return int(value)


def array_ref(node):
    indexes = []
    while isinstance(node, c_ast.ArrayRef):
        indexes.insert(0, sp.expand(affine(node.subscript)))
        node = node.name
    require(isinstance(node, c_ast.ID), 'Pointers/indirect array accesses are unsupported')
    return node.name, indexes


def parse_c(text):
    # Keep string literals intact while removing comments. Macros must be expanded first.
    text = re.sub(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|/\*.*?\*/|//[^\n]*',
                  lambda m: m.group(1) or '', text, flags=re.S)
    definitions = re.findall(r'^[ \t]*#[ \t]*define[ \t]+([^\n]+)', text, re.M)
    require(all(re.match(r'(ceild|floord|min|max)\(', definition) for definition in definitions),
            'Expand macros first (gcc -E -P input.c); only Pluto helper macros may remain')
    text = '\n'.join(line for line in text.splitlines()
                     if not line.lstrip().startswith('#') or line.lstrip().startswith('#pragma'))
    try:
        return c_parser.CParser().parse(text)
    except ParseError as exc:
        raise ValueError('C parsing failed; provide a simple preprocessed affine input: ' + str(exc)) from exc


def read_kernel(text, function=None):
    ast = parse_c(text)
    functions = [n for n in ast.ext if isinstance(n, c_ast.FuncDef)]
    if function:
        functions = [n for n in functions if n.decl.name == function]
    else:
        functions = [n for n in functions if any(isinstance(x, c_ast.Pragma) and
                     x.string == 'scop' for x in n.body.block_items or [])]
    require(len(functions) == 1, 'Select exactly one function containing one SCoP')
    fn = functions[0]
    items = fn.body.block_items or []
    starts = [i for i, n in enumerate(items) if isinstance(n, c_ast.Pragma) and n.string == 'scop']
    ends = [i for i, n in enumerate(items) if isinstance(n, c_ast.Pragma) and n.string == 'endscop']
    require(len(starts) == len(ends) == 1 and starts[0] < ends[0], 'Expected one explicit SCoP')
    arrays = {}
    arguments = fn.decl.type.args.params if fn.decl.type.args else []
    for decl in ast.ext + arguments + [n for n in items if isinstance(n, c_ast.Decl)]:
        if not isinstance(decl, c_ast.Decl) or not isinstance(decl.type, c_ast.ArrayDecl):
            continue
        dims, typ = [], decl.type
        while isinstance(typ, c_ast.ArrayDecl):
            dims.append(integer(typ.dim)); typ = typ.type
        require(isinstance(typ, c_ast.TypeDecl) and isinstance(typ.type, c_ast.IdentifierType)
                and typ.type.names in (['float'], ['int']),
                'Only declared FP32 or 32-bit int arrays are supported')
        require(all(d > 0 for d in dims), 'Array extents must be positive')
        require(decl.name not in arrays or arrays[decl.name] == dims, 'Conflicting array declarations')
        arrays[decl.name] = dims
    ranges, statements = {}, []

    def walk(node, loops):
        if isinstance(node, c_ast.Compound):
            for child in node.block_items or []:
                walk(child, loops)
        elif isinstance(node, (c_ast.Pragma, c_ast.EmptyStatement)):
            return
        elif isinstance(node, c_ast.For):
            init = node.init
            if isinstance(init, c_ast.DeclList) and len(init.decls) == 1:
                var, start = init.decls[0].name, integer(init.decls[0].init)
            else:
                require(isinstance(init, c_ast.Assignment) and init.op == '=' and
                        isinstance(init.lvalue, c_ast.ID), 'Unsupported loop initialization')
                var, start = init.lvalue.name, integer(init.rvalue)
            require(start == 0, 'Only zero-based loops are supported in this version')
            require(var not in loops, 'Repeated iterator in one nest')
            cond = node.cond
            require(isinstance(cond, c_ast.BinaryOp) and cond.op in ('<', '<=') and
                    isinstance(cond.left, c_ast.ID) and cond.left.name == var,
                    'Only increasing rectangular loops are supported')
            stop = integer(cond.right) - (cond.op == '<')
            require(isinstance(node.next, c_ast.UnaryOp) and node.next.op in ('p++', '++')
                    and isinstance(node.next.expr, c_ast.ID) and node.next.expr.name == var,
                    'Only unit loop increments are supported')
            require(stop >= start, 'Empty loops are unsupported')
            require(var not in ranges or ranges[var] == [start, stop],
                    'Iterator has different domains across statements: ' + var)
            ranges[var] = [start, stop]
            walk(node.stmt, loops + [var])
        elif isinstance(node, c_ast.Assignment):
            require(isinstance(node.lvalue, c_ast.ArrayRef) and node.op in ('=', '+=', '-='),
                    'Only array assignments are supported inside the SCoP')
            refs = []

            def references(expr):
                # Pure elementwise FP32 exp has the same array-access geometry
                # as its argument. No arbitrary calls or side effects are
                # accepted by this footprint parser.
                if isinstance(expr, c_ast.FuncCall):
                    require(isinstance(expr.name, c_ast.ID) and expr.name.name in ('exp', 'expf')
                            and expr.args is not None and len(expr.args.exprs) == 1,
                            'Only pure unary exp/expf calls are supported')
                    references(expr.args.exprs[0])
                    return
                require(isinstance(expr, (c_ast.ArrayRef, c_ast.ID, c_ast.Constant,
                        c_ast.BinaryOp, c_ast.TernaryOp, c_ast.Cast, c_ast.UnaryOp,
                        c_ast.Typename, c_ast.TypeDecl, c_ast.IdentifierType)),
                        'Unsupported SCoP expression: ' + type(expr).__name__)
                if isinstance(expr, c_ast.UnaryOp):
                    require(expr.op in ('+', '-', '!', '~'),
                            'Side effects, pointer dereferences and sizeof are unsupported')
                if isinstance(expr, c_ast.ArrayRef):
                    refs.append(array_ref(expr))
                else:
                    for _, child in expr.children():
                        references(child)

            references(node.lvalue); references(node.rvalue)
            for name, indexes in refs:
                require(name in arrays and len(indexes) == len(arrays[name]),
                        'Missing array shape or rank mismatch: ' + name)
                for index, extent in zip(indexes, arrays[name]):
                    require(index.free_symbols <= {sp.Symbol(v) for v in loops},
                            'Index contains unknown symbols')
                    origin, lo, hi = index, 0, 0
                    for var in loops:
                        symbol = sp.Symbol(var); coefficient = sp.diff(index, symbol)
                        require(coefficient.is_Integer, 'Non-affine subscript')
                        origin -= coefficient * symbol
                        a, b = ranges[var]
                        lo += min(int(coefficient)*a, int(coefficient)*b)
                        hi += max(int(coefficient)*a, int(coefficient)*b)
                    lo += int(origin); hi += int(origin)
                    require(0 <= lo <= hi < extent, 'Access outside declared array: ' + name)
            statements.append({'loops': loops, 'accesses': refs})
        else:
            raise ValueError('Unsupported SCoP node: ' + type(node).__name__)

    for node in items[starts[0]+1:ends[0]]:
        walk(node, [])
    require(statements, 'SCoP has no array statements')
    return {'function': fn.decl.name, 'ranges': ranges, 'arrays': arrays, 'statements': statements}


def byte_boxes(kernel, band):
    """Union repeated accesses before counting each array once; no cache-line model."""
    widths = {v: sp.Symbol(f'd{band.index(v)}_b0_tile') if v in band else hi-lo+1
              for v, (lo, hi) in kernel['ranges'].items()}
    refs = {}
    for statement in kernel['statements']:
        for name, indexes in statement['accesses']:
            refs.setdefault(name, []).append(indexes)
    boxes = {}
    for name, accesses in refs.items():
        spans = []
        for dimension, declared in enumerate(kernel['arrays'][name]):
            signatures, offsets = [], []
            for indexes in accesses:
                index = indexes[dimension]
                coefficients = tuple(int(sp.diff(index, sp.Symbol(v))) for v in widths)
                signatures.append(coefficients)
                offsets.append(int(index.subs({sp.Symbol(v): 0 for v in widths})))
            if len(set(signatures)) == 1:
                span = 1 + max(offsets) - min(offsets)
                span += sum(abs(c)*(widths[v]-1) for v, c in zip(widths, signatures[0]))
            else:
                # Different affine mappings can depend on the tile anchor. The full
                # declared dimension is a safe bound without a new polyhedral engine.
                span = declared
            spans.append(span)
        boxes[name] = sp.expand(4 * prod(spans))
    return boxes
