#!/usr/bin/env python3
import hashlib,json
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 ready=json.loads((HERE/'metadata/READY.json').read_text());plan=json.loads((HERE/'task_plan.json').read_text())['runs']
 assert ready['runs']==len(plan)==60 and ready['timeout_seconds']==60
 assert ready['task_plan_sha256']==sha(HERE/'task_plan.json') and ready['driver_sha256']==sha(HERE/'measurement_driver.c')
 assert ready['runtime_contract_sha256']==sha(HERE/'runtime_contract.json')
 deps=[HERE/'prepare.py',HERE/'collect_ready.py',HERE.parent/'flow.py',HERE.parent/'lower.py',HERE.parent/'panel_kernel.h']
 for t,r in zip(ready['tasks'],plan):
  assert t['row']==r and t['task_id']==r['task_id']
  assert t['inputs']['source']==r['rvv_sha256']==sha(ROOT/r['source'])
  assert t['inputs']['driver']==sha(HERE/'measurement_driver.c')
  assert t['spike_measurement_pass'] and t['elf_audit']['runtime_contract_pass'] and t['elf_audit']['packed_capacity_model_pass']
  assert sha(HERE/'metadata/tasks'/t['image_key']/'spike_result.log')==t['spike_result_sha256']
  base=ROOT/f'conv/patched_pluto_flow/minivggnet/{r["layer"]}/dWeights/NCHW/history/packed_tiled/n32_fp32'
  assert sha(base/'flow/result.json')==r['flow_sha256']
  validation=json.loads((base/'native_validation.json').read_text());assert validation['scalar_pluto_and_panel_lowering']=='PASS'
  deps.extend([base/'flow/result.json',base/'flow/pluto/out.c',base/'native_validation.json'])
 old=HERE.parents[1]/'direct_gather/fpga_single_sweep';prior=json.loads((old/'READY.json').read_text())
 deps += [ROOT/p for p in prior['local_dependency_hashes']]
 deps += [old/'matched/prepare.py']
 if (HERE/'binary_cache/index.json').exists():deps += [HERE/'binary_cache/index.json',HERE/'prefetch.py']
 ready.update(worker_sha256=sha(HERE/'worker.py'),fc_transport_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),
  local_dependency_hashes={str(p.relative_to(ROOT)):sha(p) for p in deps},bitstream_inventory=prior['bitstream_inventory'])
 for v in ready['bitstream_inventory'].values():assert sha(Path(v['path']))==v['sha256']
 (HERE/'READY.json').write_text(json.dumps(ready,indent=2)+'\n');print('READY: 60 runs, 16 final images / Spike checks, 4 full native checks')
if __name__=='__main__':main()
