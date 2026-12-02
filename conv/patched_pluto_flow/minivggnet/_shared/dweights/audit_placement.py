#!/usr/bin/env python3
"""Placement audit of the generated dW RVV kernels: where every vsetvli, load and store sits.

source  every rvv.c in rvv_unrolled: the loop nest around each inline-asm instruction.
          R1 vsetvli: NCHW/NHWC once per function outside all loops; Flat additionally one per strip.
          R2 accumulator init/load/store/reduction never inside the n,h,w reduction loops.
          R3 no vector address loaded twice in one innermost body; NHWC one G vector per body.
asm     the board build (fpga/dinput_sweep FLAGS) of the dW suite kernels: compiler-added vector
        instructions, vsetvli inside loops, stack traffic and instruction mix of the innermost FMA loop.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import collections, concurrent.futures, csv, json, re, sys; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled')
REDUCTION = {'n', 'h', 'w'}
STR = re.compile(r'"(?:\\.|[^"\\])*"')


def operands(text):
    """Constraint expressions of one asm statement, outputs then inputs (%0, %1, ...)."""
    result = []
    for m in re.finditer(r'"[=+&]*[a-z]+"\(', text):
        depth, i = 1, m.end()
        while depth:
            depth += {'(': 1, ')': -1}.get(text[i], 0); i += 1
        result.append(text[m.end():i - 1])
    return result


def statements(path):
    """(instruction, operand expressions, enclosing for-loop variables, loop-instance key) per asm instruction."""
    lines = path.read_text().splitlines()
    start = lines.index('void dweight(void)')
    stack, pending, out, opened = [], None, [], 0
    for line in lines[start + 1:]:
        if pending is not None:
            pending[0] += ' ' + line
        elif 'asm volatile' in line:
            fors = [(v, i) for kind, v, i in stack if kind == 'for']
            pending = [line, [v for v, _ in fors], tuple(i for _, i in fors)]
        if pending is not None and pending[0].rstrip().endswith(');'):
            text, loops, scope = pending; pending = None
            template = ''.join(json.loads(s) for s in STR.findall(text.split(':')[0]))
            args = operands(text)
            for instruction in template.split('\n\t'):
                op = instruction.split()[0]
                used = [args[int(i)] for i in re.findall(r'%(\d+)', instruction)]
                out.append((op, instruction, used, loops, scope))
            continue
        if pending is not None:
            continue
        bare = STR.sub('""', line)
        for _ in range(bare.count('}')):
            stack.pop()
        if bare.count('{'):
            m = re.match(r'\s*(?:\}\s*)?for \((?:long )?(?:(\w+) =|; (\w+))', bare)
            opened += 1
            stack.append(('for', m[1] or m[2], opened) if m else ('block', None, opened))
            stack += [('block', None, opened)] * (bare.count('{') - 1)
    assert not stack, path
    return out


def audit_source(row):
    path = _ws.resource(_ws.resource(ROOT / row['directory']) / 'rvv.c')
    layout = row['layout']
    found = collections.Counter()
    items = statements(path)
    vsetvli = [s for s in items if s[0] == 'vsetvli']
    outside = [s for s in vsetvli if not s[3]]
    strip = [s for s in vsetvli if s[3]]
    if layout in ('nchw', 'nhwc') and (len(vsetvli) != 1 or strip): found['R1_vsetvli_not_once_outside_loops'] += 1
    # Flat: dynamic strip mining, one vsetvli directly in each strip loop and nowhere else in n,h,w.
    if layout == 'flat' and any(REDUCTION & set(s[3]) and s[3][-1] != 'lbv' for s in vsetvli):
        found['R1_flat_vsetvli_outside_strip'] += 1
    found['flat_strip_vsetvli'] = sum(1 for s in strip if REDUCTION & set(s[3]))
    for op, ins, used, loops, _ in items:
        inside = bool(REDUCTION & set(loops))
        touches_o = any(u.lstrip('&').startswith('O[') for u in used)
        if inside and (op in ('vmv.v.i', 'vmv.s.x', 'vfredusum.vs', 'vfmv.f.s', 'vse32.v') or touches_o):
            found['R2_accumulator_op_in_reduction'] += 1
    depth = max(len(s[3]) for s in items if s[0].startswith('vfmacc'))
    bodies = collections.defaultdict(list)
    for s in items:
        if len(s[3]) == depth and REDUCTION & set(s[3]):
            bodies[s[4]].append(s)
    for body in bodies.values():
        loads = [s[2][0] for s in body if s[0] == 'vle32.v']
        if len(loads) != len(set(loads)): found['R3_duplicate_vector_load'] += 1
        if layout == 'nhwc' and [l.split('[')[0] for l in loads] != ['&G']: found['R3_nhwc_not_one_G_vector'] += 1
    fmas = sum(s[0].startswith('vfmacc') for b in bodies.values() for s in b)
    scalar = sum(1 for b in bodies.values() for s in b if s[0].endswith('.vf') and s[2] and '[' in s[2][0])
    return dict(group=row['group'], name=row['name'], layout=layout, lmul=int(row['lmul']),
                vsetvli_outside_loops=len(outside), vsetvli_in_reduction=found.pop('flat_strip_vsetvli', 0),
                innermost_fmas=fmas, innermost_scalar_memory_operands=scalar,
                innermost_vector_loads=sum(s[0] == 'vle32.v' for b in bodies.values() for s in b),
                violations=dict(found))


def disassemble(row, scratch):
    sys.path.insert(0, str(_ws.resource(_workspace_root / 'tools/fpga'))); import dinput_sweep as sweep
    d = _ws.resource(_ws.resource(scratch / row['group']) / row['name']); d.mkdir(parents=True, exist_ok=True)
    obj = _ws.resource(d / 'rvv.o')
    subprocess.run([str(sweep.CC), *sweep.FLAGS, '-c', str(_ws.resource(_ws.resource(ROOT / row['directory']) / 'rvv.c')), '-o', str(obj)], check=True,
                   capture_output=True)
    dis = subprocess.run([str(_ws.resource(sweep.CC.with_name('llvm-objdump'))), '--no-show-raw-insn', '--mattr=+v,+f', '-d',
                          str(obj)], check=True, capture_output=True, text=True).stdout
    entries = [(int(m[1], 16), m[2], m[3]) for line in dis.splitlines()
               if (m := re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', line))]
    return entries


def audit_asm(job):
    row, scratch, source = job
    entries = disassemble(row, scratch)
    loops = []
    for address, op, args in entries:
        target = re.search(r'0x([0-9a-f]+)', args)
        if op.startswith(('b', 'j')) and target and int(target[1], 16) < address:
            loops.append((int(target[1], 16), address))
    def inside(a): return [l for l in loops if l[0] <= a <= l[1]]
    vector = [e for e in entries if e[1].startswith('v')]
    vsetvli = [e for e in entries if e[1] == 'vsetvli']
    fma_loops = [l for l in loops if any(l[0] <= a <= l[1] and o.startswith('vfmacc') for a, o, _ in entries)]
    inner = [l for l in fma_loops if not any(l[0] <= q[0] and q[1] <= l[1] and q != l for q in fma_loops)]
    def accumulators(l): return len({x.split(',')[0] for a, o, x in entries if l[0] <= a <= l[1] and o.startswith('vfmacc')})
    # Main output region: the innermost FMA loop with the most distinct accumulators.
    main = max(inner, key=lambda l: (accumulators(l), sum(l[0] <= a <= l[1] and o.startswith('vfmacc') for a, o, _ in entries)))
    stack_any = sum('(sp)' in a for l in inner for addr, o, a in entries if l[0] <= addr <= l[1])
    body = [e for e in entries if main[0] <= e[0] <= main[1]]
    ops = collections.Counter(o for _, o, _ in body)
    mix = dict(instructions=len(body), fmas=sum(v for o, v in ops.items() if o.startswith('vfmacc')),
               vector_loads=sum(v for o, v in ops.items() if o.startswith('vle')),
               slides=ops['vfslide1down.vf'], scalar_fp_loads=ops['flw'],
               stack=sum('(sp)' in a for _, o, a in body if o in ('ld', 'sd', 'lw', 'sw', 'flw', 'fsw', 'fld', 'fsd')),
               multiplies=sum(v for o, v in ops.items() if o.startswith(('mul', 'div', 'rem'))),
               vsetvli=ops['vsetvli'], branches=sum(v for o, v in ops.items() if o.startswith(('b', 'j'))))
    mix['other_scalar'] = mix['instructions'] - mix['fmas'] - mix['vector_loads'] - mix['slides'] - mix['scalar_fp_loads'] - mix['vsetvli']
    source_vector = collections.Counter(s[0] for s in source)
    asm_vector = collections.Counter(o for _, o, _ in vector)
    return dict(group=row['group'], name=row['name'], layout=row['layout'], lmul=int(row['lmul']),
                compiler_added_vector_ops=sorted(set(asm_vector) - set(source_vector)),
                vsetvli_total=len(vsetvli), vsetvli_in_loops=sum(bool(inside(a)) for a, _, _ in vsetvli),
                vsetvli_in_innermost_fma_loop=mix['vsetvli'], innermost=mix, stack_in_any_innermost_fma_loop=stack_any,
                function_stack_vector_or_fp=sum('(sp)' in a for _, o, a in entries if o.startswith(('vs', 'vl', 'fsw', 'flw', 'fsd', 'fld'))))


def main():
    rows = json.loads((_ws.resource(OUT / 'selection.json')).read_text())['rows']
    source = [audit_source(r) for r in rows]
    bad = [r for r in source if r['violations']]
    print('SOURCE', len(source), 'kernels;', len(bad), 'with violations', collections.Counter(k for r in bad for k in r['violations']))
    sys.path.insert(0, str(_ws.resource(_workspace_root / 'tools/fpga'))); import dweights_exhaustive as ex
    catalogue = [r for r in csv.DictReader(ex.CATALOGUE.open()) if r['N'] == '32' and r['Un'] == '1']
    suite = {(r['group'], r['name']) for layout in ('flat', 'nchw', 'nhwc') for layer in ex.sweep.base.LAYERS
             for r, *_ in ex.space(catalogue, layout, layer)}
    chosen = [r for r in rows if (r['group'], r['name']) in suite]
    scratch = _ws.resource(Path('/tmp/claude-1000/-home-stavros-pluto-work/e343964c-6ecc-4c31-8847-d8298b059ed1/scratchpad/placement'))
    jobs = [(r, scratch, statements(_ws.resource(_ws.resource(ROOT / r['directory']) / 'rvv.c'))) for r in chosen]
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        asm = list(pool.map(audit_asm, jobs))
    print('ASM', len(asm), 'suite kernels; compiler-added vector ops:', sum(bool(a['compiler_added_vector_ops']) for a in asm),
          '; vsetvli in innermost FMA loop:', collections.Counter((a['layout'], a['vsetvli_in_innermost_fma_loop']) for a in asm),
          '; innermost stack accesses:', sum(a['innermost']['stack'] for a in asm),
          '; innermost multiplies:', sum(a['innermost']['multiplies'] for a in asm),
          '; function vector/FP stack accesses:', sum(a['function_stack_vector_or_fp'] for a in asm))
    (_ws.resource(OUT / 'placement_audit.json')).write_text(json.dumps(dict(source=source, asm=asm, flags='fpga/dinput_sweep.FLAGS'), indent=1) + '\n')


if __name__ == '__main__':
    main()
