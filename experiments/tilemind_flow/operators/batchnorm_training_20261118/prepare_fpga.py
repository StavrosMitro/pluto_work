#!/usr/bin/env python3
"""Pin scalar-validated BN fixtures, exact blocked sources and single-call timer."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];DEST=ROOT/'operators/tilemind_flow/minivggnet';SWEEP=HERE.parent/'fpga_register_sweep_20261117'
def cell(name,sub):return DEST/name/'fwd'/'NCHW'/sub
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def link(a,b):
 b.parent.mkdir(parents=True,exist_ok=True)
 if b.exists():assert sha(a)==sha(b)
 else:os.link(a,b)
FIXTURE=r'''
static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++){
  float v=(float)((s+3*c+7*n)%17-8)*0.25f;
  if(data==1)v=0.0f;
  if(data==2)v=32.0f+v*0.001f;
  input[(n*C+c)*S+s]=v;
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  gamma_data[c]=(float)(c%9-4)*0.25f;
  beta_data[c]=(float)(c%7-3)*0.125f;
  output[2*N+2*C+c]=(float)(c%11-5)*0.125f;
  output[2*N+3*C+c]=1.0f+(float)(c%5)*0.125f;
 }
}
'''
CHECK=r'''
extern const unsigned char expected_data[];
static int check(int data){int bad=0;const unsigned char *expected=expected_data+(size_t)data*ND*4;
 for(int i=0;i<ND;i++){uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;}
 return bad;}
'''
MEASURE=r'''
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

def prepare_oracle(shape,C,S):
 d=HERE/'fpga_oracles'/shape
 if d.exists():
  assert sha(d/'scalar.c')==sha(cell(shape,'scalar')/'scalar.c')
  assert sha(d/'reference.c')==sha(cell(shape,'scalar')/'pluto_input.c')
  assert sha(d/'expected.bin')==json.loads((d/'ORACLE.json').read_text())['expected_sha256']
  return d
 d.mkdir(parents=True,exist_ok=False)
 shutil.copyfile(cell(shape,'scalar')/'scalar.c',d/'scalar.c');shutil.copyfile(cell(shape,'scalar')/'pluto_input.c',d/'reference.c')
 hdr=f'#define C {C}\n#define S {S}\n#define N (32*C*S)\n#define ND (2*N+7*C)\nextern float input[N],output[ND],gamma_data[C],beta_data[C];\nvoid kernel(void);\n'
 (d/'source.h').write_text(hdr)
 definitions='float input[N],output[ND],gamma_data[C],beta_data[C];\n'
 args='input,output,output+N,gamma_data,beta_data,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C'
 oracle='#include <stdint.h>\n#include <stddef.h>\n#include <stdio.h>\n#include <string.h>\n#include "source.h"\n#define kernel original\n#include "scalar.c"\n#undef kernel\n#define kernel reference\n#include "reference.c"\n#undef kernel\n'+definitions+FIXTURE
 oracle+='static float saved[2*N+4*C];\nint main(int argc,char **argv){if(argc!=2)return 1;FILE *file=fopen(argv[1],"wb");if(!file)return 2;\nfor(int data=0;data<3;data++){\ninitialize(data);original('+args+');memcpy(saved,output,sizeof(saved));\ninitialize(data);reference('+args+',output+2*N+4*C,output+2*N+5*C,output+2*N+6*C);\nif(memcmp(saved,output,sizeof(saved)))return 3;\nif(fwrite(output,4,ND,file)!=ND)return 4;printf("ORACLE data=%d PASS\\n",data);\n}return fclose(file);}\n'
 (d/'oracle.c').write_text(oracle)
 with (d/'oracle_build.log').open('w') as f:subprocess.run(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',d/'oracle.c','-lm','-o',d/'oracle'],check=True,stdout=f,stderr=subprocess.STDOUT)
 with (d/'oracle.log').open('w') as f:subprocess.run([d/'oracle',d/'expected.bin'],check=True,stdout=f,stderr=subprocess.STDOUT)
 assert (d/'expected.bin').stat().st_size==3*(2*32*C*S+7*C)*4
 prefix='#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n#include <printf.h>\n#define printf printf_\n#include "source.h"\n'+FIXTURE+CHECK
 (d/'driver.c').write_text(prefix+'int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\\n",data,bad);failed+=bad;}printf("OPERATORS %s\\n",failed?"FAIL":"PASS");return failed!=0;}\n')
 (d/'measurement.c').write_text(prefix+MEASURE)
 (d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
 (d/'ORACLE.json').write_text(json.dumps(dict(original_sha256=sha(d/'scalar.c'),reference_sha256=sha(d/'reference.c'),expected_sha256=sha(d/'expected.bin'),datasets=['finite periodic gradients-independent BN input','zero variance','offset small amplitude'],outputs=2*32*C*S+7*C,scope='Two full output tensors and seven per-channel result arrays; batch32'),indent=2)+'\n')
 return d

def main():
 oracles={shape:prepare_oracle(shape,C,S) for shape,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]};jobs=[];pack=HERE/'transfer'
 for row in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()):
  C=row['channels'];S=row['spatial'];source=ROOT/row['source'];assert sha(source)==row['source_sha256']
  d=HERE/'staging'/sha(source);d.mkdir(parents=True,exist_ok=True);shutil.copyfile(source,d/'kernel.c')
  for name in ['scalar.c','reference.c','source.h','driver.c','measurement.c','expected.S','expected.bin']:link(oracles[row['shape']]/name,d/name)
  args='(const float (*)[C][S])input,(float (*)[C][S])output,(float (*)[C][S])(output+N),gamma_data,beta_data,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,output+2*N+4*C,output+2*N+5*C,output+2*N+6*C'
  (d/'source.c').write_text('#define kernel bn_training\n#include "kernel.c"\n#undef kernel\n#include "source.h"\nfloat input[N],output[ND],gamma_data[C],beta_data[C];\n__attribute__((noinline)) void kernel(void){bn_training('+args+');}\n')
  names=['kernel.c','scalar.c','reference.c','source.h','driver.c','measurement.c','expected.S','expected.bin','source.c'];hashes={name:sha(d/name) for name in names};key=hashlib.sha256(json.dumps(hashes,sort_keys=True).encode()).hexdigest();destination=SWEEP/'inputs'/key
  for name in names:link(d/name,destination/name);link(d/name,pack/destination.relative_to(ROOT)/name)
  aliases=[dict(case=row['shape']+'_NCHW_training_forward',source=row['source'],source_sha256=row['source_sha256'],vlen=v,lmul=row['lmul'],factors=row['factors'],kind=row['kind']) for v in row['vlens']]
  jobs.append(dict(identity='batchnorm_training_'+row['kind']+'_'+row['shape']+'_'+sha(source)[:12],image_key=key,aliases=aliases,vlen=min(row['vlens']),outputs=2*32*C*S+7*C,input_hashes=hashes,extra_flags=['-fno-unroll-loops','-fno-math-errno']))
 path=SWEEP/'inputs/jobs_batchnorm_training.json';path.write_text(json.dumps(jobs,indent=2)+'\n');link(path,pack/path.relative_to(ROOT))
 print('Prepared',len(jobs),'images',flush=True)

if __name__=='__main__':main()
