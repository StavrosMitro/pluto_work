#!/usr/bin/env python3
"""Stable logits -> mean cross entropy + probabilities + logits gradient.
Normal Pluto axis discovery then cache tiling; no vector divide instructions.
"""
import argparse
import copy
import importlib.util
import json
from pathlib import Path
import sys
from concurrent.futures import ThreadPoolExecutor
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
sys.path.insert(0,str(HERE.parent/'pool_softmax_reorder_20261117'))
import workflow as shared
sys.path.insert(0,str(HERE.parent/'fpga_register_sweep_20261117'))
import backend
DEST=ROOT/'operators/tilemind_flow/minivggnet/softmax_ce_20261117'
RESULTS=ROOT/'results/tilemind_flow/operators/softmax_ce_20261117'
sha=shared.sha
save=shared.write
REFERENCE='''#include <math.h>
float cross_entropy_loss(float *delta, float *prob, const float *logits,
                         const int *labels, int units, int batch){
 float loss=0.0f; const float inv_batch=1.0f/(float)batch;
 for(int p=0;p<batch;p++){
  const float *x=logits+p*units; float *y=prob+p*units;
  float maximum=x[0];
  for(int i=1;i<units;i++)if(x[i]>maximum)maximum=x[i];
  float total=0.0f;
  for(int i=0;i<units;i++){y[i]=expf(x[i]-maximum);total+=y[i];}
  const float inverse=1.0f/total;
  loss+=logf(total)+(maximum-x[labels[p]]);
  for(int i=0;i<units;i++){
   y[i]*=inverse;
   delta[p*units+i]=(y[i]-(i==labels[p]?1.0f:0.0f))*inv_batch;
  }
 }
 return loss*inv_batch;
}
'''

def compose(row,files):
 marker='for(int operator_batch=0;operator_batch<32;operator_batch++){'
 blocks=[]
 for phase,path in zip(row['phases'],files):
  fragment=shared.compose(row,[path])
  body=fragment.split(marker,1)[1].rsplit('\n}\n}',1)[0]
  if phase['name']=='normalize':
   blocks.append('inverse[operator_batch]=1.0f/total[operator_batch];\n'
    'loss[0]+=logf(total[operator_batch])+(maximum[operator_batch]-I[operator_batch][labels[operator_batch]]);')
  blocks.append(body)
  if phase['name']=='gradient':blocks.append('DX[operator_batch][labels[operator_batch]]-=(1.0f/32.0f);')
 prefix=fragment.split('void kernel(void)',1)[0]
 return prefix+'void kernel(void){\nloss[0]=0.0f;\n'+marker+'\n'+'\n'.join(blocks)+'\n}\nloss[0]*=(1.0f/32.0f);\n}\n'

def prepare():
 HERE.mkdir(exist_ok=True);DEST.mkdir(parents=True,exist_ok=True)
 (HERE/'reference.c').write_text(REFERENCE)
 arrays={k:('float',[32,100]) for k in ('I','Y','DX')}
 arrays.update({k:('float',[32]) for k in ('maximum','total','inverse')})
 arrays.update(labels=('int',[32]),loss=('float',[1]))
 row=dict(identity='softmax_ce_loss',family='softmax',mode='cross_entropy_loss',arrays=arrays,
  observed=['Y','DX','loss'],directory=str(DEST.relative_to(ROOT)),approximate_exp=True,phases=[],
  numerical_policy='ABS_2E-6_REL_2E-6',batch=32,units=100,vector_divide=False,
  reference_sha256=sha(HERE/'reference.c'))
 phases=[
 ('maximum','for(int n=0;n<32;n++)maximum[n]=I[n][0];',
  'for(int n=0;n<32;n++)for(int j=0;j<99;j++)maximum[n]=I[n][j+1]>maximum[n]?I[n][j+1]:maximum[n];'),
 ('exp','','for(int n=0;n<32;n++)for(int i=0;i<100;i++)Y[n][i]=expf(I[n][i]-maximum[n]);'),
 ('sum','for(int n=0;n<32;n++)total[n]=0.0f;',
  'for(int n=0;n<32;n++)for(int i=0;i<100;i++)total[n]+=Y[n][i];'),
 ('normalize', '', 'for(int n=0;n<32;n++)for(int i=0;i<100;i++)Y[n][i]=Y[n][i]*inverse[n];'),
 ('gradient','','for(int n=0;n<32;n++)for(int i=0;i<100;i++)DX[n][i]=Y[n][i]*(1.0f/32.0f);')]
 for name,init,body in phases:
  d=DEST/'phases'/('gradient_scale' if name=='gradient' else name);d.mkdir(parents=True,exist_ok=True)
  (d/'input.c').write_text('#include <math.h>\n'+shared.declarations(row,{name for name in arrays if __import__('re').search(r'\b'+name+r'\s*\[',init+body)})+'\nvoid kernel(void){\n'+init+'\n#pragma scop\n'+body+'\n#pragma endscop\n}\n')
  row['phases'].append(dict(name=name,directory=str(d.relative_to(ROOT)),input_sha256=sha(d/'input.c')))
 (DEST/'scalar.c').write_text(compose(row,[ROOT/p['directory']/'input.c' for p in row['phases']]))
 row['scalar_sha256']=sha(DEST/'scalar.c');save(HERE/'cases.json',[row]);save(DEST/'provenance.json',row)
 print('PREPARED stable Softmax + CE + gradient',flush=True)

def run(stage):
 rows=json.loads((HERE/'cases.json').read_text())
 for row in rows:
  worker=shared.probe_one if stage=='probe' else shared.tile_one
  with ThreadPoolExecutor(max_workers=2) as pool:row['phases']=list(pool.map(worker,row['phases']))
  key='probe' if stage=='probe' else 'tiling'
  assert all(p[key]=='PASS' for p in row['phases']),row['phases']
  files=[ROOT/p['probe_directory']/'scheduled.c' if stage=='probe' else ROOT/p['directory']/'tiling/pluto/out.c' for p in row['phases']]
  name='reordered' if stage=='probe' else 'tiled'
  (DEST/(name+'.c')).write_text(compose(row,files));row[name+'_sha256']=sha(DEST/(name+'.c'))
  save(DEST/'provenance.json',row)
 save(HERE/'cases.json',rows);save(RESULTS/(stage.upper()+'.json'),rows)

def vectorize():
 rows=json.loads((HERE/'cases.json').read_text())
 for row in rows:
  tree=backend.clean(shared.parse_tree((DEST/'tiled.c').read_text()))
  lower=backend.Lower(copy.deepcopy(tree));text,motion=lower.generate()
  assert 'vfdiv.' not in text and 'vfrdiv.' not in text
  (DEST/'simple.c').write_text(text)
  host=backend.Lower(copy.deepcopy(tree),host=True);text,_=host.generate();(DEST/'host_model.c').write_text(text)
  row.update(simple_sha256=sha(DEST/'simple.c'),host_sha256=sha(DEST/'host_model.c'),
   config_motion=motion,retained_reductions=lower.retained,packet_register_peak=lower.packet_peak)
  save(DEST/'provenance.json',row)
 save(HERE/'cases.json',rows);print('RVV GENERATED; vector divide forbidden',flush=True)

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('stage',choices=['prepare','probe','tile','vector']);a=p.parse_args()
 if a.stage=='prepare':prepare()
 elif a.stage=='vector':vectorize()
 else:run(a.stage)
