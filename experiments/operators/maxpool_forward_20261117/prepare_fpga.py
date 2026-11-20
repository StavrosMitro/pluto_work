#!/usr/bin/env python3
"""Measurement wrappers/oracles for unchanged simple/unroll C; no host model."""
import hashlib
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]
SWEEP=HERE.parent/'fpga_register_sweep_20261117'

FIXTURE=r'''
static float from_bits(uint32_t u){float f;memcpy(&f,&u,4);return f;}
static float fixture(int data,size_t window,int k){
 if(data==0)return (float)((int)((window*19+k*37)%257)-128)*0.125f;
 if(data==1)return from_bits((window+k)%2?0x80000000u:0u);
 static const uint32_t v[]={0x7fc12345u,0x3f800000u,0x7f800000u,0xff800000u,0x7fc54321u,0xbf800000u};
 return from_bits(v[(window+k)%6]);
}
static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++){
  size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
  for(int k=0;k<4;k++){
   int iy=2*y+k/2,ix=2*x+k%2;
   size_t pos=INPUT_NHWC?(((size_t)n*H+iy)*H+ix)*C+c:(((size_t)n*C+c)*H+iy)*H+ix;
   input[pos]=fixture(data,w,k);
  }
 }
 for(int i=0;i<NO;i++){output[i]=123.0f;indices[i]=-9;}
}
'''

CHECK=r'''
extern const unsigned char expected_data[];
static int check(int data){
 const unsigned char *expected=expected_data+(size_t)data*NO*8;int bad=0;
 for(int i=0;i<NO;i++){
  uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;
 }
 expected+=(size_t)NO*4;
 for(int i=0;i<NO;i++){
  int32_t want;memcpy(&want,expected+(size_t)i*4,4);bad+=indices[i]!=want;
 }
 return bad;
}
'''

VALIDATION=r'''
int main(void){int failed=0;
 for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;}
 printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
'''

MEASUREMENT=r'''
static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
 extern char __bss_start[],measurement_bss_end[] __asm__("timer");
 for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
 initialize(0);
 unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
 int bad=check(0);
 printf("RESULT kernel=0 data=0 total=%lu outputs=%d bad=%d\n",elapsed,2*NO,bad);
 printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;
}
'''


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def link_copy(source,target):
    target.parent.mkdir(parents=True,exist_ok=True)
    if target.exists():
        assert sha(source)==sha(target),str(target)
    else:
        os.link(source,target)


def oracle(row):
    folder=HERE/'fpga_oracles'/(row['layer']+'_'+row['layout']);folder.mkdir(parents=True,exist_ok=True)
    source=ROOT/row['scalar_reference']
    defines=(f'#define C {row["channels"]}\n#define H {row["height"]}\n#define OH {row["height"]//2}\n'
             f'#define NO {row["output_elements"]}\n#define NI {row["input_elements"]}\n'
             f'#define INPUT_NHWC {int(row["layout"]=="NHWC")}\n')
    text=('#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n#include <stdio.h>\n'
          '#include "scalar.c"\n'+defines+
          'float input[NI],output[NO];int indices[NO];\n'+FIXTURE+
          'int main(int argc,char **argv){FILE *f=fopen(argv[1],"wb");if(!f)return 2;\n'
          'for(int data=0;data<3;data++){initialize(data);'+
          'mp_op_forward_'+row['layout'].lower()+'_batch32(input,output,indices,C,H,H,OH,OH);\n'
          'fwrite(output,4,NO,f);fwrite(indices,4,NO,f);}\nfclose(f);return 0;}\n')
    oracle_source=folder/'oracle.c'
    if (folder/'ORACLE.json').exists():
        old=json.loads((folder/'ORACLE.json').read_text())
        if old['scalar_sha256']==sha(source) and oracle_source.read_text()==text and sha(folder/'expected.bin')==old['expected_sha256']:
            return folder
    shutil.copyfile(source,folder/'scalar.c')
    oracle_source.write_text(text)
    with (folder/'build.log').open('w') as log:
        subprocess.run(['gcc','-std=gnu11','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',
                        str(oracle_source),'-o',str(folder/'oracle')],stdout=log,stderr=subprocess.STDOUT,check=True)
    subprocess.run([str(folder/'oracle'),str(folder/'expected.bin')],check=True)
    assert (folder/'expected.bin').stat().st_size==3*row['output_elements']*8
    (folder/'source.h').write_text(defines+'extern float input[NI],output[NO];\nextern int indices[NO];\nvoid kernel(void);\n')
    prefix=('#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n#include <printf.h>\n'
            '#define printf printf_\n#include "source.h"\n'+FIXTURE+CHECK)
    (folder/'driver.c').write_text(prefix+VALIDATION)
    (folder/'measurement.c').write_text(prefix+MEASUREMENT)
    (folder/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
    (folder/'ORACLE.json').write_text(json.dumps(dict(scalar_source=row['scalar_reference'],
       scalar_sha256=sha(source),oracle_sha256=sha(oracle_source),expected_sha256=sha(folder/'expected.bin'),
       datasets=['finite varied logits-independent pooling inputs','signed zeros/ties','NaNs and infinities'],
       batch=32,outputs=2*row['output_elements']),indent=2)+'\n')
    return folder


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--catalogue',type=Path,default=HERE/'UNROLL_CATALOGUE.json')
    parser.add_argument('--name',default='maxpool_forward')
    args=parser.parse_args()
    rows=json.loads(args.catalogue.read_text());oracles={};jobs=[]
    pack=HERE/('transfer' if args.name=='maxpool_forward' else 'transfer_'+args.name)
    for row in rows:
        case=row['layer']+'_'+row['layout']
        if case not in oracles:oracles[case]=oracle(row)
        original=ROOT/row['source'];assert sha(original)==row['source_sha256']
        staging=HERE/'fpga_staging'/sha(original);staging.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(original,staging/'kernel.c')
        link_copy(oracles[case]/'scalar.c',staging/'scalar.c')
        for name in ['source.h','driver.c','measurement.c','expected.S','expected.bin']:
            link_copy(oracles[case]/name,staging/name)
        (staging/'source.c').write_text('#include "kernel.c"\n#include "source.h"\nfloat input[NI],output[NO];int indices[NO];\n'
              '__attribute__((noinline)) void kernel(void){'+row['function']+'(input,output,indices);}\n')
        names=['kernel.c','scalar.c','source.c','source.h','driver.c','measurement.c','expected.S','expected.bin']
        hashes={name:sha(staging/name) for name in names}
        key=hashlib.sha256(json.dumps(hashes,sort_keys=True).encode()).hexdigest()
        destination=SWEEP/'inputs'/key
        for name in names:
            link_copy(staging/name,destination/name)
            link_copy(staging/name,pack/destination.relative_to(ROOT)/name)
        identity=args.name+'_'+row['kind']+'_'+case+'_'+sha(original)[:12]
        aliases=[dict(case=case,source=row['source'],source_sha256=row['source_sha256'],vlen=v,lmul=row['lmul'],
                      factors=row['factors'],kind=row['kind']) for v in row['vlens']]
        jobs.append(dict(image_key=key,identity=identity,aliases=aliases,vlen=min(row['vlens']),
                         outputs=2*row['output_elements'],input_hashes=hashes,
                         extra_flags=['-fno-unroll-loops'],full_batch=32,
                         timer_scope='Full maxpool forward: batch32, values plus local int32 indices'))
    jobs_path=SWEEP/('inputs/jobs_'+args.name+'.json');jobs_path.write_text(json.dumps(jobs,indent=2)+'\n')
    link_copy(jobs_path,pack/jobs_path.relative_to(ROOT))
    print('JOBS',len(jobs),'images; transfer',pack,flush=True)


if __name__=='__main__':main()
