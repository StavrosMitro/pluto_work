#!/usr/bin/env python3
"""Bind checked simple/unrolled RVV sources to their original tiled programs."""
import json
from pathlib import Path
import run

HERE=Path(__file__).resolve().parent
RESULTS=run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116'

def main():
    report=json.loads((RESULTS/'rvv/CHECKS.json').read_text())
    assert report['passed']==report['total']==12
    simple=json.loads((HERE/'RVV.json').read_text())
    cases=json.loads((HERE/'cases.json').read_text())
    unrolled=json.loads((HERE/'UNROLL.json').read_text()) if (HERE/'UNROLL.json').exists() else []
    ureport=json.loads((RESULTS/'unroll/CHECKS.json').read_text()) if (RESULTS/'unroll/CHECKS.json').exists() else None
    for c in cases:
        row=next(x for x in simple if x['layout']==c['layout'] and x['variant']==c['variant'])
        check=next(x for x in report['checks'] if x['layout']==c['layout'] and x['variant']==c['variant'])
        source=run.ROOT/row['source'];m=row['metadata']
        assert run.sha(source)==m['output_sha256']==check['source_sha256']
        assert run.sha(source.parent/'fusion_rvv.h')==m['header_sha256']==check['header_sha256']
        assert run.sha(run.ROOT/m['source'])==m['source_sha256']==c['tiled_sha256']
        assert check['status']=='PASS' and all(x['status']=='PASS' for x in check['spike'].values())
        assert all(x['audit']['vector_fma']==0 for x in check['compile'].values())
        m.update(numerical_validation='PASS',host_model_vlmax=17,
            actual_spike_vlens=sorted(map(int,check['spike'])),datasets=3,
            validation_report=str((RESULTS/'rvv/CHECKS.json').relative_to(run.ROOT)))
        run.write(source.with_suffix('.json'),m)
        c.update(rvv_generated=True,rvv_source=row['source'],rvv_sha256=run.sha(source),
            rvv_numerical_validation='PASS',rvv_report=m['validation_report'])
        variants=[]
        for u in [x for x in unrolled if x['layout']==c['layout'] and x['variant']==c['variant']]:
            us=run.ROOT/u['source'];assert run.sha(us)==u['source_sha256']
            assert u['tiled_source_sha256']==c['tiled_sha256']
            if ureport:
                uc=next(x for x in ureport['checks'] if x['source']==u['source'])
                assert uc['status']=='PASS' and uc['source_sha256']==u['source_sha256']
                u.update(numerical_validation='PASS',actual_spike_vlens=sorted(map(int,uc['spike'])),
                    host_model_vlmax=17,datasets=3,validation_report=str((RESULTS/'unroll/CHECKS.json').relative_to(run.ROOT)))
                run.write(us.with_suffix('.json'),u)
            variants.append(dict(source=u['source'],factor=u['unroll_factor'],status=u['numerical_validation']))
        c['rvv_unrolled']=variants
        run.write(run.ROOT/c['directory']/'provenance.json',c)
    run.write(HERE/'RVV.json',simple);run.write(HERE/'cases.json',cases)
    if unrolled:run.write(HERE/'UNROLL.json',unrolled)
    summary=json.loads((RESULTS/'SUMMARY.json').read_text())
    summary.update(rvv_generated=True,rvv_cases_passed=12,rvv_report=str((RESULTS/'rvv/CHECKS.json').relative_to(run.ROOT)),
        rvv_unrolled_cases_passed=ureport['passed'] if ureport else 0,cases=cases,fpga_executed=False)
    run.write(RESULTS/'SUMMARY.json',summary)
    run.write(RESULTS/'RVV_TOOLCHAIN.json',dict(files={str(p.relative_to(run.ROOT)):run.sha(p) for p in
        [HERE/n for n in ['vectorize.py','fusion_rvv.h','rvv_validate.py','unroll.py','test_rvv.py','rvv_finalize.py']]},
        compiler=report['compiler'],compiler_sha256=report['compiler_sha256'],fpga_executed=False))
    print('Bound 12 simple and',ureport['passed'] if ureport else 0,'unrolled RVV PASS records')

if __name__=='__main__':
    import sys
    if '--legacy-intrinsics' in sys.argv:main()
    else:
        import asm_finalize
        asm_finalize.main()
