#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import sweep as s

def main(name,out='READY.json',require_actual_object=False):
 built=json.loads((s.HERE/name).read_text());assert built['status']=='READY'
 inventory=json.loads((s.ROOT/'conv/tilemind_flow/minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/READY.json').read_text())['bitstream_inventory']
 tasks=[]
 for image in built['images']:
  assert image['status']=='READY' and image['spike_measurement_pass'] and image['spike_validation_datasets']==3
  if require_actual_object:assert image['spike_actual_fpga_object_pass']
  aliases=image['aliases']
  for tag in s.TAGS:
   vlen=int(tag.split('_V')[1]);profiles=[x for x in aliases if x['vlen']==vlen]
   if not profiles:continue
   e=profiles[0]
   row=dict(layer=e['case'],bitstream=tag,lmul=e['lmul'],factors=e['factors'],kind=e['kind'],
            source=e['source'],rvv_sha256=e['source_sha256'],outputs=image['outputs'],aliases=profiles,
            numerical_policy='APPROX_EXP_2E-6' if e['case'] in ('softmax_original_forward','softmax_ce_loss') else 'BIT_EXACT')
   files=image['inputs']['files'];local=s.HERE/'inputs'/image['image_key']
   task=dict(image,task_id=len(tasks),row=row,local_inputs={str((local/k).relative_to(s.ROOT)):h for k,h in files.items()})
   tasks.append(task)
 ready=dict(status='READY',runs=len(tasks),tasks=tasks,bitstream_inventory={k:inventory[k] for k in s.TAGS},
            worker_sha256=s.sha(s.HERE/'worker.py'),fc_transport_sha256=s.sha(s.ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),
            timeout_seconds=8,timeout_policy='No retry; reprogram after 5 consecutive timeouts',fpga_executed=False)
 s.save(s.HERE/out,ready)
 print('READY',len(tasks),'runs',len(built['images']),'images')
 print('Pilot IDs:',[(t['task_id'],t['row']['layer']) for t in tasks if t['row']['bitstream']=='L4_V512' and t['row']['layer'] in ('bn1_NCHW_training','pool2_NCHW_forward','softmax_original_forward')])
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--built',default='BUILT_simple.json');p.add_argument('--out',default='READY.json');p.add_argument('--require-actual-object',action='store_true');a=p.parse_args();main(a.built,a.out,a.require_actual_object)
