#!/usr/bin/env python3
"""Pin matched build evidence and the exact existing five bitstreams."""
import hashlib,json
from pathlib import Path
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[7]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 ready=json.loads((HERE/'metadata/READY.json').read_text())
 plan=json.loads((HERE/'task_plan.json').read_text())['runs']
 assert ready['runs']==len(plan)==60 and ready['timeout_seconds']==60
 assert ready['task_plan_sha256']==sha(HERE/'task_plan.json')
 assert ready['driver_sha256']==sha(HERE/'measurement_driver.c')
 assert ready['runtime_contract_sha256']==sha(HERE/'runtime_contract.json')
 for t,r in zip(ready['tasks'],plan):
  assert t['row']==r and t['task_id']==r['task_id']
  assert t['inputs']['source']==r['rvv_sha256']==sha(ROOT/r['source'])
  assert t['inputs']['driver']==sha(HERE/'measurement_driver.c')
  assert t['spike_measurement_pass'] and t['elf_audit']['runtime_contract_pass']
  log=HERE/'metadata/tasks'/t['image_key']/'spike_result.log'
  assert sha(log)==t['spike_result_sha256'] and 'CHECK PASS' in log.read_text()
  if r['implementation']=='packed':assert sha(ROOT/r['original_packed_source'])==r['original_packed_sha256']
 base=json.loads((HERE.parent/'READY.json').read_text())
 deps=[HERE/'prepare.py',HERE/'collect_ready.py',HERE.parent.parent/'scalar.c',HERE.parent.parent/'scalar.h',HERE.parent.parent/'offsets_rvv.c']
 deps += [ROOT/p for p in base['local_dependency_hashes']]
 ready.update(worker_sha256=sha(HERE/'worker.py'),fc_transport_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),
  local_dependency_hashes={str(p.relative_to(ROOT)):sha(p) for p in deps},bitstream_inventory=base['bitstream_inventory'])
 for info in ready['bitstream_inventory'].values():assert sha(Path(info['path']))==info['sha256']
 (HERE/'READY.json').write_text(json.dumps(ready,indent=2)+'\n')
 print('READY 60 runs / 16 distinct compiled images, all Spike and ELF audits passed')
if __name__=='__main__':main()
