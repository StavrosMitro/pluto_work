#!/usr/bin/env python3
"""Stock-Pluto vector-order pass over the actual fused scalar outputs.

An oversized single tile enables stock intra-tile permutation; this is not
cache-size selection. The audit verifies vector-axis strides in emitted C.
"""
from pathlib import Path
import argparse, hashlib, json, re, subprocess
from pycparser import c_parser, c_ast, c_generator

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
ENVELOPE = 1048576
FLAGS = ['--pet', '--lastwriter', '--tile', '--identity', '--intratileopt',
         '--prevector', '--noparallel', '--nodiamond-tile', '--nounrolljam', '--debug']


def cases(staged=False):
    if staged:
        return [dict(c,kind='relu_bn') for c in json.loads((HERE.parent/
            'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())]
    rows = []
    for experiment, names, kind in [
        ('minivggnet_forward_relu_20261115', ['cases.json'], 'relu'),
        ('minivggnet_forward_relu_bn_20261115', ['cases.json', 'cases_nhwc.json'], 'relu_bn'),
    ]:
        for name in names:
            for row in json.loads((HERE.parent / experiment / name).read_text()):
                rows.append(dict(row, kind=kind))
    return rows


def coefficient(node, variable):
    if isinstance(node, c_ast.ID):
        return int(node.name == variable)
    if isinstance(node, c_ast.Constant):
        return 0
    if isinstance(node, c_ast.UnaryOp) and node.op in ['+', '-']:
        return (1 if node.op == '+' else -1) * coefficient(node.expr, variable)
    if isinstance(node, c_ast.BinaryOp):
        a, b = coefficient(node.left, variable), coefficient(node.right, variable)
        if node.op == '+': return a + b
        if node.op == '-': return a - b
        if node.op == '*':
            if isinstance(node.left, c_ast.Constant): return int(node.left.value) * b
            if isinstance(node.right, c_ast.Constant): return int(node.right.value) * a
            if isinstance(node.left, c_ast.UnaryOp) and isinstance(node.left.expr, c_ast.Constant):
                return (-1 if node.left.op=='-' else 1)*int(node.left.expr.value)*b
            if isinstance(node.right, c_ast.UnaryOp) and isinstance(node.right.expr, c_ast.Constant):
                return (-1 if node.right.op=='-' else 1)*int(node.right.expr.value)*a
    raise ValueError('Unsupported affine index: ' + c_generator.CGenerator().visit(node))


def audit(source, layout):
    # Preserve line numbers for links to the exact emitted C; remove comments
    # and preprocessor lines only, without altering the tested source.
    clean = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), source, flags=re.S)
    clean = re.sub(r'(?m)^[ \t]*#[^\n]*$', '', clean)
    ast = c_parser.CParser().parse(clean)
    gen = c_generator.CGenerator()
    loops = []
    class Visit(c_ast.NodeVisitor):
        def visit_For(self, node):
            nested = []
            class Find(c_ast.NodeVisitor):
                def visit_For(self, child): nested.append(child)
            Find().visit(node.stmt)
            if not nested:
                var = node.init.lvalue.name
                accesses = []
                class Accesses(c_ast.NodeVisitor):
                    def visit_ArrayRef(self, acc):
                        indices = []; base = acc
                        while isinstance(base, c_ast.ArrayRef):
                            indices.insert(0, base.subscript); base = base.name
                        cs = [coefficient(i, var) for i in indices]
                        accesses.append(dict(array=base.name, indices=[gen.visit(i) for i in indices],
                                             coefficients=cs, invariant=all(x == 0 for x in cs),
                                             unit_stride=all(x == 0 for x in cs[:-1]) and cs[-1] == 1))
                Accesses().visit(node.stmt)
                line = node.coord.line
                marked = '#pragma vector always' in '\n'.join(source.splitlines()[max(0,line-4):line-1])
                assignments = []
                class Assignments(c_ast.NodeVisitor):
                    def visit_Assignment(self, a): assignments.append(gen.visit(a))
                Assignments().visit(node.stmt)
                loops.append(dict(line=line, iterator=var, condition=gen.visit(node.cond),
                                  vector_pragma=marked, accesses=accesses, statements=assignments))
            self.generic_visit(node)
    Visit().visit(ast)
    marked = [x for x in loops if x['vector_pragma']]
    mac = [x for x in marked if any('O[' in s and '+=' in s for s in x['statements'])]
    relu = [x for x in marked if any('R[' in s and '?' in s for s in x['statements'])]
    # Require an actual contiguous output axis for all emitted forward MACs
    # and ReLUs. Dependence legality remains stock Pluto's responsibility.
    for loop in mac + relu:
        assert all(a['invariant'] or a['unit_stride'] for a in loop['accesses']), loop
    assert len(marked) == source.count('#pragma vector always')
    return dict(vector_pragmas=len(marked), mac_vector_loops=len(mac), relu_vector_loops=len(relu),
                forward_and_relu_vector_order=bool(mac and relu),
                expected_axis='feature/channel' if layout in ['matrix','NHWC'] else 'width/flat stream',
                loops=loops)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--check-only', action='store_true')
    p.add_argument('--staged', action='store_true', help='BN added to vector-ordered forward+ReLU')
    a = p.parse_args()
    rows = []
    for case in cases(a.staged):
        parent = ROOT / case['directory']; d = parent / 'vectorization'; d.mkdir(exist_ok=True)
        if not a.check_only:
            src = (parent / 'out.c').read_text()
            start = src.index('{', src.index('void forward_')); end = src.rfind('}')
            # Keep precisely the prior Pluto body, including any boundary
            # peeling. Re-extraction may therefore yield >14 BN statements.
            wrapped = src[:start+1] + '\n#pragma scop\n' + src[start+1:end] + '\n#pragma endscop\n' + src[end:]
            (d / 'input.c').write_text(wrapped)
            # Every emitted schedule coordinate here lies within this
            # envelope; verify below that no such tile arithmetic survives.
            (d / 'tile.sizes').write_text((str(ENVELOPE)+'\n')*64)
            cmd = [str(Path.home() / 'pluto/polycc'), 'input.c', *FLAGS, '-o', 'out.c']
            (d / 'command.json').write_text(json.dumps(cmd, indent=2)+'\n')
            with (d / 'pluto.log').open('w') as f:
                r = subprocess.run(['/usr/bin/time','-v','-o','resources.log','prlimit',
                                    '--as=1073741824','--cpu=60','--',*cmd], cwd=d,
                                   stdout=f, stderr=subprocess.STDOUT, timeout=90)
            assert r.returncode == 0, (case['layer'], case['layout'], case['kind'])
        source = (d / 'out.c').read_text()
        body = source[source.index('{', source.index('void forward_')):]
        assert str(ENVELOPE) not in body and 'floord(' not in body and 'ceild(' not in body, 'Active tile arithmetic'
        result = audit(source, case['layout'])
        result.update(prior_output=str((parent/'out.c').relative_to(ROOT)),
                      prior_sha256=hashlib.sha256((parent/'out.c').read_bytes()).hexdigest(),
                      source_sha256=hashlib.sha256((d/'out.c').read_bytes()).hexdigest(),
                      cache_tiling=False, rvv_generated=False, numeric_validation='pending')
        (d/'AUDIT.json').write_text(json.dumps(result,indent=2)+'\n')
        rows.append(dict(case, directory=str(d.relative_to(ROOT)), audit=result))
        print(case['layer'], case['layout'], case['kind'], result['vector_pragmas'], flush=True)
    (HERE/('cases_staged_vector.json' if a.staged else 'cases.json')).write_text(json.dumps(rows,indent=2)+'\n')


if __name__ == '__main__': main()
