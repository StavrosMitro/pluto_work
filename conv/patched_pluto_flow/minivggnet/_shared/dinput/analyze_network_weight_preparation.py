#!/usr/bin/env python3
"""Network examples for optional FP32 weight preparation; theory only."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv,json
from pathlib import Path
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/notes/weight_preparation_analysis')
SOURCES={
 'ResNet18':'https://www.cv-foundation.org/openaccess/content_cvpr_2016/papers/He_Deep_Residual_Learning_CVPR_2016_paper.pdf',
 'MobileNetV1':'https://raw.githubusercontent.com/tensorflow/models/master/research/slim/nets/mobilenet_v1.py'}
# Input224x224; MobileNet width multiplier1.0. Representative STRIDE1
# convolutions inside stages, not stride2 transition convolutions.
CASES=[('ResNet18','stage56 dense3x3',64,64,56,56,3,1),
       ('ResNet18','stage28 dense3x3',128,128,28,28,3,1),
       ('ResNet18','stage14 dense3x3',256,256,14,14,3,1),
       ('ResNet18','stage7 dense3x3',512,512,7,7,3,1),
       ('MobileNetV1','late depthwise3x3',1024,1024,7,7,3,1024),
       ('MobileNetV1','late pointwise1x1',1024,1024,7,7,1,1)]

def main():
 OUT.mkdir(exist_ok=True);rows=[]
 for net,name,c,k,h,w,r,g in CASES:
  e=(c*k//g)*r*r
  for n in (1,16,32,64):
   rows.append(dict(network=net,case=name,C=c,K=k,H=h,W=w,R=r,S=r,groups=g,batch=n,
                    weight_elements=e,weight_bytes=4*e,optional_full_copy_bytes=8*e,
                    dense_macs=e*n*h*w,reuse=n*h*w,
                    spatial_rotation_identity=(r==1),
                    hypothetical_full_copy_overhead_pct_alpha4=100*32/(n*h*w)))
 result=dict(assumptions=['FP32, representative stride1 layers at input resolution224; MobileNet width1.0.',
  'Optional one-pass full copy/packing at8bytes per weight; it is NOT necessary for every case.',
  'alpha=4MAC/byte is hypothetical and held equal ONLY to illustrate amortization, not to rank kernels/layer types.',
  'Dense padded MAC count; no measured bandwidth/cache misses/cycles.'],sources=SOURCES,rows=rows,
  criterion='direct wins if Tdirect - Tpacked_kernel < Tprepare',fpga_run=False,kernels_executed=False)
 (_ws.resource(OUT/'network_cases.json')).write_text(json.dumps(result,indent=2)+'\n')
 with (_ws.resource(OUT/'network_cases.csv')).open('w',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows)
 for row in rows:
  if row['batch'] in (1,16):print(row['network'],row['case'],'N',row['batch'],'weights_KiB',row['weight_bytes']/1024,'traffic_KiB',row['optional_full_copy_bytes']/1024,'hypothetical_pct',round(row['hypothetical_full_copy_overhead_pct_alpha4'],4))
if __name__=='__main__':main()
