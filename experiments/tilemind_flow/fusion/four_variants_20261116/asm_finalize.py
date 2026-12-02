#!/usr/bin/env python3
"""Audit the complete assembly pool, bind compilation/tests, publish indexes."""
import json
import os
from pathlib import Path
import re
import run

HERE=Path(__file__).resolve().parent
RESULTS=run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116/asm'

def main():
    build=json.loads((RESULTS/'COMPILE.json').read_text())
    numerical=json.loads((RESULTS/'CHECKS.json').read_text())
    # Preserve the simulator startup limitation as such, not a numerical fail.
    unsupported=0
    for c in numerical['checks']:
        for vlen,s in c['spike'].items():
            if 'vlen must be <= 4096' in s['output']:
                s.update(status='UNSUPPORTED_VLEN',datasets=0)
        if (c['host_model']['status']=='PASS' and all(x['status']=='PASS' for x in c['compile'].values()) and
            c['spike'] and all(x['status']=='UNSUPPORTED_VLEN' for x in c['spike'].values())):
            c['status']='HOST_COMPILE_PASS_SPIKE_UNSUPPORTED';unsupported+=1
        if (RESULTS/c['identity']).is_dir():run.write(RESULTS/c['identity']/'CHECK.json',c)
    numerical.update(unsupported_vlen=unsupported,failed=sum(c['status']=='FAIL' for c in numerical['checks']),
        passed=sum(c['status']=='PASS' for c in numerical['checks']))
    assert numerical['failed']==0
    run.write(RESULTS/'CHECKS.json',numerical)
    simple=json.loads((HERE/'ASM_SIMPLE.json').read_text())
    maximal=json.loads((HERE/'ASM_ALL.json').read_text())
    controls=json.loads((HERE/'ASM_CONTROLS.json').read_text())
    catalogue=json.loads((HERE/'ASM_CATALOGUE.json').read_text())
    assert len(simple)==12 and len(maximal)==catalogue['count']==3288 and len(controls)==24
    assert build['passed']==build['sources']==len(simple)+len(maximal)+len(controls)
    cat={(r['layout'],r['variant'],r['vlen'],r['lmul'],json.dumps(r['factors'],sort_keys=True)):r for r in catalogue['candidates']}
    compiled={(c['source_sha256'],c['mode']):c for c in build['checks']}
    numeric={}
    for c in numerical['checks']:
        if c['status']=='PASS':
            numeric.setdefault(c['source_sha256'],set()).update(int(v) for v,s in c['spike'].items() if s['status']=='PASS')
    cases=json.loads((HERE/'cases.json').read_text())
    for rows,filename in [(simple,'ASM_SIMPLE.json'),(maximal,'ASM_ALL.json'),(controls,'ASM_CONTROLS.json')]:
        for m in rows:
            source=run.ROOT/m['source'];assert run.sha(source)==m['source_sha256']
            assert run.sha(run.ROOT/m['tiled_source'])==m['tiled_sha256']
            assert not re.search(r'\b(?:__riscv_\w+|f_load|f_store|f_vl|fv|iv|mv)\b|fusion_rvv.h',source.read_text())
            for mode in ['spike','fpga']:
                c=compiled[(m['source_sha256'],mode)]
                assert c['status']=='PASS' and c['audit']['whole_vector_spills']==0 and c['audit']['relu_max']>0
            if m.get('maximal'):
                canonical=cat[(m['layout'],m['variant'],m['vlen'],m['lmul'],json.dumps(m['factors'],sort_keys=True))]
                m.update(dimensions=canonical['dimensions'],passes=canonical['passes'])
                factors=m['factors'];dims=m['dimensions'];prod=1
                for axis,value in factors.items():assert 1<=value<=dims[axis];prod*=value
                overhead=5 if m['layout']=='NHWC' else 2
                assert (prod+overhead)*m['lmul']==m['registers']<=32
                assert all(value==dims[axis] or (prod//value*(value+1)+overhead)*m['lmul']>32 for axis,value in factors.items())
                assert max(x['peak_registers'] for x in m['regions'] if x['kind']=='conv')==m['registers']
            assert all(x['peak_registers']<=32 for x in m['regions'])
            m.update(compiled=True,actual_spike_vlens=sorted(numeric.get(m['source_sha256'],set())),
                numerical_validation='PASS_AT_LISTED_VLENS' if m['source_sha256']in numeric else 'not_run_in_spike',
                target_profile_spike_validated=m['vlen']in numeric.get(m['source_sha256'],set()),fpga_executed=False)
            run.write(source.with_suffix('.json'),m)
        run.write(HERE/filename,rows)
    for c in cases:
        s=next(x for x in simple if x['layout']==c['layout'] and x['variant']==c['variant'])
        assert s['target_profile_spike_validated']
        rr=[r for r in maximal+controls if r['layout']==c['layout'] and r['variant']==c['variant']]
        d=run.ROOT/c['directory'];index=d/'rvv_asm/INDEX.md'
        lines=['# '+c['layout']+' / '+c['variant']+' — inline RVV assembly','',
            '[Simple χωρίς unroll](simple.c) · [Κανόνες και flow]('+os.path.relpath(HERE/'ASM_README.md',index.parent)+')','',
            str(sum(r.get('maximal',False) for r in rr))+' maximal configurations, '+str(sum(bool(r.get('historical_controls')) for r in rr))+' historical controls. Όλα compile PASS για τα δύο ABIs.','',
            '| VLEN | LMUL | Factors | Conv regs | Πραγματικά Spike VLENS | C |','|---|---|---|---|---|---|']
        for r in rr:
            name=Path(r['source']).name;f=' '.join('U'+axis+'='+str(r['factors'][axis]) for axis in ['n','k','h','w','v'] if axis in r['factors'])
            lines.append('| '+str(r['vlen'])+' | '+str(r['lmul'])+' | '+f+' | '+str(r['registers'])+' | '+','.join(map(str,r['actual_spike_vlens']))+' | ['+name+']('+name+') |')
        index.write_text('\n'.join(lines)+'\n')
        (d/'rvv/README.md').write_text('# Ιστορικό intrinsic pilot\n\nΗ ενεργή assembly συλλογή βρίσκεται στο [rvv_asm](../rvv_asm/INDEX.md).\n')
        c.update(active_rvv_backend='inline_assembly',rvv_source=s['source'],rvv_sha256=s['source_sha256'],
            rvv_numerical_validation='PASS',rvv_report=str((RESULTS/'CHECKS.json').relative_to(run.ROOT)),
            assembly_maximal_configurations=sum(r.get('maximal',False) for r in rr),
            assembly_historical_controls=sum(bool(r.get('historical_controls')) for r in rr),
            assembly_index=str(index.relative_to(run.ROOT)))
        if 'rvv_unrolled'in c:c['legacy_intrinsic_unrolled']=c.pop('rvv_unrolled')
        run.write(d/'provenance.json',c)
    run.write(HERE/'cases.json',cases)
    summary=dict(simple_sources=len(simple),maximal_configurations=len(maximal),historical_controls=len(controls),
        total_sources=build['sources'],unique_c_sources=build['unique_sources'],all_sources_compiled=True,
        abi_object_compilations=build['object_compilations'],numerical_programs=numerical['total'],
        actual_spike_passed=numerical['passed'],spike_unsupported_vlen=unsupported,numerical_failures=0,
        native_model_passed=sum(c['host_model']['status']=='PASS' for c in numerical['checks']),datasets=3,
        assembly_only=True,relu_extra_registers=0,full_pool_numerically_checked=False,fpga_executed=False)
    run.write(RESULTS/'SUMMARY.json',summary)
    old=json.loads((RESULTS.parent/'SUMMARY.json').read_text())
    old['legacy_intrinsics']=dict(simple_passed=12,u2_u4_passed=24,report='results/tilemind_flow/fusion/four_variants_20261116/rvv/CHECKS.json')
    old.pop('rvv_unrolled_cases_passed',None)
    old.update(cases=cases,active_rvv_backend='inline_assembly',assembly=summary,rvv_report=str((RESULTS/'CHECKS.json').relative_to(run.ROOT)))
    run.write(RESULTS.parent/'SUMMARY.json',old)
    files=[HERE/n for n in ['asm_backend.py','asm_flow.py','asm_compile.py','asm_finalize.py','vectorize.py','unroll.py','rvv_validate.py','test_asm.py']]
    files += [run.ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'/n for n in ['README.md','blocking.py','unroll_rvv.py']]
    files += [run.ROOT/'lib/conv/ir.py']
    run.write(RESULTS/'TOOLCHAIN.json',dict(files={str(p.relative_to(run.ROOT)):run.sha(p) for p in files},
        compiler=build['compiler'],compiler_sha256=build['compiler_sha256']))
    print(json.dumps(summary))

if __name__=='__main__':main()
