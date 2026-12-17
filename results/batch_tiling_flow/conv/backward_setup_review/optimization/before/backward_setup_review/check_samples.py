#!/usr/bin/env python3
"""Read sampled existing kernels/objects; write review evidence only.

No compilation, simulation, kernel regeneration, or device access.
"""
import ast
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import subprocess

from pycparser import c_ast as ca, c_generator, c_parser

ROOT = Path(__file__).resolve().parents[1]
OUT = Path(__file__).resolve().parent
GEN = c_generator.CGenerator()


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def loopvar(node):
    if isinstance(node.init, ca.DeclList):
        return node.init.decls[0].name
    if isinstance(node.init, ca.Assignment):
        return node.init.lvalue.name
    if isinstance(node.next, ca.Assignment):
        return node.next.lvalue.name
    return node.next.expr.name


def source_events(path):
    source = path.read_text()
    blocks = []

    def replace(match):
        strings = re.match(r'\s*((?:"(?:\\.|[^"\\])*"\s*)+)', match[1])[1]
        template = ''.join(ast.literal_eval(s) for s in re.findall(r'"(?:\\.|[^"\\])*"', strings))
        blocks.append(dict(line=source.count('\n', 0, match.start()) + 1,
                           instructions=template.split(), template=template,
                           statement=match[0]))
        return f'REVIEW_ASM_{len(blocks)-1}();' + '\n' * match[0].count('\n')

    clean = re.sub(r'asm volatile\((.*?)\);', replace, source, flags=re.S)
    clean = re.sub(r'/\*.*?\*/|//[^\n]*', '', clean, flags=re.S)
    clean = 'typedef unsigned long size_t;\n' + '\n'.join(
        line for line in clean.splitlines() if not line.lstrip().startswith('#'))
    tree = c_parser.CParser().parse(clean)
    events = []

    loop_number = 0

    def walk(node, loops=(), conditions=()):
        nonlocal loop_number
        if isinstance(node, ca.For):
            loop_number += 1
            frame = dict(id=loop_number, variable=loopvar(node), condition=GEN.visit(node.cond))
            walk(node.stmt, loops + (frame,), conditions)
            return
        if isinstance(node, ca.If):
            condition = GEN.visit(node.cond)
            walk(node.iftrue, loops, conditions + (condition,))
            if node.iffalse:
                walk(node.iffalse, loops, conditions + ('else: ' + condition,))
            return
        if isinstance(node, ca.FuncCall) and node.name.name.startswith('REVIEW_ASM_'):
            block = blocks[int(node.name.name[len('REVIEW_ASM_'):])]
            for instruction in block['template'].splitlines():
                events.append(dict(line=block['line'], instruction=instruction.strip(),
                                   opcode=instruction.split()[0], loops=list(loops),
                                   conditions=list(conditions), statement=block['statement']))
            return
        for _, child in node.children():
            walk(child, loops, conditions)

    walk(tree)
    return events


def scope(event):
    return tuple(x['variable'] for x in event['loops'])


def loop_path(event):
    return tuple(x['id'] for x in event['loops'])


def inspect_source(path, family, layout):
    events = source_events(path)
    zeros = [e for e in events if e['opcode'] == 'vmv.v.i']
    configs = [e for e in events if e['opcode'] == 'vsetvli']
    fmas = [e for e in events if e['opcode'].startswith('vfmacc')]
    reductions = [e for e in events if e['opcode'] == 'vfredusum.vs']
    stores = [e for e in events if e['opcode'] == 'vse32.v']
    assert zeros and configs and fmas
    if family == 'dweights' and layout != 'nhwc':
        assert reductions
        for e in zeros + reductions:
            assert not {'n', 'h', 'lbv'} & set(scope(e)), (path, e)
        for e in fmas:
            assert 'n' in scope(e) and 'lbv' in scope(e)
        for e in zeros:
            same = [r for r in reductions if loop_path(r) == loop_path(e)]
            assert same and max(x['line'] for x in same) > e['line']
        placement = 'Accumulator zero and horizontal sums outside n/h/strip; dynamic vset inside spatial reduction.'
    else:
        strip = 'di_x' if family == 'dinput' else 'lbv'
        assert not reductions
        strip_configs = [e for e in configs if strip in scope(e)]
        for config in strip_configs:
            same_zeros = [e for e in zeros if loop_path(e) == loop_path(config)]
            same_stores = [e for e in stores if loop_path(e) == loop_path(config)]
            nested_fmas = [e for e in fmas if loop_path(e)[:len(loop_path(config))] == loop_path(config)]
            assert same_zeros and same_stores and nested_fmas
            assert config['line'] < min(e['line'] for e in same_zeros)
            assert max(e['line'] for e in same_zeros) < min(e['line'] for e in nested_fmas)
            assert max(e['line'] for e in nested_fmas) < min(e['line'] for e in same_stores)
            assert all(len(scope(e)) > len(scope(config)) for e in nested_fmas)
            assert not any(loop_path(e)[:len(loop_path(config))] == loop_path(config)
                           and len(scope(e)) > len(scope(config)) for e in configs)
        assert len(strip_configs) == len(configs)
        placement = 'One configuration and accumulator initialization/load per output strip; complete reduction before stores.'
    selected = []
    for opcode in ('vsetvli', 'vmv.v.i', 'vfmacc.vv', 'vfmacc.vf', 'vfredusum.vs', 'vse32.v'):
        selected.extend([e for e in events if e['opcode'] == opcode][:3])
    for e in selected:
        e.pop('statement')
    return dict(placement_checks='PASS', observation=placement,
                static_source_instruction_counts=dict(Counter(e['opcode'] for e in events)),
                representative_scopes=selected)


def inspect_assembly(path, linked):
    tool = '/home/stavros/ara/install/riscv-llvm/bin/llvm-objdump'
    args = [tool, '--no-show-raw-insn', '--mattr=+v,+f', '-d', str(path)]
    if linked:
        args.insert(-1, '--disassemble-symbols=dweight')
    dis = subprocess.run(args, capture_output=True, text=True, check=True).stdout
    entries = []
    for line in dis.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)', line)
        if m:
            entries.append((int(m[1], 16), m[2], m[3]))
    result = dict(path=str(path.relative_to(ROOT)), sha256=sha(path), linked=linked,
                  static_instruction_counts=dict(Counter(o for _, o, _ in entries if o.startswith(('vset', 'vmv.v.i', 'vfred')))))
    if linked:
        loops = []
        for address, op, operands in entries:
            match = re.search(r'0x([0-9a-f]+)', operands)
            if not op.startswith(('b', 'j')) or not match:
                continue
            start = int(match[1], 16)
            body = [e for e in entries if start <= e[0] <= address]
            if start < address and any(o.startswith('vfmacc') for _, o, _ in body):
                loops.append((start, address, body))
        inner = [p for p in loops if not any(p[0] <= q[0] and q[1] < p[1] for q in loops)]
        main = max(inner, key=lambda p: sum(o.startswith('vfmacc') for _, o, _ in p[2]))
        result['main_inner_loop'] = dict(start=hex(main[0]), end=hex(main[1]),
            instructions=len(main[2]), vector_fmas=sum(o.startswith('vfmacc') for _, o, _ in main[2]),
            vsetvli=sum(o == 'vsetvli' for _, o, _ in main[2]),
            accumulator_zeros=sum(o == 'vmv.v.i' for _, o, _ in main[2]),
            horizontal_reductions=sum(o == 'vfredusum.vs' for _, o, _ in main[2]))
    return result


def main():
    numeric = json.loads((ROOT/'dweights/rvv_unrolled/spike_summary.json').read_text())
    samples = []
    for sample in numeric['results']:
        row = sample['row']
        source = ROOT/row['directory']/'rvv.c'
        assert sha(source) == sample['key']['source']
        folder = ROOT/'backward_validation/direct'/row['directory'].replace('/', '__')
        binary = folder/'sample.elf'
        assert sha(binary) == sample['artifacts']['sample.elf']
        samples.append((source, 'dweights', row['layout'], binary, True))
    extra = ROOT/'dweights/rvv_unrolled/nchw_conv2_2_n16/k1c2r1s3_n2_m2_sl/rvv.c'
    samples.append((extra, 'dweights', 'nchw', None, False))
    specimens = json.loads((ROOT/'dinput/fpga_batch_only/production_validation/specimens.json').read_text())
    for sample in specimens:
        source = ROOT/'dinput/fpga_batch_only/production'/sample['group']/sample['name']/'rvv.c'
        assert sha(source) == sample['artifacts']['rvv.c']
        samples.append((source, 'dinput', sample['group'].split('_')[0], Path(sample['object_path']), False))
    results = []
    for source, family, layout, binary, linked in samples:
        result = dict(source=str(source.relative_to(ROOT)), sha256=sha(source), family=family, layout=layout,
                      source_review=inspect_source(source, family, layout))
        if binary:
            result['assembly_review'] = inspect_assembly(binary, linked)
        assert sha(source) == result['sha256']
        results.append(result)
    report = dict(samples=len(results), source_scope_checks='PASS',
                  performance_conclusion='dW spatial dynamic configuration has avoidable repetitions for target/span combinations with invariant VL; source correctness PASS is not minimal-overhead certification.',
                  new_compilations=0, new_spike_runs=0, fpga_access=False, kernels_changed=False,
                  assembly_scope='Six linked dW kernels with resolved loop branches; four retained dInput objects inspected for emitted instructions. Inner-loop detection is an interval heuristic, not a full CFG proof.',
                  results=results)
    (OUT/'summary.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps({k:v for k,v in report.items() if k != 'results'}, indent=2))


if __name__ == '__main__':
    main()
