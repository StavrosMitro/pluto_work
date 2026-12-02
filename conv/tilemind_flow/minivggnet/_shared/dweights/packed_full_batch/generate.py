#!/usr/bin/env python3
"""Historical packed baseline, changing only DW_TN to full batch N=32.
A separate host branch supplies scalar GEMM for independent validation.
"""
import hashlib,json,re
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[5]
OLD=HERE.parent/'direct_gather/fpga_single_sweep/matched'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 originals=json.loads((OLD/'task_plan.json').read_text())['runs'];gemm=HERE.parent/'im2col_gemm/kernel/gemm32.c';gtext=gemm.read_text();metas={}
 host='''#ifdef DW_HOST
#include <stddef.h>
void dw_gemm_32(float *o,const float *a,const float *b,unsigned long m,unsigned long l,unsigned long d) {
 for(unsigned long k=0;k<m;k++)for(unsigned long j=0;j<d;j++) {
  float sum=0;for(unsigned long i=0;i<l;i++)sum+=a[k*l+i]*b[i*d+j];o[k*d+j]=sum;
 }
}
#else
'''
 for layer in ['conv1_2','conv2_2']:
  manifest=[]
  for vlen in [512,1024,2048,4096]:
   old=next(r for r in originals if r['layer']==layer and r['vlen']==vlen and r['implementation']=='packed')
   source=ROOT/old['source'];text=source.read_text();assert text.startswith(gtext)
   old_tn=int(re.search(r'^#define DW_TN (\d+)$',text,re.M)[1]);assert old_tn in (1,2)
   entry=f'{layer}_dweights_v{vlen}_packed_full_batch'
   updated,count=re.subn(r'^#define DW_TN \d+$','#define DW_TN 32',text,flags=re.M);assert count==1
   assert text.count(old['entry'])==1;updated=updated.replace(old['entry'],entry)
   # Check the hardware source is the same baseline with exactly two edits.
   assert updated.replace('#define DW_TN 32',f'#define DW_TN {old_tn}').replace(entry,old['entry'])==text
   code=host+gtext+'\n#endif\n'+updated[len(gtext):]
   folder=ROOT/f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/NCHW/history/packed_full_batch/n32_fp32/kernels/v{vlen}';folder.mkdir(parents=True,exist_ok=True)
   out=folder/'rvv.c';out.write_text(code)
   c,k,h,w=(old[x] for x in ['C','K','H','W']);ll=32*h*w;dd=c*9
   row=dict(layer=layer,vlen=vlen,entry=entry,name=f'v{vlen}_historical_packed_full_batch',source=str(out.relative_to(ROOT)),rvv_sha256=sha(out),operation='dweights',implementation='packed_full_batch',lmul=1,rows=16,strips=1,
    N=32,C=c,K=k,H=h,W=w,outputs=k*dd,batch_tile=32,batch_panels=1,old_batch_tile=old_tn,
    scratch_buffers={'dw_a':4*k*ll,'dw_b':4*(ll+1)*dd,'dw_partial':4*k*dd},
    original_source=str(source.relative_to(ROOT)),original_source_sha256=sha(source),gemm_sha256=sha(gemm),hardware_changes=['DW_TN changed to32','Entry function renamed'])
   (folder/'metadata.json').write_text(json.dumps(row,indent=2)+'\n');manifest.append(row);metas[(layer,vlen)]=row
  (folder.parent/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
 rows=[]
 for tag,vlen in [('L2_V1024',1024),('L4_V2048',2048),('L2_V4096',4096),('L4_V4096',4096),('L4_V512',512)]:
  for layer in ['conv1_2','conv2_2']:
   for rep in range(1,4):rows.append(dict(metas[(layer,vlen)],task_id=len(rows),bitstream=tag,repeat=rep))
 (HERE/'fpga_single_sweep/task_plan.json').write_text(json.dumps({'runs':rows,'timeout_seconds':60,'timing_scope':'dense-X padding + packing full-batch X and dY + one full-batch GEMM + combine'},indent=2)+'\n')
 print('GENERATED 8 VLEN/layer sources, 30 run slots; TN32, one batch panel')
if __name__=='__main__':main()
