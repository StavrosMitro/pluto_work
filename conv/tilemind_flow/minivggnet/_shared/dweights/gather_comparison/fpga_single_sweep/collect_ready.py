#!/usr/bin/env python3
import collections,hashlib,json
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 ready=json.loads((HERE/'metadata/READY.json').read_text());plan=json.loads((HERE/'task_plan.json').read_text())['runs']
 assert ready['runs']==len(plan)==120 and ready['timeout_seconds']==60
 assert ready['task_plan_sha256']==sha(HERE/'task_plan.json') and ready['driver_sha256']==sha(HERE/'measurement_driver.c')
 assert ready['runtime_contract_sha256']==sha(HERE/'runtime_contract.json')
 original=HERE.parents[1]/'direct_gather/fpga_single_sweep';assert sha(HERE/'measurement_driver.c')==sha(original/'matched/measurement_driver.c')
 deps=[HERE/'prepare.py',HERE/'collect_ready.py',HERE.parent/'generate.py',HERE.parent/'check_native.py',HERE.parent/'shared_microkernel_proof.json',original.parent/'unroll_gather.py']
 pairs=collections.defaultdict(list)
 for t,r in zip(ready['tasks'],plan):
  assert t['row']==r and t['task_id']==r['task_id']
  assert t['inputs']['source']==r['rvv_sha256']==sha(ROOT/r['source'])
  assert t['inputs']['driver']==sha(HERE/'measurement_driver.c')
  assert t['spike_measurement_pass'] and t['elf_audit']['runtime_contract_pass'] and t['elf_audit']['no_packed_workspace']
  assert sha(HERE/'metadata/tasks'/t['image_key']/'spike_result.log')==t['spike_result_sha256']
  assert sha(ROOT/r['reference_tiled_source'])==r['reference_tiled_sha256']
  base=ROOT/f'conv/patched_pluto_flow/minivggnet/{r["layer"]}/dWeights/NCHW/history/direct_gather_untiled/n32_fp32'
  assert sha(base/'flow/result.json')==r['full_extent_flow_sha256']
  validation=json.loads((base/'native_validation.json').read_text());assert validation['result']=='PASS' and validation['shared_factors']
  case=next(c for c in validation['cases'] if c['vlen']==r['vlen'])
  assert (case['lmul'],case['rows'],case['strips'])==(r['lmul'],r['rows'],r['strips'])
  expect=case['tiled_source_sha256'] if r['cache_tiling'] else case['untiled_source_sha256'];assert expect==r['rvv_sha256']
  deps.extend([base/'native_validation.json',base/'flow/result.json',base/'flow/pluto/out.c',base/'reference/contract.json',ROOT/r['reference_tiled_source']])
  pairs[(r['layer'],r['bitstream'],r['repeat'])].append(r)
 for key,rs in pairs.items():
  assert len(rs)==2 and {r['implementation'] for r in rs}=={'direct_gather_tiled','direct_gather_untiled'}
  assert len({(r['vlen'],r['lmul'],r['rows'],r['strips']) for r in rs})==1
 prior=json.loads((original/'READY.json').read_text());deps += [ROOT/p for p in prior['local_dependency_hashes']];deps += [original/'matched/prepare.py']
 if (HERE/'binary_cache/index.json').exists():deps += [HERE/'binary_cache/index.json',HERE/'prefetch.py']
 ready.update(worker_sha256=sha(HERE/'worker.py'),fc_transport_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),local_dependency_hashes={str(p.relative_to(ROOT)):sha(p) for p in deps},bitstream_inventory=prior['bitstream_inventory'],paired_factor_identity_validated=True)
 for v in ready['bitstream_inventory'].values():assert sha(Path(v['path']))==v['sha256']
 (HERE/'READY.json').write_text(json.dumps(ready,indent=2)+'\n');print('READY:120 paired runs; final Spike/runtime checks; same R/S/LMUL and driver')
if __name__=='__main__':main()
