#!/usr/bin/env python3
"""Four fusion partitions, stock Pluto, narrowly scoped spatial MAC interchange."""
import argparse
import concurrent.futures
import copy
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import resource
import signal
import subprocess
import os

from pycparser import c_ast, c_generator, c_parser

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent
DEST = ROOT / 'conv/tilemind_flow/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116'
GROUPS = {'H1': ['CRBP'], 'H2': ['CR', 'BP'], 'H3': ['CR', 'B', 'P'],
          'H4': ['CRB', 'P']}
FLAGS = ['--pet', '--lastwriter', '--maxfuse', '--notile', '--prevector',
         '--noparallel', '--nounrolljam', '--debug']
GEN = c_generator.CGenerator()


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def write(path, value):
    Path(path).write_text(json.dumps(value, indent=2) + '\n')


def load_module(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def parse(text):
    text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
    text = re.sub(r'(?m)^\s*#[^\n]*', '', text)
    return c_parser.CParser().parse(text)


def function(ast):
    return next(x for x in ast.ext if isinstance(x, c_ast.FuncDef))


def array_name(node):
    while isinstance(node, c_ast.ArrayRef):
        node = node.name
    return node.name if isinstance(node, c_ast.ID) else None


def macs(node):
    found = []
    class Visit(c_ast.NodeVisitor):
        def visit_Assignment(self, a):
            if a.op == '+=' and array_name(a.lvalue) == 'O':
                found.append(a)
    Visit().visit(node)
    return found


def names(node):
    result = set()
    class Visit(c_ast.NodeVisitor):
        def visit_ID(self, n):
            result.add(n.name)
    Visit().visit(node)
    return result


def iterator(loop):
    if isinstance(loop.init, c_ast.DeclList):
        return loop.init.decls[0].name
    return loop.init.lvalue.name


def items(node):
    return node.block_items or [] if isinstance(node, c_ast.Compound) else [node]


def spatial_mac_order(text, layout):
    """Move ONLY the O output x/t loop below its existing reduction chain.

    Preserve all per-output MAC operations in order. Split seed/epilogue out
    of that loop only when needed; retain the original post-MAC reduction
    order (including the ReLU/mean body). Reject guards/non-perfect MAC paths.
    """
    if layout == 'NHWC':
        return text, {'changed': False, 'policy': 'stock Pluto output unchanged'}
    ast = parse(text)
    fn = function(ast)
    changes = []

    def sink(loop, axis):
        body = [x for x in items(loop.stmt) if not isinstance(x, c_ast.EmptyStatement)]
        positions = [i for i, x in enumerate(body) if macs(x)]
        assert len(positions) == 1, 'Expected one MAC-containing child'
        pos = positions[0]
        child = body[pos]
        if isinstance(child, c_ast.Assignment):
            assert pos == 0 and len(body) == 1 and macs(child)
            return [loop]
        assert isinstance(child, c_ast.For), 'Guarded MAC interchange requires a separate proof'
        child_axis = iterator(child)
        assert axis not in names(child.init) | names(child.cond) | names(child.next)
        assert child_axis not in names(loop.init) | names(loop.cond) | names(loop.next)
        for node in body[:pos] + body[pos+1:]:
            class Check(c_ast.NodeVisitor):
                def visit_Assignment(self, a):
                    assert array_name(a.lvalue) in {'O', 'R', 'bn_sum'}, GEN.visit(a)
            Check().visit(node)
        result = []
        if body[:pos]:
            prefix = copy.deepcopy(loop)
            prefix.stmt = c_ast.Compound(copy.deepcopy(body[:pos]))
            result.append(prefix)
        inner = copy.deepcopy(loop)
        inner.stmt = copy.deepcopy(child.stmt)
        outer = copy.deepcopy(child)
        outer.stmt = c_ast.Compound(sink(inner, axis))
        result.append(outer)
        if body[pos+1:]:
            suffix = copy.deepcopy(loop)
            suffix.stmt = c_ast.Compound(copy.deepcopy(body[pos+1:]))
            result.append(suffix)
        return result

    def walk(node):
        if isinstance(node, c_ast.Compound):
            new = []
            for child in node.block_items or []:
                found = macs(child)
                if isinstance(child, c_ast.For) and found:
                    axes = {GEN.visit(m.lvalue.subscript) for m in found}
                    if axes == {iterator(child)}:
                        axis = iterator(child)
                        before = GEN.visit(child)
                        replacement = sink(child, axis)
                        after = '\n'.join(GEN.visit(x) for x in replacement)
                        changes.append({'axis': axis, 'before': before, 'after': after,
                                        'changed': before != after})
                        new.extend(replacement)
                        continue
                walk(child)
                new.append(child)
            node.block_items = new
        else:
            for _, child in node.children():
                walk(child)
    walk(fn.body)
    if not macs(fn):
        return text, {'changed': False, 'policy': 'no convolution in this group'}
    assert changes, 'Could not identify the MAC output axis from O subscripts'
    # Verify the actual output axis, without treating a BN reduction as SIMD.
    class Verify(c_ast.NodeVisitor):
        def __init__(self):
            self.stack = []
        def visit_For(self, n):
            self.stack.append(iterator(n)); self.visit(n.stmt); self.stack.pop()
        def visit_Assignment(self, a):
            if a.op == '+=' and array_name(a.lvalue) == 'O':
                assert self.stack[-1] == GEN.visit(a.lvalue.subscript)
    Verify().visit(fn)
    # Keep helper definitions; generated AST retains all C arithmetic/guards.
    header = '\n'.join(x for x in text.splitlines() if x.lstrip().startswith('#'))
    return header + '\n' + GEN.visit(ast) + '\n', {
        'changed': any(x['changed'] for x in changes), 'changes': changes,
        'policy': 'output x/t innermost only in MAC; original reduction order retained',
        'compiler_vectorization_claim': False}


def split(text):
    start = re.search(r'void\s+\w+\(void\)\s*\{', text)
    assert start
    return text[:start.start()], text[start.end():text.rfind('}')]


def canonical(layout):
    old = ROOT / 'conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn_pool' / layout / 'pluto_fusion_20261116/canonical'
    compact = load_module('four_compact', HERE.parent / 'pooling_20261116/compact_pool.py')
    if layout == 'NHWC':
        head, bn = split((old / 'bn_pool/input.c').read_text())
        bn = bn.split('#pragma scop', 1)[1].split('#pragma endscop', 1)[0]
        bn = bn[:bn.index('for(int n=0;n<32;n++) for(int py=0;')]
        conv = '''for(int n=0;n<32;n++)for(int y=0;y<16;y++)for(int x=0;x<16;x++)for(int k=0;k<64;k++) {
 O[n][y][x][k]=bias[k];
 for(int r=0;r<3;r++)for(int s=0;s<3;s++)for(int c=0;c<64;c++)
  O[n][y][x][k]+=I[n][y+r][x+s][c]*W[r][s][c][k];
 R[n][y][x][k]=O[n][y][x][k]>0.0f?O[n][y][x][k]:0.0f;
}
'''
    else:
        head, body = split((old / 'input.c').read_text())
        body = body.split('#pragma scop', 1)[1].split('#pragma endscop', 1)[0]
        bn_start = re.search(r'(?m)^for\(int k=0;k<64;k\+\+\)', body).start()
        pool_start = body.index('for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int py=0;')
        conv, bn = body[:bn_start], body[bn_start:pool_start]
    return head, {'C': conv, 'R': '', 'B': bn, 'P': compact.compact(layout)}


def invoke(directory, timeout):
    command = [str(Path.home() / 'pluto/polycc'), 'input.c', *FLAGS, '-o', 'out.c']
    write(directory / 'command.json', command)
    def limits():
        resource.setrlimit(resource.RLIMIT_AS, (1 << 30, 1 << 30))
        resource.setrlimit(resource.RLIMIT_CPU, (timeout, timeout))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    with (directory / 'pluto.log').open('w') as log:
        with subprocess.Popen(['/usr/bin/time', '-v', '-o', 'resources.log', *command],
                              cwd=directory, stdout=log, stderr=subprocess.STDOUT,
                              start_new_session=True, preexec_fn=limits) as process:
            try:
                rc = process.wait(timeout=timeout+30)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL); process.wait()
                raise RuntimeError('Pluto wall timeout')
    if rc != 0 or not (directory / 'out.c').exists():
        raise RuntimeError('Pluto failed, exit ' + str(rc))


def generate_group(task):
    layout, group, timeout = task
    directory = DEST / layout / 'groups' / group
    directory.mkdir(parents=True, exist_ok=True)
    head, pieces = canonical(layout)
    source = head + 'void forward_relu_bn_pool(void) {\n#pragma scop\n' + ''.join(pieces[x] for x in group) + '#pragma endscop\n}\n'
    retained = directory / 'input.c'
    if retained.exists() and retained.read_text() != source:
        # Keep the failed preparation as evidence; never reuse its output.
        previous = directory / 'previous_preparation'
        previous.mkdir(exist_ok=False)
        for path in list(directory.iterdir()):
            if path.is_file():
                path.rename(previous / path.name)
    retained.write_text(source)
    status = {'layout': layout, 'group': group, 'input_sha256': sha(retained)}
    try:
        if not (directory / 'out.c').exists():
            invoke(directory, timeout)
        ordered, audit = spatial_mac_order((directory / 'out.c').read_text(), layout)
        (directory / 'ordered.c').write_text(ordered)
        write(directory / 'MAC_ORDER.json', audit)
        status.update(status='PASS', pluto_sha256=sha(directory / 'out.c'),
                      ordered_sha256=sha(directory / 'ordered.c'), mac_order=audit['policy'])
    except Exception as exc:
        status.update(status='FAIL', error=repr(exc))
    write(directory / 'STATUS.json', status)
    print(layout, group, status['status'], status.get('error', ''), flush=True)
    return status


def compose(layout, variant, filename):
    head, _ = canonical(layout)
    bodies = []
    for group in GROUPS[variant]:
        source = DEST / layout / 'groups' / group / filename
        _, body = split(source.read_text())
        bodies.append('/* ' + group + ' */\n{\n' + body + '\n}\n')
    return head + 'void forward_relu_bn_pool(void) {\n' + ''.join(bodies) + '}\n'


def scalar(args):
    tasks = [(layout, group, args.timeout) for layout in args.layouts
             for group in dict.fromkeys(g for groups in GROUPS.values() for g in groups)]
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        statuses = list(pool.map(generate_group, tasks))
    rows = []
    for layout in args.layouts:
        for variant, groups in GROUPS.items():
            directory = DEST / layout / variant
            directory.mkdir(parents=True, exist_ok=True)
            bad = [s for s in statuses if s['layout'] == layout and s['group'] in groups and s['status'] != 'PASS']
            row = dict(layer='conv2_2', layout=layout, variant=variant, groups=groups,
                       directory=str(directory.relative_to(ROOT)), batch=32, channels=64,
                       outputs=64, height=16, width=16, bn_channels=64,
                       stage='03_bn_direct', function='forward_relu_bn_pool',
                       numerical_validation='pending', tiling='pending')
            if bad:
                row.update(status='FAIL', failures=bad)
            else:
                for name, group_name in [('pluto.c', 'out.c'), ('scalar.c', 'ordered.c')]:
                    (directory / name).write_text(compose(layout, variant, group_name))
                # The canonical full program controls arithmetic independently
                # of the different partitioning and generated schedules.
                head, pieces = canonical(layout)
                (directory / 'input.c').write_text(head + 'void forward_relu_bn_pool(void) {\n' + ''.join(pieces[x] for x in 'CRBP') + '}\n')
                row.update(status='generated', source_sha256=sha(directory / 'scalar.c'),
                           stock_pluto_sha256=sha(directory / 'pluto.c'),
                           manual_mac_interchange=layout != 'NHWC')
            write(directory / 'provenance.json', row)
            rows.append(row)
    write(HERE / 'cases.json', rows)
    return rows


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--layouts', nargs='+', choices=['NCHW', 'FLAT', 'NHWC'], default=['NCHW', 'FLAT', 'NHWC'])
    p.add_argument('--jobs', type=int, default=2)
    p.add_argument('--timeout', type=int, default=180)
    args = p.parse_args()
    scalar(args)


if __name__ == '__main__':
    main()
