#!/usr/bin/env python3
import hashlib,json
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 ready=json.loads((HERE/'metadata/READY.json').read_text());plan=json.loads((HERE/'task_plan.json').read_text())['runs']
 assert ready['runs']==len(plan)==30 and ready['timeout_seconds']==60
 assert ready['task_plan_sha256']==sha(HERE/'task_plan.json') and ready['driver_sha256']==sha(HERE/'measurement_driver.c')
 assert ready['runtime_contract_sha256']==sha(HERE/'runtime_contract.json')
 deps=[HERE/'prepare.py',HERE/'collect_ready.py',HERE.parent/'generate.py',HERE.parent/'check_native.py']
 for t,r in zip(ready['tasks'],plan):
  assert t['row']==r and t['task_id']==r['task_id']
  assert t['inputs']['source']==r['rvv_sha256']==sha(ROOT/r['source'])
  assert t['inputs']['driver']==sha(HERE/'measurement_driver.c')
  assert t['spike_measurement_pass'] and t['single_full_batch_panel_validated']
  assert t['elf_audit']['runtime_contract_pass'] and t['elf_audit']['full_batch_memory_audit_pass']
  assert sha(HERE/'metadata/tasks'/t['image_key']/'spike_result.log')==t['spike_result_sha256']
  assert sha(ROOT/r['original_source'])==r['original_source_sha256']
  base=ROOT/f'conv/patched_pluto_flow/minivggnet/{r["layer"]}/dWeights/NCHW/history/packed_full_batch/n32_fp32'
  validation=json.loads((base/'native_validation.json').read_text());assert validation['result']=='PASS' and validation['batch_tile']==32
  if r['vlen']==1024:assert validation['source_sha256']==r['rvv_sha256']
  deps.extend([base/'native_validation.json',ROOT/r['original_source']])
 old=HERE.parents[1]/'direct_gather/fpga_single_sweep';prior=json.loads((old/'READY.json').read_text())
 deps += [ROOT/p for p in prior['local_dependency_hashes']];deps += [old/'matched/prepare.py']
 if (HERE/'binary_cache/index.json').exists():deps += [HERE/'binary_cache/index.json',HERE/'prefetch.py']
 ready.update(worker_sha256=sha(HERE/'worker.py'),fc_transport_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),
  local_dependency_hashes={str(p.relative_to(ROOT)):sha(p) for p in deps},bitstream_inventory=prior['bitstream_inventory'])
 for v in ready['bitstream_inventory'].values():assert sha(Path(v['path']))==v['sha256']
 (HERE/'READY.json').write_text(json.dumps(ready,indent=2)+'\n');print('READY: 30 run slots, 8 final images / Spike checks, TN32/panels1 verified')
if __name__=='__main__':main()
