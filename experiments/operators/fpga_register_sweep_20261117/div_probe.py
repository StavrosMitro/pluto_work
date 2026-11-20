#!/usr/bin/env python3
"""Exact-binary microprobes for vector divide forms; diagnostics only."""
import json
from pathlib import Path
import struct
import sweep as s
import diagnostics_v2 as diag

def main():
 jobs=[]
 for form in ('vv','vf','rf','mul'):
  identity='vector_div_probe_'+form;d=s.HERE/'inputs'/identity;d.mkdir(exist_ok=True)
  op={'vv':'vfdiv.vv v3,v1,v2','vf':'vfdiv.vf v3,v1,%0','rf':'vfrdiv.vf v3,v2,%0','mul':'vfmul.vf v3,v1,%0'}[form]
  scalar='2.0f' if form=='vf' else '1.0f' if form=='rf' else '0.5f'
  extra='' if form=='vv' else '"f"('+scalar+')'
  source='''#include <stddef.h>
float A[16],B[16],Y[16];
void kernel(void){
asm volatile("vsetivli zero,16,e32,m1,ta,ma":::"memory");
asm volatile("vle32.v v1,(%0)"::"r"(A):"v1","memory");
asm volatile("vle32.v v2,(%0)"::"r"(B):"v2","memory");
'''+f'asm volatile("{op}"::{extra}:"v3","memory");\n'+'''asm volatile("vse32.v v3,(%0)"::"r"(Y):"memory");}
'''
  (d/'source.c').write_text(source);(d/'source.h').write_text('extern float A[16],B[16],Y[16];void kernel(void);\n')
  prefix='''#include <printf.h>
#define printf printf_
#include <stdint.h>
#include <string.h>
#include "source.h"
extern const unsigned char expected_data[];
static void initialize(int data){for(int i=0;i<16;i++){A[i]=1.0f;B[i]=2.0f;Y[i]=-99.0f;}}
'''
  (d/'driver.c').write_text(prefix+'''int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=0;for(int i=0;i<16;i++){float want;memcpy(&want,expected_data+data*64+i*4,4);bad+=Y[i]!=want;}printf("CHECK data=%d bad=%d\\n",data,bad);failed+=bad;}printf("OPERATORS %s\\n",failed?"FAIL":"PASS");return failed!=0;}
''')
  (d/'measurement.c').write_text(prefix+diag.FLUSH+'''static inline unsigned long cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
extern char __bss_start[],measurement_bss_end[] __asm__("timer");for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
initialize(0);printf("DIAG DIV_START\\n");diagnostic_flush();unsigned long start=cycles();kernel();unsigned long elapsed=cycles()-start;int bad=0;for(int i=0;i<16;i++)bad+=Y[i]!=0.5f;printf("RESULT kernel=0 data=0 total=%lu outputs=16 bad=%d\\n",elapsed,bad);printf("CHECK %s\\n",bad?"FAIL":"PASS");return bad!=0;}
''')
  (d/'expected.bin').write_bytes(struct.pack('<48f',*[0.5]*48));(d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
  alias=dict(case=identity,source=str((d/'source.c').relative_to(s.ROOT)),source_sha256=s.sha(d/'source.c'),vlen=512,lmul=1,factors={},kind='diagnostic')
  jobs.append(dict(image_key=identity,identity=identity,aliases=[alias],vlen=512,outputs=16,input_hashes={name:s.sha(d/name) for name in ('source.c','source.h','driver.c','measurement.c','expected.S','expected.bin')}))
 s.save(s.HERE/'inputs/jobs.json',jobs);print('Prepared 4 divide diagnostics')
if __name__=='__main__':main()
