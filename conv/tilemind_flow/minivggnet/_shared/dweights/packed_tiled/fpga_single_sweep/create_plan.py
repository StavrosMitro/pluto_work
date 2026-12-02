#!/usr/bin/env python3
import json
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
rows=[]
for tag,vlen in [('L4_V512',512),('L2_V1024',1024),('L4_V2048',2048),('L2_V4096',4096),('L4_V4096',4096)]:
 for layer in ['conv1_1','conv1_2','conv2_1','conv2_2']:
  row=json.loads((ROOT/f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/NCHW/history/packed_tiled/n32_fp32/kernels/v{vlen}/metadata.json').read_text())
  row.update(name=f'v{vlen}_packed_flow_tiled',implementation='packed_tiled',operation='dweights',bitstream=tag)
  for rep in range(1,4):rows.append(dict(row,task_id=len(rows),repeat=rep))
(HERE/'task_plan.json').write_text(json.dumps({'runs':rows,'timeout_seconds':60,'timing_scope':'dense-X padding + dY packing + X im2col packing + GEMM + output combine; geometry offsets outside total'},indent=2)+'\n')
print('PLAN',len(rows))
