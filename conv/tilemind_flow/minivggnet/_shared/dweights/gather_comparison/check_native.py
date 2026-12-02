#!/usr/bin/env python3
"""Same factors, two schedules; full N32, independent direct convolution oracle."""
import argparse,ctypes as ct,hashlib,json,subprocess,tempfile
from pathlib import Path
import numpy as np
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[5]
def main():
 p=argparse.ArgumentParser();p.add_argument('--layer',required=True);a=p.parse_args()
 rows=json.loads((HERE/'fpga_single_sweep/task_plan.json').read_text())['runs']
 unique={r['source']:r for r in rows if r['layer']==a.layer and r['implementation']=='direct_gather_untiled'}
 rng=np.random.default_rng(40516);first=next(iter(unique.values()));n,c,k,h,w=32,first['C'],first['K'],first['H'],first['W'];d=c*9;datasets=[]
 offsets=np.empty((h*w,d),dtype=np.uint32)
 for y in range(h):
  for x in range(w):
   for ch in range(c):
    for r in range(3):
     for s in range(3):offsets[y*w+x,(ch*3+r)*3+s]=((ch*(h+2)+y+r)*(w+2)+x+s)*4
 for seed in range(2):
  dense=rng.integers(-2,3,(n,c,h,w)).astype(np.float32);xp=np.pad(dense,((0,0),(0,0),(1,1),(1,1)));dy=rng.integers(-3,4,(n,k,h,w)).astype(np.float32)
  gold=np.empty((k,c,3,3),dtype=np.float64)
  for r in range(3):
   for s in range(3):gold[:,:,r,s]=np.einsum('nkhw,nchw->kc',dy.astype(np.float64),xp[:,:,r:r+h,s:s+w].astype(np.float64))
  datasets.append((xp,dy,gold.ravel()))
 results=[]
 with tempfile.TemporaryDirectory(prefix='gather_pair_') as tmp:
  for i,row in enumerate(unique.values()):
   untiled=ROOT/row['source'];tiled=ROOT/row['reference_tiled_source'];original_host=tiled.with_name('host.c');out=Path(tmp)/f'pair{i}.so'
   subprocess.run(['cc','-O3','-fno-fast-math','-ffp-contract=off','-shared','-fPIC',untiled.with_name('host.c'),original_host,'-o',out],check=True,capture_output=True)
   lib=ct.CDLL(str(out))
   for seed,(xp,dy,gold) in enumerate(datasets):
    before_x=xp.copy();before_y=dy.copy();before_offsets=offsets.copy()
    for method,entry in [('tiled',row['reference_tiled_entry']),('untiled',row['entry'])]:
     guard=np.full(k*d+64,1234567,dtype=np.float32);values=guard[32:-32]
     fn=getattr(lib,entry);fn.argtypes=[ct.POINTER(ct.c_float),ct.POINTER(ct.c_float),ct.POINTER(ct.c_uint32),ct.POINTER(ct.c_float)]
     fn(xp.ctypes.data_as(ct.POINTER(ct.c_float)),dy.ctypes.data_as(ct.POINTER(ct.c_float)),offsets.ctypes.data_as(ct.POINTER(ct.c_uint32)),values.ctypes.data_as(ct.POINTER(ct.c_float)))
     np.testing.assert_array_equal(values,gold);assert np.all(guard[:32]==1234567) and np.all(guard[-32:]==1234567)
     np.testing.assert_array_equal(xp,before_x);np.testing.assert_array_equal(dy,before_y);np.testing.assert_array_equal(offsets,before_offsets)
   results.append(dict(vlen=row['vlen'],lmul=row['lmul'],rows=row['rows'],strips=row['strips'],untiled_source_sha256=row['rvv_sha256'],tiled_source_sha256=row['reference_tiled_sha256'],two_datasets_full_N32_both_schedules='PASS',canaries_and_inputs_unchanged=True))
   print(a.layer,row['vlen'],'paired native PASS',flush=True)
 report=dict(layer=a.layer,result='PASS',cases=results,oracle='independent FP64 direct-convolution einsum, two random integer datasets',shared_factors=True)
 target=ROOT/f'conv/patched_pluto_flow/minivggnet/{a.layer}/dWeights/NCHW/history/direct_gather_untiled/n32_fp32/native_validation.json';target.write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':main()
