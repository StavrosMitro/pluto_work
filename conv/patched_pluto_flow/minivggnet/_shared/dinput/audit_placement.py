#!/usr/bin/env python3
"""Placement audit of the measured dInput kernels (fpga/dinput_n32_exhaustive): read-only.

source  every production rvv.c: the loop nest around each inline-asm instruction.
          R1 vsetvli: NCHW/NHWC once per function outside all loops; Flat only directly in a strip
             loop (outside the k,r,s reduction) or outside all loops.
          R2 accumulator init, output loads/stores never inside the k,r,s reduction loops.
          R3 no vector address loaded twice in one innermost body.
          R4 no scalar memory operand read twice in one innermost body (a "memory" clobber forces a reload).
asm     the board objects of the suite build: compiler-added vector instructions, vsetvli inside loops,
        and stack traffic, multiplies and instruction mix of the main innermost FMA loop.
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

import collections, json, re, sys; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
SUITE = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_exhaustive')
REDUCTION = {'k', 'r', 's'}
STR = re.compile(r'"(?:\\.|[^"\\])*"')
sys.path.insert(0, str(_ws.resource(_workspace_root / 'tools/fpga')))
import dinput_sweep as sweep

OBJDUMP = str(_ws.resource(sweep.CC.with_name('llvm-objdump')))


def operands(text):
    result = []
    for m in re.finditer(r'"[=+&]*[a-z]+"\(', text):
        depth, i = 1, m.end()
        while depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0); i += 1
        result.append(text[m.end():i - 1])
    return result


def statements(path, function, axes):
    """(instruction, operand expressions, enclosing loop axes, loop-instance key) per asm instruction."""
    lines = path.read_text().splitlines()
    start = next(i for i, l in enumerate(lines) if l.startswith(f'void {function}(void) {{'))
    stack, pending, out, opened = [('block', None, 0)], None, [], 0
    for line in lines[start + 1:]:
        if not stack:
            break
        if pending is not None:
            pending[0] += ' ' + line
        elif 'asm volatile' in line:
            fors = [(v, i) for kind, v, i in stack if kind == 'for']
            pending = [line, [axes.get(v, v) for v, _ in fors], tuple(i for _, i in fors)]
        if pending is not None and pending[0].rstrip().endswith(');'):
            text, loops, scope = pending; pending = None
            template = ''.join(json.loads(s) for s in STR.findall(text.split(':')[0]))
            args = operands(text)
            for instruction in template.split('\n\t'):
                used = [args[int(i)] for i in re.findall(r'%(\d+)', instruction)]
                out.append((instruction.split()[0], used, loops, scope))
            continue
        if pending is not None:
            continue
        cached = re.match(r'\s*(?:const\s+)?float\s+\w+\s*=\s*(.+\[.+\].*);\s*$', line)
        if cached:
            fors = [(v, i) for kind, v, i in stack if kind == 'for']
            out.append(('scalar_read', [cached[1]], [axes.get(v, v) for v, _ in fors], tuple(i for _, i in fors)))
        bare = STR.sub('""', line)
        for _ in range(bare.count('}')):
            stack.pop()
        if bare.count('{'):
            m = re.match(r'\s*(?:\}\s*)?for \((?:long )?(?:(\w+) =|; (\w+))', bare)
            opened += 1
            stack.append(('for', m[1] or m[2], opened) if m else ('block', None, opened))
            stack += [('block', None, opened)] * (bare.count('{') - 1)
    return out


def audit_source(row):
    meta = json.loads((_ws.resource(ROOT / row['baseline_metadata'])).read_text())
    coords = meta['final_schedule'].strip('()').split(', ')
    axes = {f't{i+1}': a for i, a in enumerate(coords) if a in ('n', 'c', 'k', 'r', 's', 'h', 'w', 't')}
    axes['di_x'] = 'strip'
    items = statements(_ws.resource(ROOT / row['production_source']), row['function'], axes)
    found = collections.Counter()
    vsetvli = [s for s in items if s[0] == 'vsetvli']
    if row['layout'] in ('nchw', 'nhwc'):
        if len(vsetvli) != 1 or vsetvli[0][2]: found['R1_vsetvli_not_once_outside_loops'] += 1
    elif any(s[2] and (s[2][-1] != 'strip' or REDUCTION & set(s[2])) for s in vsetvli):
        found['R1_flat_vsetvli_misplaced'] += 1
    for op, used, loops, _ in items:
        inside = bool(REDUCTION & set(loops))
        touches_o = any(u.lstrip('&').startswith('O[') for u in used)
        if inside and (op in ('vmv.v.i', 'vse32.v', 'vfredusum.vs') or (op.startswith('vle') and touches_o)):
            found['R2_output_op_in_reduction'] += 1
    depth = max(len(s[2]) for s in items if s[0].startswith('vfmacc'))
    bodies = collections.defaultdict(list)
    for s in items:
        if len(s[2]) == depth and REDUCTION & set(s[2]):
            bodies[s[3]].append(s)
    def reads(body): return [s[1][0] for s in body if s[0] == 'scalar_read' or (s[0].endswith('.vf') and s[1] and '[' in s[1][0])]
    for body in bodies.values():
        loads = [s[1][0] for s in body if s[0].startswith('vle')]
        if len(loads) != len(set(loads)): found['R3_duplicate_vector_load'] += 1
        if len(reads(body)) != len(set(reads(body))): found['R4_duplicate_scalar_load'] += 1
    main = max(bodies.values(), key=lambda b: sum(s[0].startswith('vfmacc') for s in b))
    body_mix = dict(fmas=sum(s[0].startswith('vfmacc') for s in main), vector_loads=sum(s[0].startswith('vle') for s in main),
                    slides=sum(s[0].startswith('vfslide') for s in main), scalar_reads=len(reads(main)),
                    distinct_scalars=len(set(reads(main))))
    return dict(group=row['group'], name=row['name'], layout=row['layout'], lmul=row['lmul'],
                vsetvli=len(vsetvli), vsetvli_in_loops=[s[2] for s in vsetvli if s[2]][:1],
                innermost_loop_axes=max((s[2] for s in items if s[0].startswith('vfmacc')), key=len),
                main_body=body_mix, violations=dict(found))


def audit_asm(row, source_ops):
    return analyze(_ws.resource(_ws.resource(_ws.resource(_ws.resource(SUITE / 'build') / row['group']) / row['name']) / f"{row['name']}.o"), source_ops)


def analyze(obj, source_ops=frozenset()):
    dis = subprocess.run([OBJDUMP, '--no-show-raw-insn', '--mattr=+v,+f', '-d', str(obj)], check=True,
                         capture_output=True, text=True).stdout
    e = [(int(m[1], 16), m[2], m[3]) for l in dis.splitlines() if (m := re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l))]
    loops = [(int(t[1], 16), a) for a, o, x in e
             if o.startswith(('b', 'j')) and (t := re.search(r'0x([0-9a-f]+)', x)) and int(t[1], 16) < a]
    def body(l): return [(a, o, x) for a, o, x in e if l[0] <= a <= l[1]]
    inner = [l for l in loops if any(o.startswith('vfmacc') for _, o, _ in body(l))
             and not any(l[0] <= q[0] and q[1] <= l[1] and q != l for q in loops)]
    def acc(l): return len({x.split(',')[0] for _, o, x in body(l) if o.startswith('vfmacc')})
    main = max(inner, key=lambda l: (acc(l), sum(o.startswith('vfmacc') for _, o, _ in body(l))))
    b = body(main); ops = collections.Counter(o for _, o, _ in b)
    fmas = sum(v for o, v in ops.items() if o.startswith('vfmacc'))
    useful = fmas + sum(v for o, v in ops.items() if o.startswith(('vle', 'vse', 'vfslide', 'vsetvli'))) + ops['flw']
    asm_vector = {o for _, o, _ in e if o.startswith('v')}
    return dict(instructions=len(b), fmas=fmas, accumulators=acc(main), flw=ops['flw'],
                vector_loads=sum(v for o, v in ops.items() if o.startswith('vle')),
                stack=sum('(sp)' in x for _, o, x in b), mul=sum(v for o, v in ops.items() if o.startswith(('mul', 'div', 'rem'))),
                vsetvli=ops['vsetvli'], other_scalar=len(b) - useful,
                stack_any_inner=sum('(sp)' in x for l in inner for _, o, x in body(l)),
                vsetvli_total=sum(o == 'vsetvli' for _, o, _ in e),
                vsetvli_in_loops=sum(o == 'vsetvli' and any(l[0] <= a <= l[1] for l in loops) for a, o, _ in e),
                compiler_added_vector_ops=sorted(asm_vector - source_ops),
                vector_or_fp_stack=sum('(sp)' in x for _, o, x in e if o.startswith(('vs', 'vl', 'fsw', 'flw'))))


def main():
    rows = json.loads((_ws.resource(SUITE / 'selection.json')).read_text())['rows']
    results = []
    for r in rows:
        meta = json.loads((_ws.resource(ROOT / r['baseline_metadata'])).read_text())
        coords = meta['final_schedule'].strip('()').split(', ')
        axes = {f't{i+1}': a for i, a in enumerate(coords) if a in ('n', 'c', 'k', 'r', 's', 'h', 'w', 't')}
        source_ops = {s[0] for s in statements(_ws.resource(ROOT / r['production_source']), r['function'], axes)}
        x = dict(audit_source(r), asm=audit_asm(r, source_ops))
        b, m = x['main_body'], x['asm']
        unroll = m['fmas'] / b['fmas'] if b['fmas'] else 1
        # Ideal main loop: FMAs, vector loads, slides, one load per distinct scalar, ~4 loop instructions.
        ideal = unroll * (b['fmas'] + b['vector_loads'] + b['slides'] + b['distinct_scalars']) + 4
        x['ideal_instructions'] = round(ideal)
        x['excess_fraction'] = round(max(0.0, 1 - ideal / m['instructions']), 3)
        results.append(x)
    bad = [x for x in results if x['violations']]
    print('SOURCE', len(results), 'kernels;', len(bad), 'with violations',
          dict(collections.Counter(k for x in bad for k in x['violations'])))
    for layout in ('flat', 'nchw', 'nhwc'):
        a = [x for x in results if x['layout'] == layout]
        print(f"{layout}: {len(a)} kernels; vsetvli per function {dict(collections.Counter(x['vsetvli'] for x in a))}; "
              f"asm: compiler vector ops {sum(bool(x['asm']['compiler_added_vector_ops']) for x in a)}, "
              f"vsetvli in main loop {sum(x['asm']['vsetvli'] > 0 for x in a)}, mul in main loop {sum(x['asm']['mul'] > 0 for x in a)}, "
              f"stack in main loop {sum(x['asm']['stack'] > 0 for x in a)}, vector/FP spills {sum(x['asm']['vector_or_fp_stack'] > 0 for x in a)}")
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/n32_exhaustive/placement_audit.json')).write_text(json.dumps(results, indent=1) + '\n')


if __name__ == '__main__':
    main()
