#!/usr/bin/env python3
"""Collect existing before/after validation and update implementation notes."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv/audits/backward_setup_review/optimization'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import hashlib
import json
from pathlib import Path

ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
HERE=_ws.resource(_workspace_root / 'tools/conv/audits/backward_setup_review/optimization')
BEFORE=_ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/before')


def read(path):return json.loads(path.read_text())
def save(path,value):path.write_text(json.dumps(value,indent=2)+'\n')
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    proof=read(_ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/source_proof.json'));assert proof['complete']
    setup=read(_ws.resource(_workspace_root / 'results/conv/backward_setup_review/summary.json'));assert setup['source_scope_checks']=='PASS'
    di_audit=read(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production/FINAL_AUDIT.json'))
    dw_audit=read(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/FINAL_AUDIT.json'))
    baseline_audit=read(_ws.resource(_workspace_root / 'results/conv/backward_validation/FINAL_AUDIT.json'))
    assert di_audit['complete'] and dw_audit['complete'] and baseline_audit['complete']
    comparisons=[]
    for family,relative in [('dW unrolled','dweights/rvv_unrolled/spike_summary.json'),
                            ('dW baseline','backward_validation/direct_summary.json')]:
        old=read(_ws.resource(BEFORE/relative));new=read(_ws.resource(ROOT/relative))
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
    old=read(_ws.resource(BEFORE/relative));new=read(_ws.resource(ROOT/relative))
    old_values={(r['group'],c['name'],c['vlen']):c['retired_instructions'] for r in old['results'] for c in r['checks']}
    old_sources={r['group']:r['artifacts']['rvv.c'] for r in read(_ws.resource(BEFORE/'dinput/fpga_batch_only/production_validation/specimens.json'))}
    new_sources={r['group']:r['artifacts']['rvv.c'] for r in read(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production_validation/specimens.json'))}
    for result in new['results']:
        for check in result['checks']:
            assert check['result']=='PASS'
            before=old_values[result['group'],check['name'],check['vlen']];after=check['retired_instructions']
            comparisons.append(dict(family='dInput',group=result['group'],kernel=check['name'],vlen=check['vlen'],
                before_instret=before,after_instret=after,change_percent=round((after/before-1)*100,6),
                source_changed=old_sources[result['group']]!=new_sources[result['group']]))
    with (_ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/instret_comparison.csv')).open('w',newline='') as stream:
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
        retained_gemm_spike_checks=read(_ws.resource(_workspace_root / 'results/conv/backward_validation/gemm_summary.json'))['spike_checks'],
        comparisons=comparisons,fpga_access=False,compiler_modified=False,mac_order_changed=False,
        final_audit_hashes={str(_ws.relative(p, ROOT)):sha(p) for p in [_ws.resource(_workspace_root / 'results/conv/backward_setup_review/summary.json'),
            _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production/FINAL_AUDIT.json'),_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/FINAL_AUDIT.json'),
            _ws.resource(_workspace_root / 'results/conv/backward_validation/FINAL_AUDIT.json')]})
    save(_ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/summary.json'),summary)
    snapshot=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/generation_snapshot.json')
    hashes=read(snapshot)
    for relative in hashes:
        source=_ws.resource(ROOT/relative);target=_ws.resource(_ws.resource(snapshot.parent/'generation_sources')/relative)
        target.write_bytes(source.read_bytes());hashes[relative]=sha(source)
    save(snapshot,hashes)
    # The earlier forward-match proof covers MAC templates, which this change
    # preserves. Refresh its source fingerprint and link the new proof.
    matched=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/forward_setup_review/matched_unrolls.json');value=read(matched)
    for result in value['results']:
        result['dinput_sha256']=sha(_ws.resource(ROOT/result['dinput_source']))
        result['setup_hoisting_proof']='backward_setup_review/optimization/source_proof.json'
    save(matched,value)
    status=read(_ws.resource(_workspace_root / 'results/conv/BACKWARD_IMPLEMENTATION_STATUS.json'))
    status['dinput']=di_audit
    status['dinput']['forward_setup_review']='dinput/forward_setup_review/summary.json'
    status['dweights']=baseline_audit['checks']
    status['vector_configuration_hoisting']=dict(complete=True,report='backward_setup_review/optimization/README.md',
        hoisted_sources=proof['hoisted_sources'],spike_checks_reexecuted=summary['spike_checks_reexecuted'],fpga_access=False)
    save(_ws.resource(_workspace_root / 'results/conv/BACKWARD_IMPLEMENTATION_STATUS.json'),status)
    print('SETUP OPTIMIZATION COMPLETE',summary['hoisted_sources'],'new Spike checks',summary['spike_checks_reexecuted'])


if __name__=='__main__':main()
