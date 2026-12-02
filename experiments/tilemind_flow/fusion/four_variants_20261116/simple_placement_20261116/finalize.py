#!/usr/bin/env python3
"""Bind the twelve reviewed simple sources to their actual validation artifacts.

Keep the unchanged unroll pool's original compiler/test evidence, and retain
the previous combined reports before replacing their twelve baseline rows.
"""
import copy
import json
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import run

RESULTS = run.ROOT / 'results/tilemind_flow/fusion/four_variants_20261116'
REVIEW = RESULTS / 'simple_placement'
ASM = RESULTS / 'asm'
REPORT = 'docs/FUSION_SIMPLE_PLACEMENT_REVIEW_20261116.md'


def read(path):
    return json.loads(path.read_text())


def preserve(path, name):
    target = REVIEW / name
    if not target.exists():
        target.write_bytes(path.read_bytes())
    return read(target)


def object_audit(text):
    return dict(
        vector_fma=len(re.findall(r'\bvfmacc\.', text)),
        relu_max=len(re.findall(r'\bvfmax\.', text)),
        ordered_reductions=len(re.findall(r'\bvfredosum\.', text)),
        whole_vector_spills=len(re.findall(r'\bv(?:s[1248]r|l[1248]re\d+)\.v', text)),
        scalar_stack_access_sites=len(re.findall(
            r'\b(?:ld|sd|lw|sw|fld|fsd|flw|fsw)\b[^\n]*\(sp\)', text)))


def main():
    simple = read(HERE.parent / 'ASM_SIMPLE.json')
    unrolls = read(HERE.parent / 'ASM_ALL.json') + read(HERE.parent / 'ASM_CONTROLS.json')
    expected_unrolls = read(HERE / 'UNROLL_HASHES.json')
    assert len(simple) == 12 and len(unrolls) == len(expected_unrolls) == 3312
    for source, digest in expected_unrolls.items():
        assert run.sha(run.ROOT / source) == digest, source
    checks = read(REVIEW / 'CHECKS.json')
    audited = read(REVIEW / 'PLACEMENT_AUDIT.json')
    objects = {x['identity']: x for x in read(REVIEW / 'OBJECTS.json')}
    counts = {(x['layout'], x['variant']): x for x in read(HERE / 'COUNTS.json')['checks']}
    assert checks['passed'] == checks['total'] == audited['passed'] == audited['total'] == 12
    assert read(REVIEW / 'TU_CHECK.json')['status'] == 'PASS'
    bound = {x['identity']: x for x in checks['checks']}
    audit_rows = {(x['layout'], x['variant']): x for x in audited['checks']}
    new_build = []
    for row in simple:
        identity = row['layout'] + '_' + row['variant'] + '_simple'
        check = bound[identity]
        obj = objects[identity]
        digest = run.sha(run.ROOT / row['source'])
        assert digest == row['source_sha256'] == check['source_sha256'] == obj['source_sha256']
        assert digest == counts[(row['layout'], row['variant'])]['after_sha256']
        assert digest == audit_rows[(row['layout'], row['variant'])]['source_sha256']
        assert check['status'] == check['host_model']['status'] == check['spike']['512']['status'] == 'PASS'
        assert check['spike']['512']['datasets'] == 3
        assert run.sha(run.ROOT / row['tiled_source']) == row['tiled_sha256']
        for mode in ['spike', 'fpga']:
            compiled = check['compile'][mode]
            assert compiled['status'] == 'PASS'
            command = compiled['command']
            assert all(flag in command for flag in ['-scalable-vectorization=off',
                       '-riscv-v-vector-bits-min=0', '-mno-implicit-float'])
            for name in [mode + '.s', mode + '_asm.txt']:
                assert run.sha(REVIEW / identity / name) == obj['files'][name]
            audit = object_audit((REVIEW / identity / (mode + '_asm.txt')).read_text())
            assert audit['whole_vector_spills'] == 0 and audit['relu_max'] > 0
            new_build.append(dict(source=row['source'], source_sha256=digest, mode=mode,
                command=command, status='PASS', audit=audit,
                binary_sha256=obj['files'][mode + '.o'], compiler_output=compiled['output'],
                compiler_policy='explicit_vector_assembly_simple_placement',
                artifact_report=str((REVIEW / 'OBJECTS.json').relative_to(run.ROOT))))
        row.update(compiled=True, actual_spike_vlens=[512],
            numerical_validation='PASS_AT_LISTED_VLENS', target_profile_spike_validated=True,
            placement_report=REPORT, placement_machine_audit='PASS_BOTH_ABIS',
            validation_report=str((REVIEW / 'CHECKS.json').relative_to(run.ROOT)), fpga_executed=False)
        run.write((run.ROOT / row['source']).with_suffix('.json'), row)
    run.write(HERE.parent / 'ASM_SIMPLE.json', simple)

    # Preserve old hashes/results as history, then publish evidence for current sources.
    build = preserve(ASM / 'COMPILE.json', 'POOL_COMPILE_BEFORE.json')
    numerical = preserve(ASM / 'CHECKS.json', 'POOL_NUMERICAL_BEFORE.json')
    active = {r['source_sha256']: r['source'] for r in unrolls + simple}
    old_checks = [copy.deepcopy(c) for c in build['checks'] if c['source_sha256'] in active]
    for c in old_checks:
        c['source'] = active[c['source_sha256']]
        c['compiler_policy'] = 'historical_unroll_pool_unchanged'
    compiled = {(c['source_sha256'], c['mode']): c for c in old_checks + new_build}
    assert len(compiled) == len(active) * 2
    assert all(c['status'] == 'PASS' for c in compiled.values())
    build.update(sources=len(simple) + len(unrolls), unique_sources=len(active),
        object_compilations=len(compiled), passed=len(simple) + len(unrolls), checks=list(compiled.values()),
        compiler_policy_note='Current simple rows use strict explicit-assembly flags. '
            'Unchanged unroll rows retain their original compile commands and evidence.',
        simple_placement_report=REPORT)
    run.write(ASM / 'COMPILE.json', build)
    previous_refs = numerical['references']
    numerical['checks'] = [dict(copy.deepcopy(bound[c['identity']]), reference_set='simple_placement')
        if c['identity'] in bound else dict(c, reference_set='historical_unroll_pool')
        for c in numerical['checks']]
    numerical.update(reference_sets=dict(historical_unroll_pool=previous_refs,
                                         simple_placement=checks['references']),
        reference_selection='Per-check reference_set selects the applicable reference files.',
        simple_placement_report=REPORT)
    run.write(ASM / 'CHECKS.json', numerical)

    cases = read(HERE.parent / 'cases.json')
    for case in cases:
        row = next(x for x in simple if x['layout'] == case['layout'] and x['variant'] == case['variant'])
        case.update(rvv_source=row['source'], rvv_sha256=row['source_sha256'],
            rvv_numerical_validation='PASS', rvv_report=row['validation_report'],
            simple_placement_report=REPORT)
        run.write(run.ROOT / case['directory'] / 'provenance.json', case)
    run.write(HERE.parent / 'cases.json', cases)
    combined = read(ASM / 'SUMMARY.json')
    combined.update(unique_c_sources=len(active), abi_object_compilations=len(compiled),
                    simple_placement_report=REPORT, compiler_policy_mixed=True)
    run.write(ASM / 'SUMMARY.json', combined)
    summary = read(RESULTS / 'SUMMARY.json')
    summary.update(cases=cases, assembly=combined, simple_placement_report=REPORT)
    run.write(RESULTS / 'SUMMARY.json', summary)
    files = [HERE / 'finalize.py', HERE / 'audit.py', HERE / 'tu_check.py', HERE / 'tu_reduction.c']
    files += [HERE.parent / name for name in ['asm_backend.py', 'asm_flow.py', 'asm_compile.py',
              'rvv_code.py', 'simple_placement.py', 'rvv_validate.py', 'test_simple_placement.py']]
    report = dict(simple_sources=12, source_placement_passed=12, machine_abi_audits_passed=24,
        host_model_passed=12, actual_spike_passed=12, actual_spike_vlen=512, datasets=3,
        observable_arrays=['O', 'R', 'Xnorm', 'Y', 'P', 'PoolIdx', 'bn_mean', 'bn_var',
            'bn_running_mean', 'bn_running_var', 'bn_sum', 'bn_sqsum', 'bn_invstd'],
        abi_compilations_passed=24, tu_reduction_microtest='PASS',
        unchanged_unroll_sources_verified=len(expected_unrolls), fpga_executed=False,
        hardware_cycles_measured=False, before_after_counts=str((HERE / 'COUNTS.json').relative_to(run.ROOT)),
        tool_sha256={str(p.relative_to(run.ROOT)): run.sha(p) for p in files}, report=REPORT)
    run.write(REVIEW / 'SUMMARY.json', report)
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
