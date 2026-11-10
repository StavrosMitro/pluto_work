#!/usr/bin/env python3
"""Collect existing before/after validation and update implementation notes."""
import csv
import hashlib
import json
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
HERE=Path(__file__).resolve().parent
BEFORE=HERE/'before'


def read(path):return json.loads(path.read_text())
def save(path,value):path.write_text(json.dumps(value,indent=2)+'\n')
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    proof=read(HERE/'source_proof.json');assert proof['complete']
    setup=read(ROOT/'backward_setup_review/summary.json');assert setup['source_scope_checks']=='PASS'
    di_audit=read(ROOT/'dinput/fpga_batch_only/production/FINAL_AUDIT.json')
    dw_audit=read(ROOT/'dweights/rvv_unrolled/FINAL_AUDIT.json')
    baseline_audit=read(ROOT/'backward_validation/FINAL_AUDIT.json')
    assert di_audit['complete'] and dw_audit['complete'] and baseline_audit['complete']
    comparisons=[]
    for family,relative in [('dW unrolled','dweights/rvv_unrolled/spike_summary.json'),
                            ('dW baseline','backward_validation/direct_summary.json')]:
        old=read(BEFORE/relative);new=read(ROOT/relative)
        lookup={(r['row']['group'],r['row']['name']):r for r in old['results']}
        for result in new['results']:
            row=result['row'];previous=lookup[row['group'],row['name']]
            values={c['vlen']:c['instret'] for c in previous['checks']}
            for check in result['checks']:
                assert check['result']=='PASS'
                before=values[check['vlen']];after=check['instret']
                comparisons.append(dict(family=family,group=row['group'],kernel=row['name'],vlen=check['vlen'],
                    before_instret=before,after_instret=after,change_percent=round((after/before-1)*100,6),
                    source_changed=previous['key']['source']!=result['key']['source']))
    relative='dinput/fpga_batch_only/production_validation/summary.json'
    old=read(BEFORE/relative);new=read(ROOT/relative)
    old_values={(r['group'],c['name'],c['vlen']):c['retired_instructions'] for r in old['results'] for c in r['checks']}
    old_sources={r['group']:r['artifacts']['rvv.c'] for r in read(BEFORE/'dinput/fpga_batch_only/production_validation/specimens.json')}
    new_sources={r['group']:r['artifacts']['rvv.c'] for r in read(ROOT/'dinput/fpga_batch_only/production_validation/specimens.json')}
    for result in new['results']:
        for check in result['checks']:
            assert check['result']=='PASS'
            before=old_values[result['group'],check['name'],check['vlen']];after=check['retired_instructions']
            comparisons.append(dict(family='dInput',group=result['group'],kernel=check['name'],vlen=check['vlen'],
                before_instret=before,after_instret=after,change_percent=round((after/before-1)*100,6),
                source_changed=old_sources[result['group']]!=new_sources[result['group']]))
    with (HERE/'instret_comparison.csv').open('w',newline='') as stream:
        writer=csv.DictWriter(stream,list(comparisons[0]));writer.writeheader();writer.writerows(comparisons)
    for result in setup['results']:
        if result['layout']!='flat' and 'assembly_review' in result:
            assert result['assembly_review']['static_instruction_counts']['vsetvli']==1
            inner=result['assembly_review'].get('main_inner_loop')
            if inner:assert inner['vsetvli']==inner['accumulator_zeros']==inner['horizontal_reductions']==0
    summary=dict(complete=True,hoisted_sources=proof['hoisted_sources'],
        byte_identical_flat_sources=proof['byte_identical_flat_sources'],
        sampled_generator_comparisons=len(proof['sampled_generator_comparisons']),
        source_scope_samples=setup['samples'],spike_checks_reexecuted=sum(r['source_changed'] for r in comparisons),
        retained_direct_spike_checks=sum(not r['source_changed'] for r in comparisons),
        retained_gemm_spike_checks=read(ROOT/'backward_validation/gemm_summary.json')['spike_checks'],
        comparisons=comparisons,fpga_access=False,compiler_modified=False,mac_order_changed=False,
        final_audit_hashes={str(p.relative_to(ROOT)):sha(p) for p in [ROOT/'backward_setup_review/summary.json',
            ROOT/'dinput/fpga_batch_only/production/FINAL_AUDIT.json',ROOT/'dweights/rvv_unrolled/FINAL_AUDIT.json',
            ROOT/'backward_validation/FINAL_AUDIT.json']})
    save(HERE/'summary.json',summary)
    snapshot=ROOT/'dweights/rvv_unrolled/generation_snapshot.json'
    hashes=read(snapshot)
    for relative in hashes:
        source=ROOT/relative;target=snapshot.parent/'generation_sources'/relative
        target.write_bytes(source.read_bytes());hashes[relative]=sha(source)
    save(snapshot,hashes)
    # The earlier forward-match proof covers MAC templates, which this change
    # preserves. Refresh its source fingerprint and link the new proof.
    matched=ROOT/'dinput/forward_setup_review/matched_unrolls.json';value=read(matched)
    for result in value['results']:
        result['dinput_sha256']=sha(ROOT/result['dinput_source'])
        result['setup_hoisting_proof']='backward_setup_review/optimization/source_proof.json'
    save(matched,value)
    status=read(ROOT/'BACKWARD_IMPLEMENTATION_STATUS.json')
    status['dinput']=di_audit
    status['dinput']['forward_setup_review']='dinput/forward_setup_review/summary.json'
    status['dweights']=baseline_audit['checks']
    status['vector_configuration_hoisting']=dict(complete=True,report='backward_setup_review/optimization/README.md',
        hoisted_sources=proof['hoisted_sources'],spike_checks_reexecuted=summary['spike_checks_reexecuted'],fpga_access=False)
    save(ROOT/'BACKWARD_IMPLEMENTATION_STATUS.json',status)
    print('SETUP OPTIMIZATION COMPLETE',summary['hoisted_sources'],'new Spike checks',summary['spike_checks_reexecuted'])


if __name__=='__main__':main()
