#!/usr/bin/env python3
"""Report only real FINAL measurements of the pinned handwritten source."""
from pathlib import Path
import json,hashlib
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
plan=json.loads((HERE/'MEASUREMENT_PLAN.json').read_text())
ready=json.loads((HERE/'READY_measurement.json').read_text())
built=json.loads((HERE/'BUILT_measurement.json').read_text())['images'][0]
assert built['image_key']==plan['image_key']
folder=HERE/('board_measurement_'+plan['source_sha256'][:8])
rows=[]
for task in ready['tasks']:
 f=folder/('g%04d'%task['task_id'])/'FINAL.json'
 if not f.exists():continue
 r=json.loads(f.read_text());assert r['binary_sha256']==task['binary_sha256']
 assert r['row']['rvv_sha256']==plan['source_sha256']
 record=r['attempts'][-1]
 assert record['reset_load'] and record['ddr_binary_verified']
 log=f.parent/'attempt1/result.txt'
 assert hashlib.sha256(log.read_bytes()).hexdigest()==record['result_sha256']
 rows.append(dict(architecture=r['row']['bitstream'],result=r['result'],
  cycles=int(record['records'][0][2]) if r['result']=='PASS' else None,
  timestamp_utc=record['timestamp_utc'],binary_sha256=r['binary_sha256'],raw_log=str(log.relative_to(ROOT))))
complete=len(rows)==5
summary=dict(status='COMPLETE' if complete else 'RUNNING',source=ready['tasks'][0]['row']['source'],
 source_sha256=plan['source_sha256'],batch=32,classes=100,data_bytes=25732,llc_bytes=2097152,
 cache_tiling=False,lmul=1,dataset=0,dataset_description='Uniform zero logits',
 binary_bytes=built['binary_bytes'],scope=plan['timer_scope'],calls_per_measurement=1,warmup=False,
 completed=len(rows),total=5,passed=sum(x['result']=='PASS' for x in rows),measurements=rows)
(HERE/'MEASUREMENTS.json').write_text(json.dumps(summary,indent=2)+'\n')
lines=['# Untiled handwritten Softmax + CE: FPGA cycles','',
 'Batch32×100, full mean loss + logits gradient. One call per architecture, dataset0 (uniform zero logits), no warmup.',
 'Initialization and output validation are outside the fenced cycle timer. Runtime startup/exit LLC flush remains enabled. No cold-cache claim.',
 'Data working set: 25,732 bytes (25.13 KiB), LLC 2 MiB; no cache tiling. RVV strip-mining remains.',
 'Loaded measurement binary: '+str(built['binary_bytes'])+' bytes, including its runtime and reference data.',
 'One identical binary on all five architectures. Source SHA256: `'+plan['source_sha256']+'`.','',
 '| Architecture | Result | Cycles |','|---|---|---:|']
for r in rows:lines.append('| '+r['architecture']+' | '+r['result']+' | '+(str(r['cycles']) if r['cycles'] is not None else '—')+' |')
lines+=['', 'Source: [simple.c](../../../../operators/tilemind_flow/minivggnet/history/softmax/simple.c).',
 'Machine-readable measurements: [MEASUREMENTS.json](MEASUREMENTS.json).',
 'Plan/source binding: [MEASUREMENT_PLAN.json](MEASUREMENT_PLAN.json).',
 'Raw outcomes/logs: ['+folder.name+'/]('+folder.name+'/).',
 '', 'These results belong to this source snapshot; earlier automatic CE or later register-retained versions are different implementations.']
(HERE/'FPGA_RESULTS.md').write_text('\n'.join(lines)+'\n')
print(json.dumps(summary,indent=2))
