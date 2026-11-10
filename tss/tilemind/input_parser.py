#!/usr/bin/env python3
"""Normalize our C input, then call original TileMind analysis functions unchanged."""
import argparse
import contextlib
import hashlib
import importlib.util
import io
import json
import re
import tempfile
from pathlib import Path

from pycparser import c_ast, c_generator

from kernel import integer, parse_c, read_kernel, require

HERE = Path(__file__).resolve().parent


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


def normalize_source(source):
    ast = parse_c(source)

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
    includes = re.findall(r'^[ \t]*#[ \t]*include[^\n]*', source, re.M)
    return '\n'.join(includes + [c_generator.CGenerator().visit(ast)])+'\n'


def analyze_upstream(normalized, kernel):
    """No main(), lscpu, microbenchmark, monkey patch or upstream file writes."""
    pin = json.loads((HERE/'upstream.json').read_text())
    path = Path(pin['repository'])/pin['source_directory']/'benchmark_preprocess.py'
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    require(digest == pin['sha256'][path.name], 'Upstream frontend hash mismatch')
    spec = importlib.util.spec_from_file_location('original_tilemind_frontend', path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    output = io.StringIO()
    with tempfile.TemporaryDirectory(prefix='tilemind_input_parser_') as tmp:
        source = Path(tmp)/'normalized_input.c'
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
    args = p.parse_args()
    try:
        normalized = normalize_source(args.input.read_text())
        kernel = read_kernel(normalized, args.function)
        report, log = analyze_upstream(normalized, kernel)
        args.out_dir.mkdir(parents=True, exist_ok=False)
        (args.out_dir/'normalized_input.c').write_text(normalized)
        (args.out_dir/'upstream_frontend.json').write_text(json.dumps(report, indent=2)+'\n')
        (args.out_dir/'upstream_frontend.log').write_text(log)
        print(json.dumps(report))
    except (ValueError, OSError) as exc:
        p.exit(2, f'input_parser: {exc}\n')


if __name__ == '__main__':
    main()
