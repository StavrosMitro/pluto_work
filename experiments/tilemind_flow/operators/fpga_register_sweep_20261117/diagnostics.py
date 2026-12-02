#!/usr/bin/env python3
"""Separate, instrumented images; never include diagnostic cycles in rankings."""
import copy
import json
from pathlib import Path
import shutil
import re
import os
import sweep as s

def prepare():
 base=json.loads((s.HERE/'BUILT_simple.json').read_text());jobs=[]
 for identity in ('bn1_NCHW_inference','softmax_original_forward'):
  image=next(r for r in base['images'] if r['identity']==identity and any(e['vlen']==512 for e in r['aliases']))
  digest=image['image_key'];src=s.HERE/'inputs'/digest;target=s.HERE/'inputs'/(digest+'_diagnostic');target.mkdir(exist_ok=True)
  for name in image['inputs']['files']:
   dest=target/name
   if dest.exists():dest.unlink()
   if name=='expected.bin':os.link(src/name,dest)
   else:shutil.copyfile(src/name,dest)
  text=(target/'measurement.c').read_text()
  text=text.replace('initialize(0);expected_offset=0;',
   'unsigned long fcsr_before;asm volatile("csrr %0, fcsr":"=r"(fcsr_before));printf("DIAG ENTER fcsr=%lx\\n",fcsr_before);initialize(0);expected_offset=0;printf("DIAG INITIALIZED\\n");')
  text=text.replace('unsigned long elapsed=read_cycles()-start;',
   'unsigned long elapsed=read_cycles()-start;unsigned long fcsr_after;asm volatile("csrr %0, fcsr":"=r"(fcsr_after));printf("DIAG KERNEL_DONE fcsr=%lx\\n",fcsr_after);')
  if identity.startswith('bn'):
   for name in ('Y','Xnorm','bn_mean','bn_var','running_mean','running_var','invstd'):
    needle='float got=((float*)'+name+')[p];'
    if needle not in text:continue
    text=text.replace(needle,needle+'if(bits(got)!=bits(want)&&bad<12)printf("DIAG '+name+' k=%lu p=%lu got=%08x want=%08x\\n",(unsigned long)k,(unsigned long)p,bits(got),bits(want));')
  (target/'measurement.c').write_text(text)
  e=copy.deepcopy(next(x for x in image['aliases'] if x['vlen']==512));e['kind']='diagnostic';e['case']=identity+'_diagnostic'
  jobs.append(dict(image_key=target.name,identity=e['case'],aliases=[e],vlen=512,outputs=image['outputs'],
   input_hashes={name:s.sha(target/name) for name in image['inputs']['files']},diagnostic=True))
 s.save(s.HERE/'inputs/jobs.json',jobs);print('DIAGNOSTIC images prepared',len(jobs))
if __name__=='__main__':prepare()
