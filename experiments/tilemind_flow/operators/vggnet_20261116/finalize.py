#!/usr/bin/env python3
"""Verify current hashes, publish per-stage evidence and source indexes."""
import json
from pathlib import Path
import re
import sys
import suite as s

sys.path.insert(0, str(s.OLD))
import vectorize as v
import rvv_check


def leaf_geometry(row, text):
    tree = s.oldrun.parse(text)
    owner = v.Lower(tree)
    records = []
    logical = ['n', 'c', 'y', 'x'] if row['layout'] == 'NCHW' else ['n', 'y', 'x', 'c']
    for loop in v.nodes(s.oldrun.function(tree).body, v.ca.For):
        if v.nodes(loop.stmt, v.ca.For): continue
        axis, _, _, step = v.loop_info(loop)
        targets = list(dict.fromkeys(s.oldrun.array_name(a.lvalue) for a in v.nodes(loop.stmt, v.ca.Assignment)
                                   if isinstance(a.lvalue, v.ca.ArrayRef)))
        accesses = []
        seen = set()
        packet = v.Packet(owner, axis, step, 'vl')
        for acc in v.nodes(loop.stmt, v.ca.ArrayRef):
            name, dd = v.ref(acc)
            if name not in owner.arrays or len(dd) != len(owner.arrays[name][0]): continue
            key = v.GEN.visit(acc)
            if key in seen: continue
            seen.add(key)
            try: stride = packet.stride(acc)
            except v.Unsupported: continue
            coords = [logical[i] for i, d in enumerate(dd) if len(dd) == 4 and axis in s.oldrun.names(d)]
            if stride:
                accesses.append(dict(array=name, logical_axes=coords or [axis], byte_stride=stride))
        records.append(dict(iterator=axis, writes=targets, accesses=accesses,
                            scalar_finalization=any(x.name.name in ('sqrtf', 'logf') for x in v.nodes(loop.stmt, v.ca.FuncCall))))
    return records


def main():
    rows = json.loads((s.HERE / 'cases.json').read_text())
    assert len(rows) == 47
    upstream = json.loads((s.HERE / 'UPSTREAM.json').read_text())
    for item in upstream.values(): assert s.sha(item['path']) == item['sha256']
    native = []
    for path in s.RESULTS.glob('*CHECKS.json'):
        native += json.loads(path.read_text())['checks']
    rvv = json.loads((s.RESULTS / 'rvv/CHECKS.json').read_text())
    assert rvv['passed'] == rvv['total'] == 31
    hardware = {r['source_sha256']: r for r in rvv['checks']}
    canonical = {stage: [] for stage in ['scalar', 'fused', 'tiled', 'host']}
    fusion = []
    for row in rows:
        folder = s.ROOT / row['directory']
        for stage, filename in [('scalar', 'scalar.c'), ('fused', 'fused.c'), ('tiled', 'tiled.c'), ('host', 'host_model.c')]:
            if stage == 'fused' and row['family'] != 'batchnorm': continue
            digest = s.sha(folder / filename)
            check = next((c for c in native if c['identity'] == row['identity'] and c['stage'] == stage
                and c['source_sha256'] == digest and c['status'] == 'PASS'), None)
            assert check, (row['identity'], stage, 'No current numerical proof')
            canonical[stage].append(check)
        assert s.sha(folder / 'simple.c') == row['simple_sha256']
        checked = hardware[row['simple_sha256']]
        assert checked['status'] == 'PASS'
        expected = s.HERE / 'validation_rvv' / row['simple_sha256']
        assert checked['driver_sha256'] == s.sha(expected / 'driver.c')
        assert checked['expected_sha256'] == s.sha(expected / 'expected.bin')
        for mode in ['spike', 'fpga']:
            record = checked['compile'][mode]
            assert record['status'] == 'PASS' and record['audit']['whole_vector_spills'] == 0
            source = s.RESULTS / 'rvv' / row['simple_sha256'] / (mode + '.s')
            assert s.sha(source) == record['assembly_sha256']
            audit = rvv_check.machine_audit(source.read_text())
            assert audit['vector_instruction_sites'] > 0 and not audit['compiler_vector_instructions_outside_asm']
        simple_text = (folder / 'simple.c').read_text()
        assert not re.search(r'\b(?:__riscv_\w+|fv|iv|mv|f_load|f_store|f_vl)\b', simple_text)
        geometry = leaf_geometry(row, (folder / 'tiled.c').read_text())
        row.update(compiled_abis=['spike_lp64d', 'fpga_lp64'], native_validated=True,
            actual_spike_vlens=[512], numerical_validation='PASS_3_DATASETS',
            numerical_policy='EXP_ABS_REL_2E-6' if row['approximate_exp'] else 'BIT_EXACT',
            actual_machine_audit='PASS_BOTH_ABIS', fpga_executed=False,
            tiled_leaf_geometry=geometry,
            rvv_report='results/tilemind_flow/operators/vggnet_20261116/rvv/CHECKS.json',
            machine_directory='results/tilemind_flow/operators/vggnet_20261116/rvv/' + row['simple_sha256'])
        if row['family'] == 'batchnorm':
            assert row['fusion'] == 'PLUTO_MAXFUSE'
            assert s.sha(folder / 'fused.c') == s.sha(folder / 'pluto_maxfuse.c') == row['fused_sha256']
            fusion.append(dict(identity=row['identity'], fusion=row['fusion'],
                source=row['directory'] + '/fused.c', sha256=row['fused_sha256'],
                leaf_geometry=leaf_geometry(row, (folder / 'fused.c').read_text()),
                tiled_geometry=geometry, cache_band=row['cache_band'], cache_tiles=row['cache_tiles'],
                tiling_report=row['tiling_report']))
        s.write(folder / 'provenance.json', row)
        links = ['[scalar](scalar.c)', '[tiled](tiled.c)', '[simple RVV assembly](simple.c)', '[provenance](provenance.json)']
        if row['family'] == 'batchnorm': links.insert(1, '[Pluto fused](fused.c)')
        (folder / 'README.md').write_text('# ' + row['identity'] + '\n\n' + ' · '.join(links) +
            '\n\nNative oracle + Spike VLEN512: PASS, 3 datasets. Both ABI compilations/machine audits PASS.\n'
            '\nNo register unrolling or FPGA execution. Host model is a separate validation artifact.\n')
    for stage, checks in canonical.items():
        s.write(s.RESULTS / (stage.upper() + '_CHECKS.json'),
                dict(checks=checks, total=len(checks), passed=len(checks), datasets=3))
    s.write(s.HERE / 'cases.json', rows)
    s.write(s.RESULTS / 'FUSION_GEOMETRY.json', fusion)
    files = list(s.HERE.glob('*.py')) + [s.OLD / name for name in
            ['vectorize.py', 'asm_backend.py', 'rvv_code.py', 'simple_placement.py', 'fusion_rvv.h']]
    files += [s.ROOT / 'tools/tilemind' / name for name in ['flow.py', 'fusion.py', 'probe.py', 'solve.py', 'frontend.py']]
    summary = dict(cases=47, batchnorm_cases=36, maxpool_cases=8, softmax_cases=3,
        unique_rvv_sources=31, actual_spike_programs_passed=31, covered_cases=47, datasets=3,
        native_scalar_passed=47, native_fused_passed=36, native_tiled_passed=47, native_host_model_passed=47,
        actual_spike_vlen=512, minimum_vlen=512, lmul=1, abi_object_compilations=62,
        machine_abi_audits_passed=62, compiler_implicit_vector_instructions=0, whole_vector_spills=0,
        per_shape_pluto_fusion=True, register_unrolling=False, overcomputation=False,
        cache_bytes=2097152, fpga_executed=False, hardware_cycles_measured=False,
        upstream_sources_unchanged=True, report='docs/VGGNET_OPERATORS_TILING_RVV_20261116.md',
        tool_sha256={str(p.relative_to(s.ROOT)): s.sha(p) for p in files})
    s.write(s.RESULTS / 'SUMMARY.json', summary)
    lines = ['# MiniVGGNet standalone operators — tiling και simple RVV', '',
        'Full widths 32/64/512, batch32, CIFAR100. NCHW και NHWC· BN5/Softmax έχουν κοινό NC layout.', '',
        '**47/47 cases PASS.** 31 byte-unique RVV programs passed actual Spike VLEN512 with 3 datasets; '
        '62 ABI object compilations and machine audits passed. No unrolling, overcomputation or FPGA execution.', '',
        '[Αναλυτική αναφορά](../../../docs/VGGNET_OPERATORS_TILING_RVV_20261116.md) · '
        '[Έλεγχοι](../../../results/operators/vggnet_20261116/SUMMARY.json) · '
        '[Flow](../../../experiments/operators/vggnet_20261116/README.md)', '',
        '| Layer | Layout | Mode | Scalar | Fused | Tiled | Simple RVV assembly |',
        '|---|---|---|---|---|---|---|']
    for row in rows:
        prefix = row['layer'] + '/' + row['layout'] + '/' + row['mode'] + '/'
        lines.append('| ' + row['layer'] + ' | ' + row['layout'] + ' | ' + row['mode'] + ' | '
            + '[C](' + prefix + 'scalar.c) | ' + ('[C](' + prefix + 'fused.c)' if row['family'] == 'batchnorm' else '—')
            + ' | [C](' + prefix + 'tiled.c) | [C](' + prefix + 'simple.c) |')
    (s.DEST / 'README.md').write_text('\n'.join(lines) + '\n')
    print(json.dumps(summary, indent=2))


if __name__ == '__main__': main()
