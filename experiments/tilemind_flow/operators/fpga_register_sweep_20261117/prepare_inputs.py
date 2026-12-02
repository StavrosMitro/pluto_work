#!/usr/bin/env python3
"""Bind independently checked expected bytes and drivers to unique candidates."""
import argparse
import json
import math
from pathlib import Path
import shutil
import os
import sweep as s

def main(only=None,kind=None):
 rows={r['identity']:r for r in s.cases()};entries=json.loads((s.HERE/'candidates.json').read_text())
 entries=[e for e in entries if (not only or only in e['case']) and (not kind or e['kind']==kind)]
 grouped={}
 for e in entries:grouped.setdefault(e['source_sha256'],[]).append(e)
 jobs=[]
 for digest,aliases in grouped.items():
  e=aliases[0];row=rows[e['case']];d=s.HERE/'inputs'/digest;d.mkdir(parents=True,exist_ok=True)
  assert s.sha(s.ROOT/e['source'])==e['source_sha256']
  proof=s.HERE/'validation'/e['host_sha256']/'CHECK.json'
  assert json.loads(proof.read_text())['status']=='PASS',proof
  shutil.copyfile(s.ROOT/e['source'],d/'source.c')
  header='\n'.join('extern '+typ+' '+name+''.join('['+str(n)+']' for n in shape)+';' for name,(typ,shape) in row['arrays'].items())+'\nvoid kernel(void);\n'
  (d/'source.h').write_text(header)
  expected=s.HERE.parent/e['suite']/'validation'/row['identity']/'tiled'/'expected.bin'
  evidence=json.loads(expected.with_name('CHECK.json').read_text());assert evidence['status']=='PASS' and evidence['source_sha256']==row['tiled_sha256']
  target=d/'expected.bin'
  if target.exists() and target.stat().st_ino!=expected.stat().st_ino:target.unlink()
  if not target.exists():os.link(expected,target)
  (d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\n.type expected_data,@object\nexpected_data:\n.incbin "'+str(Path('expected.bin'))+'"\n.size expected_data, .-expected_data\n')
  driver=s.driver(row,Path('source.h')).replace('#include <stdio.h>','#include <printf.h>\n#define printf printf_')
  # Oracle and native I/O are compile-time excluded by RVV_EXECUTION.
  (d/'driver.c').write_text(driver)
  prefix=driver[:driver.index('int main(')]
  checks=driver.split('kernel();',1)[1].split('printf("CHECK data=',1)[0]
  outputs=sum(math.prod(row['arrays'][name][1]) for name in row['observed']) if 'observed' in row else (3232 if row['mode']=='forward' else 3200)
  measurement=prefix+'''static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence; csrr %0, cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
extern char __bss_start[],measurement_bss_end[] __asm__("timer");
for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
initialize(0);expected_offset=0;
unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
'''+checks+f'''printf("RESULT kernel=0 data=0 total=%lu outputs=%lu bad=%lu\\n",elapsed,(unsigned long){outputs},(unsigned long)bad);
printf("CHECK %s\\n",bad?"FAIL":"PASS");return bad!=0;
}}
'''
  (d/'measurement.c').write_text(measurement)
  jobs.append(dict(image_key=digest,identity=e['case'],aliases=aliases,vlen=min(x['vlen'] for x in aliases),outputs=outputs,
   input_hashes={name:s.sha(d/name) for name in ('source.c','source.h','expected.bin','expected.S','driver.c','measurement.c')},
   independent_reference=e['suite'],host_checks=[str(proof.relative_to(s.ROOT))],approximate_exp=row.get('approximate_exp',False)))
 s.save(s.HERE/'inputs/jobs.json',jobs)
 s.save(s.HERE/'inputs'/('jobs_'+(kind or 'all')+'_'+(only or 'all')+'.json'),jobs)
 print('PREPARED',len(entries),'profiles,',len(jobs),'unique images',flush=True)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--only');p.add_argument('--kind',choices=['simple','unroll']);a=p.parse_args();main(a.only,a.kind)
