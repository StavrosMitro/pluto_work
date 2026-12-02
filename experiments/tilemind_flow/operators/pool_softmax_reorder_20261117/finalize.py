#!/usr/bin/env python3
"""Bind real axis discovery, cache decisions, exact objects and validation."""
import json
import re
import workflow as w


def main():
    rows = json.loads((w.HERE / 'cases.json').read_text())
    assert len(rows) == 11
    bn = json.loads((w.HERE / 'BN_UNCHANGED.json').read_text())
    assert len(bn) == 216
    for path, digest in bn.items(): assert w.sha(w.ROOT / path) == digest, path
    axes = json.loads((w.RESULTS / 'AXES.json').read_text())
    tiling = json.loads((w.RESULTS / 'TILING.json').read_text())
    assert axes['passed'] == axes['total'] == tiling['passed'] == tiling['total'] == 15
    tests = json.loads((w.RESULTS / 'TESTS.json').read_text())
    assert tests['status'] == 'PASS' and 'Ran 29 tests' in tests['output']
    rvv = json.loads((w.RESULTS / 'rvv/CHECKS.json').read_text())
    assert rvv['passed'] == rvv['total'] == 11
    hardware = {r['source_sha256']: r for r in rvv['checks']}
    native = {stage: json.loads((w.RESULTS / (stage.upper() + '_CHECKS.json')).read_text())
              for stage in ['original', 'scalar', 'reordered', 'tiled', 'host']}
    for stage, report in native.items(): assert report['passed'] == report['total'] == 11
    for row in rows:
        folder = w.ROOT / row['directory']
        for stage, name in [('original','original.c'),('scalar','scalar.c'),('reordered','reordered.c'),('tiled','tiled.c'),('host','host_model.c')]:
            record = next(c for c in native[stage]['checks'] if c['identity'] == row['identity'])
            assert record['source_sha256'] == w.sha(folder / name)
        assert w.sha(folder / 'simple.c') == row['simple_sha256']
        check = hardware[row['simple_sha256']]
        assert check['status'] == 'PASS'
        job = w.HERE / 'validation_rvv' / row['simple_sha256']
        assert w.sha(job / 'driver.c') == check['driver_sha256']
        assert w.sha(job / 'expected.bin') == check['expected_sha256']
        for mode in ['spike','fpga']:
            evidence = check['compile'][mode]
            assert evidence['status'] == 'PASS' and evidence['audit']['whole_vector_spills'] == 0
            assert evidence['audit']['compiler_vector_instructions_outside_asm'] == []
            assert w.sha(w.RESULTS / 'rvv' / row['simple_sha256'] / (mode + '.s')) == evidence['assembly_sha256']
        source = (folder / 'simple.c').read_text()
        assert not re.search(r'\b(?:__riscv_\w+|fv|iv|mv|f_load|f_store|f_vl)\b', source)
        for phase in row['phases']:
            p = w.ROOT / phase['directory']
            probe = json.loads((w.ROOT / phase['probe_report']).read_text())
            model = json.loads((p / 'tiling/tilemind/model.json').read_text())
            result = json.loads((w.ROOT / phase['tiling_report']).read_text())
            assert w.sha(p / 'input.c') == phase['input_sha256'] == probe['source_sha256']
            assert result['validation'] == 'PASS'
            assert phase['generated_to_original'][result['vector_axis']] == phase['vector_axis']
            first_flags = json.loads((w.ROOT / phase['probe_directory'] / 'command.json').read_text())
            final_flags = json.loads((p / 'tiling/pluto/command.json').read_text())
            assert '--prevector' in first_flags and '--prevector' in final_flags
            assert '--nointratileopt' in final_flags and '--intratileopt' not in final_flags
            if phase['vector_axis_kind'] == 'pluto_parallel_pragma':
                assert '--intratileopt' in first_flags
                assert '#pragma vector always' in (w.ROOT / phase['probe_directory'] / 'scheduled.c').read_text()
                assert '#pragma vector always' in (p / 'tiling/pluto/out.c').read_text()
            else:
                assert phase['automatic_vector_pragma'] is False
                assert probe['vector_axis_kind'] == 'reduction'
                assert '#pragma vector always' not in (w.ROOT / phase['automatic_probe_directory'] / 'out.c').read_text()
            phase['vector_axis_after_tiling_verified'] = True
        if row['family'] == 'softmax':
            text = (folder / 'tiled.c').read_text()
            assert text.count('operator_batch++') == 1
            assert all(p['cache_tiles'][p['cache_band_original'].index('n')] == 32 for p in row['phases'])
        row.update(numerical_validation='PASS_3_DATASETS', actual_spike_vlens=[512],
                   compiled_abis=['spike_lp64d','fpga_lp64'], machine_audit='PASS_BOTH_ABIS',
                   overcomputation=False, fpga_executed=False,
                   rvv_report='results/tilemind_flow/operators/pool_softmax_reorder_20261117/rvv/CHECKS.json')
        w.write(folder / 'provenance.json', row)
    w.write(w.HERE / 'cases.json', rows)
    files = list(w.HERE.glob('*.py')) + [w.ROOT / 'tools/tilemind' / f for f in
        ['probe.py','flow.py','kernel.py','frontend.py','input_parser.py','solve.py','test_frontend.py']]
    files += [w.PREVIOUS / f for f in ['vectorize.py','check.py','rvv_check.py']]
    summary = dict(cases=11, pooling_cases=8, softmax_cases=3, phase_models=15,
        pluto_parallel_phase_models=12, custom_reduction_phase_models=3,
        reorder_before_cache_tiling=True, marked_axes_preserved_after_tiling=True,
        native_original_passed=11,native_scalar_passed=11,native_reordered_passed=11,native_tiled_passed=11,native_host_passed=11,
        actual_spike_programs_passed=11, actual_spike_vlen=512, datasets=3,
        abi_object_compilations=22, machine_abi_audits_passed=22,
        compiler_vector_instructions_outside_asm=0, whole_vector_spills=0,
        bn_cases_unchanged=36, bn_source_and_provenance_hashes_unchanged=216,
        tool_tests_passed=29, cache_bytes=2097152, lmul=1, minimum_vlen=512,
        register_unrolling=False, overcomputation=False, fpga_executed=False, cycles_measured=False,
        softmax_single_kernel_with_shared_sample_loop=True,
        report='docs/POOL_SOFTMAX_REORDER_BEFORE_TILING_20261117.md',
        tool_sha256={str(p.relative_to(w.ROOT)):w.sha(p) for p in files})
    w.write(w.RESULTS / 'SUMMARY.json', summary)
    lines = ['# Pooling και Softmax: reordering → vector axis → cache tiling → simple RVV', '',
        'Full MiniVGGNet, batch32, NCHW/NHWC· Softmax NC32×100.', '',
        '**11/11 actual Spike VLEN512 PASS**, 3 datasets. 22 ABI compilations/machine audits PASS. '
        'Οι 36 BN εκδοχές παραμένουν αμετάβλητες.', '',
        '[Αναλυτική αναφορά](../../../docs/POOL_SOFTMAX_REORDER_BEFORE_TILING_20261117.md) · '
        '[Άξονες πριν το tiling](../../../results/operators/pool_softmax_reorder_20261117/AXES.json) · '
        '[Σύνοψη](../../../results/operators/pool_softmax_reorder_20261117/SUMMARY.json)', '',
        '| Case | Αρχικό | Μετά το reordering, πριν cache tiling | Tiled | Simple RVV |',
        '|---|---|---|---|---|']
    for row in rows:
        prefix='/'.join([row['layer'],row['layout'],row['mode']])+'/'
        lines.append('| '+row['identity']+' | [C]('+prefix+'original.c) | [C]('+prefix+'reordered.c) | [C]('+prefix+'tiled.c) | [assembly C]('+prefix+'simple.c) |')
        folder=w.ROOT/row['directory']
        (folder/'README.md').write_text('# '+row['identity']+'\n\n'
            '[Reordered](reordered.c) · [Tiled](tiled.c) · [Simple RVV](simple.c) · [Provenance](provenance.json)\n\n'
            'Pluto pragmas are retained. Private `tilemind reduction` markers identify custom reductions.\n')
    lines += ['', '## Φάσεις και πραγματικά επιλεγμένα tiles', '',
        '| Case/phase | Axis | Προέλευση | Band | Tiles | Probe | Tiled phase |',
        '|---|---|---|---|---|---|---|']
    for row in rows:
        for p in row['phases']:
            prefix='/'.join([row['layer'],row['layout'],row['mode'],'phases',p['name']])+'/'
            kind='Pluto pragma' if p['vector_axis_kind']=='pluto_parallel_pragma' else 'custom ordered reduction'
            lines.append('| '+row['identity']+'/'+p['name']+' | '+p['vector_axis']+' | '+kind+' | '+','.join(p['cache_band_original'])+' | '
                +','.join(map(str,p['cache_tiles']))+' | [C]('+prefix+'probe_v2/scheduled.c) | [C]('+prefix+'tiling/pluto/out.c) |')
    (w.DEST/'README.md').write_text('\n'.join(lines)+'\n')
    print(json.dumps(summary,indent=2))


if __name__ == '__main__': main()
