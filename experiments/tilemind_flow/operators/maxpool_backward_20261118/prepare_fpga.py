#!/usr/bin/env python3
"""Pin backward C, original generic scalar oracle, and full-batch cycle driver."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
SWEEP=HERE.parent/'fpga_register_sweep_20261117'
FIXTURE=r'''
static void initialize(int data){
 for(int i=0;i<NG;i++){
  uint32_t value=data==0?0x3f800000u+(i%255)*1024:data==1?0x80000000u:0x7fc12345u;
  memcpy(input+i,&value,4);
  indices[i]=data==2?i%6-1:(i+data)%4;
 }
 for(int i=0;i<ND;i++)output[i]=123.0f;
}
'''
CHECK=r'''
extern const unsigned char expected_data[];
static int check(int data){int bad=0;const unsigned char *expected=expected_data+(size_t)data*ND*4;
 for(int i=0;i<ND;i++){uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;}
 return bad;}
'''
DRIVER=r'''
int main(void){int failed=0;for(int data=0;data<3;data++){
 initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;
 }printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
'''
MEASUREMENT=r'''
static inline unsigned long read_cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
 extern char __bss_start[],measurement_bss_end[] __asm__("timer");
 for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;
#endif
 initialize(0);unsigned long start=read_cycles();kernel();unsigned long elapsed=read_cycles()-start;
 int bad=check(0);printf("RESULT kernel=0 data=0 total=%lu outputs=%d bad=%d\n",elapsed,ND,bad);
 printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;}
'''

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def link(a,b):
    b.parent.mkdir(parents=True,exist_ok=True)
    if b.exists():assert sha(a)==sha(b),b
    else:os.link(a,b)

def oracle(row):
    folder=HERE/'fpga_oracles'/(row['layer']+'_'+row['layout']);folder.mkdir(parents=True,exist_ok=False)
    source=ROOT/'operators/tilemind_flow/minivggnet/history/maxpool/backward'/row['layout']/'reference_generic.c'
    shutil.copyfile(source,folder/'scalar.c')
    C=row['channels'];H=row['height'];O=H//2
    defines=f'#define NG {row["input_elements"]}\n#define ND {row["output_elements"]}\n'
    globals='float input[NG],output[ND];int indices[NG];\n'
    text='#include <stdint.h>\n#include <stddef.h>\n#include <stdio.h>\n#include <string.h>\n#include "scalar.c"\n'+defines+globals+FIXTURE
    text+='int main(int argc,char **argv){FILE *f=fopen(argv[1],"wb");if(!f)return 1;\n'
    text+='for(int data=0;data<3;data++){initialize(data);for(int n=0;n<32;n++){\n'
    text+='mp_op_backward_'+row['layout'].lower()+f'_pluto(input+(size_t)n*{C*O*O},indices+(size_t)n*{C*O*O},output+(size_t)n*{C*H*H},{C},{H},{H},{O},{O});'
    text+='}fwrite(output,4,ND,f);}fclose(f);return 0;}\n'
    (folder/'oracle.c').write_text(text)
    with (folder/'build.log').open('w') as f:
        subprocess.run(['gcc','-O2','-fno-fast-math','-fno-tree-vectorize',str(folder/'oracle.c'),'-o',str(folder/'oracle')],stdout=f,stderr=subprocess.STDOUT,check=True)
    subprocess.run([str(folder/'oracle'),str(folder/'expected.bin')],check=True)
    assert (folder/'expected.bin').stat().st_size==3*row['output_elements']*4
    (folder/'source.h').write_text(defines+'extern float input[NG],output[ND];extern int indices[NG];void kernel(void);\n')
    prefix='#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n#include <printf.h>\n#define printf printf_\n#include "source.h"\n'+FIXTURE+CHECK
    (folder/'driver.c').write_text(prefix+DRIVER);(folder/'measurement.c').write_text(prefix+MEASUREMENT)
    (folder/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
    (folder/'ORACLE.json').write_text(json.dumps(dict(source=str(source.relative_to(ROOT)),sha256=sha(source),expected_sha256=sha(folder/'expected.bin'),datasets=['finite varying gradients','negative zero','NaN gradients with valid/invalid indices']),indent=2)+'\n')
    return folder

def main():
    oracles={};jobs=[];pack=HERE/'transfer'
    for row in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()):
        case=row['layer']+'_'+row['layout']+'_backward'
        if case not in oracles:oracles[case]=oracle(row)
        source=ROOT/row['source'];assert sha(source)==row['source_sha256']
        stage=HERE/'staging'/sha(source);stage.mkdir(parents=True,exist_ok=True)
        shutil.copyfile(source,stage/'kernel.c')
        for name in ['scalar.c','source.h','driver.c','measurement.c','expected.S','expected.bin']:link(oracles[case]/name,stage/name)
        (stage/'source.c').write_text('#include "kernel.c"\n#include "source.h"\nfloat input[NG],output[ND];int indices[NG];\n__attribute__((noinline)) void kernel(void){'+row['function']+'(input,indices,output);}\n')
        names=['kernel.c','scalar.c','source.h','driver.c','measurement.c','expected.S','expected.bin','source.c']
        hashes={name:sha(stage/name) for name in names};key=hashlib.sha256(json.dumps(hashes,sort_keys=True).encode()).hexdigest()
        destination=SWEEP/'inputs'/key
        for name in names:link(stage/name,destination/name);link(stage/name,pack/destination.relative_to(ROOT)/name)
        aliases=[dict(case=case,source=row['source'],source_sha256=row['source_sha256'],vlen=v,lmul=row['lmul'],factors=row['factors'],kind=row['kind']) for v in row['vlens']]
        jobs.append(dict(identity='maxpool_backward_'+row['kind']+'_'+case+'_'+sha(source)[:12],image_key=key,
                         aliases=aliases,vlen=min(row['vlens']),outputs=row['output_elements'],input_hashes=hashes,extra_flags=['-fno-unroll-loops']))
    path=SWEEP/'inputs/jobs_maxpool_backward.json';path.write_text(json.dumps(jobs,indent=2)+'\n');link(path,pack/path.relative_to(ROOT))
    print('Prepared',len(jobs),'images',flush=True)

if __name__=='__main__':main()
