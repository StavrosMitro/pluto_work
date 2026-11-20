"""Synthetic kernels for the soundness and search tests.

One description gives both the C source (for Pluto) and the spec (for
check_lines.py), so the two cannot drift apart. Covered on purpose: constant
offsets in subscripts, loops not starting at 0, negative coefficients, a
stencil that Pluto skews (transformed accesses), a triangular domain, 8-byte
elements, several statements in one band, rows that are not a multiple of the
line, and a dW-like nest with loops below the band.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]


# nest: dict(loops=[(var, lo, hi)], stmts=[(lhs, rhs list, expr template)],
#            cons=[...]) with lo/hi ints or C expressions; box gives the
#            constant bounding range of every iterator (needed when lo/hi are
#            expressions).
KERNELS = {
    'off1d': dict(
        decls=[('float', 'A', [1005])],
        nests=[dict(loops=[('i', 3, 1000)],
                    stmts=[(('A', ['i+2']), [('A', ['i+2'])], '{0} + 1.0f')])]),
    'rev1d': dict(
        decls=[('float', 'A', [777]), ('float', 'B', [785])],
        nests=[dict(loops=[('i', 0, 777)],
                    stmts=[(('A', ['776-i']), [('B', ['i+3'])], '2.0f * {0}')])]),
    'off2d': dict(
        decls=[('float', 'B', [60, 100]), ('float', 'C', [60, 100])],
        nests=[dict(loops=[('i', 1, 60), ('j', 2, 98)],
                    stmts=[(('B', ['i', 'j+1']), [('C', ['i-1', 'j-2']), ('C', ['i', 'j+2'])],
                            '0.5f * ({0} + {1})')])]),
    'stencil': dict(
        decls=[('float', 'A', [21, 300])],
        nests=[dict(loops=[('t', 0, 20), ('i', 1, 299)],
                    stmts=[(('A', ['t+1', 'i']), [('A', ['t', 'i-1']), ('A', ['t', 'i']), ('A', ['t', 'i+1'])],
                            '0.33f * ({0} + {1} + {2})')])]),
    'tri': dict(
        decls=[('double', 'C', [150, 150]), ('double', 'a', [150]), ('double', 'b', [150])],
        nests=[dict(loops=[('i', 0, 150), ('j', 'i', 150)], box={'j': (0, 150)}, cons=['j-i'],
                    stmts=[(('C', ['i', 'j']), [('C', ['i', 'j']), ('a', ['i']), ('b', ['j'])],
                            '{0} + {1} * {2}')])]),
    'multi': dict(
        decls=[('float', 'X', [40, 70]), ('float', 'Y', [40, 70])],
        nests=[dict(loops=[('i', 0, 40), ('j', 0, 60)],
                    stmts=[(('X', ['i', 'j+1']), [('Y', ['i', 'j'])], '{0} + 1.0f')]),
               dict(loops=[('i', 0, 40), ('j', 0, 60)],
                    stmts=[(('Y', ['i', 'j+3']), [('X', ['i', 'j+1'])], '2.0f * {0}')])]),
    'mm': dict(
        decls=[('float', 'A', [48, 70]), ('float', 'B', [64, 70]), ('float', 'C', [48, 70])],
        nests=[dict(loops=[('i', 0, 48), ('k', 0, 64), ('j', 0, 64)],
                    stmts=[(('C', ['i', 'j+1']), [('C', ['i', 'j+1']), ('A', ['i', 'k+2']), ('B', ['k', 'j'])],
                            '{0} + {1} * {2}')])]),
    'rows65': dict(
        decls=[('float', 'A', [256, 65])],
        nests=[dict(loops=[('i', 0, 256), ('j', 0, 64)],
                    stmts=[(('A', ['i', 'j+1']), [('A', ['i', 'j+1'])], '{0} + 1.0f')])]),
    'transp': dict(
        decls=[('float', 'A', [96, 96]), ('float', 'B', [96, 96])],
        nests=[dict(loops=[('i', 0, 96), ('j', 0, 96)],
                    stmts=[(('B', ['i', 'j']), [('A', ['j', 'i']), ('B', ['i', 'j'])], '{0} + {1}')])]),
    # Counterexample of the second review (2026-11-07): rows of 8 B share a line,
    # and the old counter counted such a line once per row.
    'rows2': dict(
        decls=[('float', 'A', [40, 2]), ('float', 'C', [40, 256])] + [('float', f'B{t}', [2]) for t in range(5)],
        nests=[dict(loops=[('i', 0, 40), ('j', 0, 2), ('k', 0, 256)],
                    stmts=[(('C', ['i', 'k']), [('C', ['i', 'k']), ('A', ['i', 'j'])] + [(f'B{t}', ['j']) for t in range(5)],
                            '{0} + {1} * ({2} + {3} + {4} + {5} + {6})')])]),
    # Rows of 12 B and blocks of 48 B: boxes that cover them partly share lines.
    'tiny3d': dict(
        decls=[('float', 'D', [24, 4, 3]), ('float', 'E', [24, 3])],
        nests=[dict(loops=[('i', 0, 24), ('j', 0, 4), ('k', 0, 3)],
                    stmts=[(('D', ['i', 'j', 'k']), [('D', ['i', 'j', 'k']), ('E', ['i', 'k'])], '{0} + {1}')])]),
    'dwlike': dict(
        decls=[('float', 'I', [2, 4, 8, 8]), ('float', 'G', [2, 4, 6, 6]), ('float', 'O', [4, 4, 3, 3])],
        nests=[dict(loops=[('k', 0, 4), ('c', 0, 4), ('r', 0, 3), ('s', 0, 3), ('n', 0, 2),
                           ('h', 0, 6), ('w', 0, 6)],
                    stmts=[(('O', ['k', 'c', 'r', 's']),
                            [('O', ['k', 'c', 'r', 's']), ('I', ['n', 'c', 'h+r', 'w+s']), ('G', ['n', 'k', 'h', 'w'])],
                            '{0} + {1} * {2}')])]),
}


def c_source(k):
    out = []
    for ty, name, dims in k['decls']:
        out.append(f'{ty} {name}{"".join(f"[{d}]" for d in dims)} __attribute__((aligned(64)));')
    iters = sorted({v for n in k['nests'] for v, _, _ in n['loops']})
    out += ['int main(void) {', f'  int {", ".join(iters)};', '#pragma scop']
    for n in k['nests']:
        ind = '  '
        for v, lo, hi in n['loops']:
            out.append(f'{ind}for ({v} = {lo}; {v} < {hi}; {v}++)')
            ind += '  '
        body = []
        for (la, ls), rhs, tmpl in n['stmts']:
            refs = [f'{a}{"".join(f"[{x}]" for x in s)}' for a, s in rhs]
            body.append(f'{la}{"".join(f"[{x}]" for x in ls)} = {tmpl.format(*refs)};')
        if len(body) == 1:
            out.append(ind + body[0])
        else:
            out += [ind[:-2] + '  {'] + [ind + b for b in body] + [ind[:-2] + '  }']
    out += ['#pragma endscop', '  return 0;', '}', '']
    return '\n'.join(out)


def spec(k, dims_override=None):
    arrays = {}
    for ty, name, dims in k['decls']:
        d = (dims_override or {}).get(name, dims)
        arrays[name] = (list(d), 8 if ty == 'double' else 4)
    stmts, n_s = {}, 0
    for n in k['nests']:
        box = {}
        for v, lo, hi in n['loops']:
            box[v] = n.get('box', {}).get(v, (lo, hi))
        for (la, ls), rhs, _ in n['stmts']:
            n_s += 1
            acc = [(la, ls)] + [(a, s) for a, s in rhs]
            stmts[f'S{n_s}'] = dict(iters=[v for v, _, _ in n['loops']], box=box, acc=acc,
                                    cons=list(n.get('cons', [])))
    return dict(arrays=arrays, stmts=stmts)
