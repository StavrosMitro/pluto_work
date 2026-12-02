#!/usr/bin/env python3
"""Source post-pass for scheduled dInput RVV: strip-invariant base pointers for the innermost loop.

Inside every innermost loop that holds the MACs, each array access I[...]/W[...] becomes
base + immediate offset + induction term. References whose addresses differ only by a small
constant (< 512 floats, so the byte offset fits a 12-bit immediate) share one base pointer.
Bases are computed once before the loop and passed through an empty asm, so the compiler cannot
rebuild them (mul) inside the loop. The MAC text, order and operands are otherwise unchanged.
"""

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

import ast
import re

REF = re.compile(r'\b([IW])((?:\[[^\[\]]*(?:\[[^\[\]]*\][^\[\]]*)*\]){3,4})')
RANGE = 511


def dims(text):
    out, depth, cur = [], 0, ''
    for ch in text:
        if ch == '[' and depth == 0:
            depth = 1; cur = ''; continue
        if ch == ']' and depth == 1:
            out.append(cur); depth = 0; continue
        depth += {'[': 1, ']': -1}.get(ch, 0); cur += ch
    return out


def linear(expr):
    """Affine form {var: coefficient, '': constant} of a C index expression."""
    def walk(n):
        if isinstance(n, ast.Expression): return walk(n.body)
        if isinstance(n, ast.Constant): return {'': n.value}
        if isinstance(n, ast.Name): return {n.id: 1}
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, ast.USub): return {k: -v for k, v in walk(n.operand).items()}
        if isinstance(n, ast.BinOp):
            a, b = walk(n.left), walk(n.right)
            if isinstance(n.op, (ast.Add, ast.Sub)):
                s = -1 if isinstance(n.op, ast.Sub) else 1
                return {k: a.get(k, 0) + s * b.get(k, 0) for k in a.keys() | b.keys()}
            if isinstance(n.op, ast.Mult):
                if set(a) == {''}: return {k: a[''] * v for k, v in b.items()}
                if set(b) == {''}: return {k: b[''] * v for k, v in a.items()}
        raise ValueError(expr)
    return {k: v for k, v in walk(ast.parse(expr, mode='eval')).items() if v}


def shapes(source):
    found = {}
    for name, extents in re.findall(r'^extern float ([IWO])((?:\[[^\]]+\])+);', source, re.M):
        sizes = [eval(x, {}) for x in re.findall(r'\[([^\]]+)\]', extents)]
        strides = [1] * len(sizes)
        for i in range(len(sizes) - 2, -1, -1): strides[i] = strides[i + 1] * sizes[i + 1]
        found[name] = strides
    return found


def loops(lines):
    """(header index, closing index, variable) of innermost for loops that contain vfmacc."""
    result, stack = [], []
    for i, line in enumerate(lines):
        bare = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)
        for _ in range(bare.count('}')):
            if stack:
                start, var, inner = stack.pop()
                if inner and any('vfmacc' in l for l in lines[start:i]): result.append((start, i, var))
                if stack: stack[-1][2] = False
        m = re.match(r'\s*for \((\w+) = [^;]+; \1 <= [^;]+; \1\+\+\) \{\s*$', bare)
        if bare.count('{'):
            if stack: stack[-1][2] = False
            stack.append([i, m[1] if m else None, bool(m)])
    return [r for r in result if r[2]]


def rewrite(source):
    strides = shapes(source)
    lines = source.split('\n')
    uid = [0]
    for start, end, var in sorted(loops(lines), reverse=True):
        body = '\n'.join(lines[start + 1:end])
        forms = {}
        for m in REF.finditer(body):
            ds = dims(m[2])
            assert len(ds) == len(strides[m[1]]), (m[0], strides[m[1]])
            form = {}
            for d, stride in zip(ds, strides[m[1]]):
                for k, v in linear(d).items(): form[k] = form.get(k, 0) + v * stride
            forms[m[0]] = (m[1], form)
        groups = {}
        for text, (array, form) in forms.items():
            key = (array, tuple(sorted((k, v) for k, v in form.items() if k not in ('', var))))
            groups.setdefault(key, []).append((form.get('', 0), text, form.get(var, 0)))
        bases, replacement = [], {}
        for (array, symbolic), refs in groups.items():
            refs.sort()
            anchor = None
            for const, text, step in refs:
                if anchor is None or const - anchor > RANGE:
                    anchor = const; uid[0] += 1; name = f'dq_b{uid[0]}'
                    terms = [f'{v} * {k}' if v != 1 else k for k, v in symbolic] + ([str(anchor)] if anchor else [])
                    bases.append(f'const float *{name} = (const float *){array} + ({" + ".join(terms) or "0"});')
                    bases.append(f'asm("" : "+r"({name}));')
                offset = const - anchor
                inner = ' + '.join(x for x in ([f'{step} * {var}' if step != 1 else var] if step else []) + ([str(offset)] if offset else [])) or '0'
                replacement[text] = f'{name}[{inner}]'
        new = REF.sub(lambda m: replacement.get(m[0], m[0]), body)
        indent = re.match(r'\s*', lines[start])[0]
        lines[start:end] = [indent + b for b in bases] + [lines[start]] + new.split('\n')
    return '\n'.join(lines)


if __name__ == '__main__':
    import sys
    print(rewrite(open(sys.argv[1]).read()))
