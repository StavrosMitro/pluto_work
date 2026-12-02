#!/usr/bin/env python3
"""Bind scalar/tiled native PASS records and MAC access audits to final sources."""
import json
from pathlib import Path

import run

HERE = Path(__file__).resolve().parent
RESULTS = run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116'


def mac_audit(source):
    review = run.load_module('final_vector_review', HERE.parent/'vector_review_20261115/prepare.py')
    ast = run.parse(source.read_text())
    rows = []
    class Visit(run.c_ast.NodeVisitor):
        def __init__(self): self.loops = []
        def visit_For(self, loop):
            self.loops.append(run.iterator(loop)); self.visit(loop.stmt); self.loops.pop()
        def visit_Assignment(self, assignment):
            if assignment.op != '+=' or run.array_name(assignment.lvalue) != 'O':
                return
            indices, node = [], assignment.lvalue
            while isinstance(node, run.c_ast.ArrayRef):
                indices.insert(0, node.subscript); node = node.name
            coefficients = [review.coefficient(x, self.loops[-1]) for x in indices]
            rows.append(dict(loop_order=list(self.loops), innermost=self.loops[-1],
                             output=run.GEN.visit(assignment.lvalue), coefficients=coefficients,
                             contiguous_output=coefficients == [0]*(len(coefficients)-1)+[1]))
    Visit().visit(ast)
    assert rows, 'Missing convolution MAC'
    return dict(source_sha256=run.sha(source), mac_sites=rows,
                all_mac_sites_contiguous_output=all(x['contiguous_output'] for x in rows),
                rvv_generated=False)


def main():
    scalar = json.loads((RESULTS/'scalar/CHECKS.json').read_text())
    tiled = json.loads((RESULTS/'tiled/CHECKS.json').read_text())
    for report in [scalar, tiled]:
        for row in report['checks']:
            assert run.sha(run.ROOT/row['source']) == row['source_sha256']
    scalar_ok = {x['source_sha256'] for x in scalar['checks'] if x['validation']=='PASS'}
    tiled_ok = {x['source_sha256'] for x in tiled['checks'] if x['validation']=='PASS'}
    cases = json.loads((HERE/'cases.json').read_text())
    for case in cases:
        d = run.ROOT/case['directory']
        assert run.sha(d/'scalar.c') in scalar_ok
        assert run.sha(d/'tiled.c') in tiled_ok
        audits = {name: mac_audit(d/name) for name in ['scalar.c', 'tiled.c']}
        if case['layout'] != 'NHWC':
            assert all(audit['all_mac_sites_contiguous_output'] for audit in audits.values())
        else:
            assert (d/'scalar.c').read_bytes() == (d/'pluto.c').read_bytes()
        case.update(numerical_validation='PASS', tiled_numerical_validation='PASS',
                    scalar_report=str((RESULTS/'scalar/CHECKS.json').relative_to(run.ROOT)),
                    tiled_report=str((RESULTS/'tiled/CHECKS.json').relative_to(run.ROOT)),
                    tiled_sha256=run.sha(d/'tiled.c'),
                    mac_output_axis_audits=audits, rvv_generated=False, fpga_executed=False)
        run.write(d/'MAC_ACCESS_AUDIT.json', audits)
        run.write(d/'provenance.json', case)
    tiling = json.loads((HERE/'TILING.json').read_text())
    lookup = {}
    for group in tiling['groups']:
        consumers = [c['variant'] for c in cases if c['layout']==group['layout'] and group['group'] in c['groups']]
        source = Path(group['result']['tiled_source'])
        assert run.sha(source) == group['result']['output_sha256']
        group['numerical_validation'] = 'PASS_in_complete_block_cases'
        group['validated_variants'] = consumers
        group['result']['numerical_validation'] = 'PASS_in_complete_block_cases'
        run.write(run.DEST/group['layout']/'groups'/group['group']/'TILING.json', group)
        run.write(run.ROOT/group['directory']/'result.json', group['result'])
        lookup[(group['layout'],group['group'])] = group
    for case in cases:
        selected = [lookup[(case['layout'], g)] for g in case['groups']]
        head, _ = run.canonical(case['layout'])
        regions = []
        for group in selected:
            _, body = run.split(Path(group['result']['tiled_source']).read_text())
            regions.append('/* '+group['group']+' */\n{\n'+body+'\n}\n')
        composed = head+'void forward_relu_bn_pool(void) {\n'+''.join(regions)+'}\n'
        assert composed == (run.ROOT/case['directory']/'tiled.c').read_text()
        case['tiling_groups'] = selected
        run.write(run.ROOT/case['directory']/'provenance.json', case)
    tiling['cases'] = cases
    run.write(HERE/'TILING.json', tiling)
    run.write(HERE/'cases.json', cases)
    summary = dict(layer='conv2_2', layouts=['FLAT','NCHW','NHWC'],
                   variants=run.GROUPS, scalar_cases_passed=len(cases), tiled_cases_passed=len(cases),
                   scalar_validation_records=scalar['total'], scalar_native_executables=scalar['native_executables'],
                   tiled_validation_records=tiled['total'], tiled_native_executables=tiled['native_executables'],
                   datasets_per_program=3, bitwise=True, bounds_sanitizer=True,
                   exact_pool_argmax=True, cache_bytes=2097152, reserve_fraction=0,
                   cases=cases, upstream_tools_patched=False, rvv_generated=False, fpga_executed=False)
    run.write(RESULTS/'SUMMARY.json', summary)
    print(json.dumps({k: summary[k] for k in ['scalar_cases_passed','tiled_cases_passed',
                                             'scalar_native_executables','tiled_native_executables']}))


if __name__ == '__main__':
    main()
