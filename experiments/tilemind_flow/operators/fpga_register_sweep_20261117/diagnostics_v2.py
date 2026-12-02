#!/usr/bin/env python3
"""Flush visible diagnostic milestones; separate from all timed comparisons."""
import copy
import json
import os
from pathlib import Path
import shutil
import sweep as s
FLUSH=r'''
void diagnostic_flush(void){
#ifdef FPGA
asm volatile("fence rw,rw\n\tli t0,0x03001000\n\tli t6,0\n\tj .Ldpoll%=\n\t.Ldflush%=:\n\tlw t2,0x28(t0)\n\tli t1,1\n\tsll t1,t1,t2\n\taddi t1,t1,-1\n\tsw t1,8(t0)\n\tsw zero,12(t0)\n\tli t6,1\n\tli t1,1\n\tsw t1,16(t0)\n\t.Ldpoll%=:\n\tlw t1,8(t0)\n\tbnez t1,.Ldpoll%=\n\tbeqz t6,.Ldflush%=\n\tfence rw,rw" :::"t0","t1","t2","t6","memory");
#endif
}
'''
BN=r'''
volatile float debug_rv=running_var[8],debug_mean=running_mean[8],debug_gamma=bn_gamma[8],debug_beta=bn_beta[8],debug_input=((float*)I)[8192];
volatile float debug_arg=(float)((double)debug_rv+0.00001),debug_root=sqrtf(debug_arg),debug_inverse=1.0f/debug_root;
volatile float debug_diff=debug_input-debug_mean,debug_prod=debug_gamma*debug_diff,debug_scaled=debug_prod*debug_inverse,debug_y=debug_scaled+debug_beta;
float debug_want;memcpy(&debug_want,expected_data+8192*4,4);
printf("DIAG SCALAR arg=%08x root=%08x inverse=%08x kernel_inv=%08x prod=%08x scalar_y=%08x vector_y=%08x want_y=%08x\n",bits(debug_arg),bits(debug_root),bits(debug_inverse),bits(invstd[8]),bits(debug_prod),bits(debug_y),bits(((float*)Y)[8192]),bits(debug_want));diagnostic_flush();
'''
def main():
 built=json.loads((s.HERE/'BUILT_simple.json').read_text());jobs=[]
 for identity in ('bn1_NCHW_inference','softmax_original_forward'):
  image=next(x for x in built['images'] if x['identity']==identity and any(e['vlen']==512 for e in x['aliases']))
  old=s.HERE/'inputs'/image['image_key'];d=s.HERE/'inputs'/(image['image_key']+'_diagnostic_v2');d.mkdir(exist_ok=True)
  for name in image['inputs']['files']:
   out=d/name
   if out.exists():out.unlink()
   if name=='expected.bin':os.link(old/name,out)
   else:shutil.copyfile(old/name,out)
  measurement=(d/'measurement.c').read_text()
  measurement=measurement.replace('int main(void)',FLUSH+'\nint main(void)')
  measurement=measurement.replace('initialize(0);expected_offset=0;',
   'printf("DIAG ENTER\\n");diagnostic_flush();initialize(0);expected_offset=0;printf("DIAG INITIALIZED\\n");diagnostic_flush();')
  measurement=measurement.replace('unsigned long elapsed=read_cycles()-start;',
   'unsigned long elapsed=read_cycles()-start;printf("DIAG KERNEL_DONE\\n");diagnostic_flush();'+(BN if identity.startswith('bn') else ''))
  (d/'measurement.c').write_text(measurement)
  (d/'driver.c').write_text((d/'driver.c').read_text().replace('int main(',FLUSH+'\nint main('))
  if identity.startswith('softmax'):
   source=(d/'source.c').read_text()
   source=source.replace('void kernel(void)','#include <printf.h>\nvoid diagnostic_flush(void);\nvoid kernel(void)')
   source=source.replace('total[operator_batch] = 0.0f;',
    'if(operator_batch==0){printf_("DIAG SUM_START\\n");diagnostic_flush();}\ntotal[operator_batch] = 0.0f;')
   # The reduction's scalar extraction/store has completed at this brace boundary.
   marker='asm volatile("vfmv.f.s %0, v31"'
   start=source.index(marker);end=source.index(';',start)+1
   source=source[:end]+'\nif(operator_batch==0){printf_("DIAG SUM_DONE\\n");diagnostic_flush();}\n'+source[end:]
   (d/'source.c').write_text(source)
  e=copy.deepcopy(next(x for x in image['aliases'] if x['vlen']==512));e.update(kind='diagnostic',case=identity+'_diagnostic_v2',source=str((d/'source.c').relative_to(s.ROOT)),source_sha256=s.sha(d/'source.c'))
  jobs.append(dict(image_key=d.name,identity=e['case'],aliases=[e],vlen=512,outputs=image['outputs'],
   input_hashes={name:s.sha(d/name) for name in image['inputs']['files']},diagnostic=True))
 s.save(s.HERE/'inputs/jobs.json',jobs);print('Prepared diagnostic v2')
if __name__=='__main__':main()
