#!/usr/bin/env python3
"""Bind final Softmax+CE sources, numerical checks and actual board outcomes."""
import json
from pathlib import Path
import flow as f
p=f.HERE.parent/'fpga_register_sweep_20261117'
row=json.loads((f.HERE/'cases.json').read_text())[0]
for name in ('scalar','reordered','tiled'):
 assert f.sha(f.DEST/(name+'.c'))==row[name+'_sha256']
native=json.loads((f.RESULTS/'NATIVE.json').read_text());assert native['passed']==4
assert all(r['status']=='PASS' for r in native['checks'])
grad=json.loads((f.RESULTS/'GRADIENT.json').read_text());assert grad['status']=='PASS'
audit=json.loads((f.RESULTS/'MACHINE_AUDIT.json').read_text());assert audit['status']=='PASS'
built=json.loads((p/'BUILT_softmax_ce_v2.json').read_text());assert len(built['images'])==4
for image in built['images']:
 assert image['spike_actual_fpga_object_pass'] and image['spike_measurement_pass']
 assert image['spike_validation_datasets']==3
 assert any(c['source_sha256']==image['image_key'] and not c['forbidden_instructions'] for c in audit['checks'])
 for e in image['aliases']:assert f.sha(f.ROOT/e['source'])==e['source_sha256']
ready=json.loads((p/'READY_softmax_ce_v2.json').read_text());assert ready['runs']==5
results=[]
for t in ready['tasks']:
 r=json.loads((p/'board_softmax_ce_v2'/('g%04d'%t['task_id'])/'FINAL.json').read_text())
 assert r['binary_sha256']==t['binary_sha256'] and r['result']=='PASS'
 a=r['attempts'][-1];assert a['ddr_binary_verified'] and a['reset_load']
 assert r['row']['numerical_policy']=='APPROX_EXP_2E-6'
 results.append(dict(bitstream=r['row']['bitstream'],result=r['result'],cycles=a['records'][0][2],binary_sha256=r['binary_sha256']))
summary=dict(status='PASS',implementation='stable_softmax_mean_cross_entropy_and_logits_gradient',
 batch=32,units=100,outputs=6401,reference_sha256=row['reference_sha256'],
 scalar_reordered_tiled_bit_exact=True,native_host_pass=True,numerical_datasets=3,
 gradient_finite_differences=grad,actual_fpga_object_spike_profiles=4,machine_audited_abi_objects=8,
 vector_divide=False,vector_index_generation=False,scalar_divisions_per_sample=1,
 extra_softmax_backward=False,fpga_dataset=0,fpga_passed=5,fpga_total=5,fpga=results,
 historical_timeout_logs=str((p/'board_softmax_ce').relative_to(f.ROOT)),
 board_results=str((p/'board_softmax_ce_v2').relative_to(f.ROOT)))
f.save(f.RESULTS/'SUMMARY.json',summary)
lines=['# Stable Softmax + cross entropy','',
 '[Περιγραφή και επαληθεύσεις](../../../experiments/operators/softmax_ce_20261117/README.md)',
 '[Τελική σύνοψη](../../../results/operators/softmax_ce_20261117/SUMMARY.json)','',
 'Batch32×100. Outputs: probabilities, mean loss, logits gradient. Χωρίς ξεχωριστό Softmax backward.','',
 '[Scalar](scalar.c) · [Reordered](reordered.c) · [Tiled](tiled.c) · [RVV VLEN512](simple.c)','',
 '**FPGA 5/5 PASS**, dataset0. Πραγματικό FPGA-object Spike 4/4 profiles, τρία datasets.','',
 '| Αρχιτεκτονική | Αποτέλεσμα | Κύκλοι ολόκληρης κλήσης |',
 '|---|---|---:|']
for r in results:lines.append('| '+r['bitstream']+' | PASS | '+str(r['cycles'])+' |')
(f.DEST/'README.md').write_text('\n'.join(lines)+'\n')
print(json.dumps(summary,indent=2))
