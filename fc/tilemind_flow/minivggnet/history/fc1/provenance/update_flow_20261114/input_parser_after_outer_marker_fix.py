#!/usr/bin/env python3
"""Normalize our C input, then call original TileMind analysis functions unchanged."""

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

import argparse
import contextlib
import copy
import hashlib
import importlib.util
import io
import json
import re
import tempfile
from pathlib import Path

from pycparser import c_ast, c_generator

from kernel import integer, parse_c, read_kernel, require

HERE = _ws.resource(_workspace_root / 'tools/tilemind')


def fold(expression):
    """Fold only supported integer constant expressions; leave symbolic terms intact."""
    if isinstance(expression, c_ast.BinaryOp):
        expression.left = fold(expression.left)
        expression.right = fold(expression.right)
    elif isinstance(expression, c_ast.UnaryOp):
        expression.expr = fold(expression.expr)
    try:
        value = integer(expression)
    except ValueError:
        return expression
    require(-(1 << 31) <= value < (1 << 31), 'Integer constant outside supported int32 range')
    return c_ast.Constant('int', str(value))


def has_vector(node):
    if isinstance(node, c_ast.Pragma) and node.string in ('vector always', 'tilemind reduction', 'tilemind vector'):
        return True
    return any(has_vector(child) for _, child in node.children())


def repair_pluto_function(ast, function=None):
    """Resolve literal lbv/ubv values and restore a SCoP around the marked nest."""
    functions = [n for n in ast.ext if isinstance(n, c_ast.FuncDef)
                 and (n.decl.name == function if function else has_vector(n.body))]
    require(len(functions) == 1, 'Select one Pluto function containing a vector pragma')
    fn = functions[0]
    require(has_vector(fn.body), 'Pluto function has no vector pragma to retain')
    require(not any(isinstance(n, c_ast.Pragma) and n.string in ('scop', 'endscop')
                    for n in fn.body.block_items or []), 'Pluto-output repair expects no existing SCoP')
    temporaries = {'lbv', 'ubv'}

    def substitute(expr, values):
        if isinstance(expr, c_ast.ID) and expr.name in values:
            return c_ast.Constant('int', str(values[expr.name]))
        expr = copy.deepcopy(expr)
        if isinstance(expr, c_ast.BinaryOp):
            expr.left = substitute(expr.left, values); expr.right = substitute(expr.right, values)
        elif isinstance(expr, c_ast.UnaryOp):
            expr.expr = substitute(expr.expr, values)
        return fold(expr)

    def writes(node):
        result = set()
        if isinstance(node, c_ast.Assignment) and isinstance(node.lvalue, c_ast.ID):
            result.add(node.lvalue.name)
        for _, child in node.children():
            result |= writes(child)
        return result & temporaries

    def resolve(node, values):
        if isinstance(node, c_ast.Compound):
            kept = []
            for child in node.block_items or []:
                if isinstance(child, c_ast.Assignment) and isinstance(child.lvalue, c_ast.ID) \
                        and child.lvalue.name in temporaries:
                    require(child.op == '=', 'Unsupported update of Pluto bound temporary')
                    try:
                        values[child.lvalue.name] = integer(substitute(child.rvalue, values))
                    except ValueError as exc:
                        raise ValueError('Pluto bounds must be constant; expected a full-extent probe') from exc
                    continue
                resolve(child, values)
                kept.append(child)
            node.block_items = kept
        elif isinstance(node, c_ast.For):
            require(isinstance(node.cond, c_ast.BinaryOp), 'Unsupported Pluto loop header')
            if isinstance(node.init, c_ast.Assignment):
                node.init.rvalue = substitute(node.init.rvalue, values)
                integer(node.init.rvalue)
            elif isinstance(node.init, c_ast.DeclList) and len(node.init.decls) == 1:
                declaration = node.init.decls[0]
                declaration.init = substitute(declaration.init, values)
                integer(declaration.init)
            else:
                raise ValueError('Unsupported Pluto loop initialization')
            node.cond.right = substitute(node.cond.right, values)
            integer(node.cond.right)
            changed = writes(node.stmt)
            resolve(node.stmt, dict(values))
            for name in changed:
                values.pop(name, None)
        elif not isinstance(node, (c_ast.Decl, c_ast.Pragma, c_ast.Assignment, c_ast.EmptyStatement)):
            require(not writes(node), 'Conditional Pluto bound assignments are unsupported')

    resolve(fn.body, {})
    remaining = []

    class BoundReads(c_ast.NodeVisitor):
        def visit_ID(self, node):
            if node.name in temporaries:
                remaining.append(node.name)

    BoundReads().visit(fn.body)
    require(not remaining, 'Pluto bound temporary is read outside supported loop headers')
    # Keep generated loop variables local to their loops. A later stock-Pluto
    # pass also declares t1,t2,... in the function; leaving our old declarations
    # there would cause duplicate declarations in the second generated C.
    class LoopDeclarations(c_ast.NodeVisitor):
        def visit_For(self, node):
            name = node.init.lvalue.name if isinstance(node.init, c_ast.Assignment) \
                and isinstance(node.init.lvalue, c_ast.ID) else ''
            if re.fullmatch(r't\d+', name):
                declaration = c_ast.Decl(name, [], None, [], [],
                    c_ast.TypeDecl(name, [], None, c_ast.IdentifierType(['int'])),
                    node.init.rvalue, None)
                node.init = c_ast.DeclList([declaration])
            self.generic_visit(node)

    LoopDeclarations().visit(fn.body)
    fn.body.block_items = [node for node in fn.body.block_items
                          if not (isinstance(node, c_ast.Decl) and
                                  (node.name in temporaries or re.fullmatch(r't\d+', node.name or '')))]
    items = fn.body.block_items
    marked = [i for i, node in enumerate(items) if isinstance(node, c_ast.For) and has_vector(node)]
    # A directly marked outermost vector loop has its pragma as a sibling.
    for i, node in enumerate(items):
        if isinstance(node, c_ast.Pragma) and node.string in ('vector always', 'tilemind reduction', 'tilemind vector'):
            require(i+1 < len(items) and isinstance(items[i+1], c_ast.For), 'Dangling vector pragma')
            marked.append(i+1)
    marked = sorted(set(marked))
    require(len(marked) == 1, 'Keep separate marked nests in separate files')
    first = marked[0]
    while first > 0 and isinstance(items[first-1], c_ast.Pragma):
        first -= 1
    last = marked[0]+1
    fn.body.block_items = items[:first] + [c_ast.Pragma('scop')] + items[first:last] \
        + [c_ast.Pragma('endscop')] + items[last:]


def normalize_source(source, function=None, pluto_output=False):
    ast = parse_c(source)
    if pluto_output:
        repair_pluto_function(ast, function)

    class Constants(c_ast.NodeVisitor):
        def visit_For(self, node):
            if isinstance(node.init, c_ast.Assignment):
                node.init.rvalue = fold(node.init.rvalue)
            elif isinstance(node.init, c_ast.DeclList):
                for decl in node.init.decls:
                    decl.init = fold(decl.init)
            if isinstance(node.cond, c_ast.BinaryOp):
                node.cond.right = fold(node.cond.right)
            self.generic_visit(node)

        def visit_ArrayDecl(self, node):
            if node.dim is not None:
                node.dim = fold(node.dim)
            self.generic_visit(node)

        def visit_ArrayRef(self, node):
            node.subscript = fold(node.subscript)
            self.generic_visit(node)

    Constants().visit(ast)
    # CGenerator gives the upstream line-based reader one indented for per line.
    directives = re.findall(r'^[ \t]*#[ \t]*(?:include|define)[^\n]*', source, re.M)
    return '\n'.join(directives + [c_generator.CGenerator().visit(ast)])+'\n'


def analyze_upstream(normalized, kernel):
    """No main(), lscpu, microbenchmark, monkey patch or upstream file writes."""
    pin = json.loads((_ws.resource(_workspace_root / 'tools/tilemind/upstream.json')).read_text())
    path = _ws.resource(_ws.resource(Path(pin['repository']))/pin['source_directory']/'benchmark_preprocess.py')
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    require(digest == pin['sha256'][path.name], 'Upstream frontend hash mismatch')
    spec = importlib.util.spec_from_file_location('original_tilemind_frontend', path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    output = io.StringIO()
    with tempfile.TemporaryDirectory(prefix='tilemind_input_parser_') as tmp:
        source = _ws.resource(_ws.resource(Path(tmp))/'normalized_input.c')
        source.write_text(normalized)
        with contextlib.redirect_stdout(output):
            blocks = module.extract_computation_code(str(source))
            loops = module.analyze_loop_structure(blocks)
            latencies = {key: 1.0 for key in ('T_L1', 'T_L2', 'T_add_float',
                         'T_sub_float', 'T_mul_float', 'T_div_float')}
            accesses = module.analyze_array_accesses(blocks, latencies, 'float', loops)
    text = output.getvalue()
    require(not re.search(r'Could not calculate|Cannot resolve|Error |Warning:', text, re.I),
            'Upstream could not analyze normalized input; no guessed bounds accepted')
    expected_sizes = {v: hi-lo+1 for v, (lo, hi) in kernel['ranges'].items()}
    mapping = loops.get('orig_to_unique', {})
    require(set(mapping) == set(expected_sizes), 'Upstream missed/added source iterators')
    for name, size in expected_sizes.items():
        require(all(loops['loop_sizes'].get(alias) == size for alias in mapping[name]),
                'Upstream loop size differs from parsed bound: ' + name)
    require(len(accesses['statements']) == len(kernel['statements']),
            'Upstream statement count differs from parsed SCoP')
    arrays = {name for statement in kernel['statements'] for name, _ in statement['accesses']}
    require(set(accesses['arrays']) == arrays, 'Upstream missed/added accessed arrays')
    return dict(frontend_sha256=digest, loop_sizes=loops['loop_sizes'],
                source_blocks=len(blocks), statements=len(accesses['statements']),
                arrays=sorted(arrays), normalized_costs=True,
                functions=['extract_computation_code', 'analyze_loop_structure',
                           'analyze_array_accesses']), text


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('input', type=Path)
    p.add_argument('--out-dir', type=Path, required=True)
    p.add_argument('--function')
    p.add_argument('--pluto-output', action='store_true', help='Resolve lbv/ubv and restore the marked SCoP')
    args = p.parse_args()
    try:
        normalized = normalize_source(args.input.read_text(), args.function, args.pluto_output)
        kernel = read_kernel(normalized, args.function)
        report, log = analyze_upstream(normalized, kernel)
        args.out_dir.mkdir(parents=True, exist_ok=False)
        (_ws.resource(args.out_dir/'normalized_input.c')).write_text(normalized)
        (_ws.resource(args.out_dir/'upstream_frontend.json')).write_text(json.dumps(report, indent=2)+'\n')
        (_ws.resource(args.out_dir/'upstream_frontend.log')).write_text(log)
        print(json.dumps(report))
    except (ValueError, OSError) as exc:
        p.exit(2, f'input_parser: {exc}\n')


if __name__ == '__main__':
    main()
