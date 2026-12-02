#!/usr/bin/env python3
"""Prepare actual scalar/tiled oracles and single-call images for the full BN suite."""
from pathlib import Path
import hashlib,json,os,re,shutil,subprocess
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];DEST=ROOT/'operators/tilemind_flow/minivggnet';SWEEP=HERE.parent/'fpga_register_sweep_20261117'
def cell(name,sub):
 m=re.match(r'(bn\d(?:_bn\d)?)_(NCHW|NC)_(forward|backward_full)$',name);return DEST/m[1]/('fwd' if m[3]=='forward' else 'bwd')/m[2]/sub
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def link(a,b):
 b.parent.mkdir(parents=True,exist_ok=True)
 if b.exists():assert sha(a)==sha(b)
 else:os.link(a,b)
FIXTURE=r'''
static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++){
  int i=(n*C+c)*S+s;
  float v=(float)((s+3*c+7*n)%17-8)*0.25f;
  if(data==1)v=0.0f;
  if(data==2)v=16.0f+v*0.001f;
  input[i]=v;aux[i]=(float)((s+5*c+3*n)%13-6)*0.125f;
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  p[c]=(float)(c%9-4)*0.25f;
#if FORWARD
  q[c]=(float)(c%7-3)*0.125f;output[2*N+2*C+c]=(float)(c%11-5)*0.125f;output[2*N+3*C+c]=1.0f+(float)(c%5)*0.125f;
#else
  q[c]=c==0?0.0f:1.0f+(float)(c%5)*0.125f;
#endif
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
def args(row):
 view='(float (*)[C])' if row['S']==1 else '(float (*)[C][S])';const='(const float (*)[C])' if row['S']==1 else '(const float (*)[C][S])'
 if row['mode']=='forward':return const+'input,'+view+'output,'+view+'(output+N),p,q,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,output+2*N+4*C,output+2*N+5*C,output+2*N+6*C'
 return const+'input,'+const+'aux,p,q,'+view+'output,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,'+view+'(output+N),output+2*N+4*C'
def oracle(row):
 d=HERE/'fpga_oracles'/row['name']
 if d.exists():
  recorded=json.loads((d/'ORACLE.json').read_text())
  assert sha(d/'scalar.c')==recorded['scalar_sha256']==sha(cell(row['name'],'scalar')/'scalar.c')
  assert sha(d/'tiled.c')==recorded['tiled_sha256']==sha(cell(row['name'],'pluto')/'tiled.c')
  assert sha(d/'expected.bin')==recorded['expected_sha256']
  return d
 d.mkdir(parents=True,exist_ok=False);C=row['C'];S=row['S'];fwd=int(row['mode']=='forward');ND=2*32*C*S+(7 if fwd else 5)*C
 for file,src in [('scalar.c',cell(row['name'],'scalar')/'scalar.c'),('tiled.c',cell(row['name'],'pluto')/'tiled.c')]:shutil.copyfile(src,d/file)
 header=f'#define C {C}\n#define S {S}\n#define FORWARD {fwd}\n#define N (32*C*S)\n#define ND {ND}\nextern float input[N],aux[N],output[ND],p[C],q[C];\nvoid kernel(void);\n'
 (d/'source.h').write_text(header)
 source='#include <stdint.h>\n#include <stddef.h>\n#include <stdio.h>\n#include <string.h>\n#include "source.h"\n#define kernel original\n#include "scalar.c"\n#undef kernel\n#define kernel reference\n#include "tiled.c"\n#undef kernel\nfloat input[N],aux[N],output[ND],p[C],q[C];\n'+FIXTURE
 source+='static float saved[ND];\nint main(int argc,char **argv){if(argc!=2)return 1;FILE *file=fopen(argv[1],"wb");if(!file)return 2;for(int data=0;data<3;data++){initialize(data);original('+args(row)+');memcpy(saved,output,sizeof(output));initialize(data);reference('+args(row)+');if(memcmp(saved,output,sizeof(output)))return 3;if(fwrite(output,4,ND,file)!=ND)return 4;printf("ORACLE data=%d PASS\\n",data);}return fclose(file);}\n'
 (d/'oracle.c').write_text(source)
 with (d/'oracle_build.log').open('w') as log:subprocess.run(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',d/'oracle.c','-lm','-o',d/'oracle'],stdout=log,stderr=subprocess.STDOUT,check=True)
 with (d/'oracle.log').open('w') as log:subprocess.run([d/'oracle',d/'expected.bin'],stdout=log,stderr=subprocess.STDOUT,check=True)
 assert (d/'expected.bin').stat().st_size==3*ND*4
 prefix='#include <stdint.h>\n#include <stddef.h>\n#include <string.h>\n#include <printf.h>\n#define printf printf_\n#include "source.h"\n'+FIXTURE+CHECK
 (d/'driver.c').write_text(prefix+'int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\\n",data,bad);failed+=bad;}printf("OPERATORS %s\\n",failed?"FAIL":"PASS");return failed!=0;}\n')
 (d/'measurement.c').write_text(prefix+MEASURE)
 (d/'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
 (d/'ORACLE.json').write_text(json.dumps(dict(scalar_sha256=sha(d/'scalar.c'),tiled_sha256=sha(d/'tiled.c'),expected_sha256=sha(d/'expected.bin'),outputs=ND,datasets=['finite periodic values','zero input/dY','offset small amplitude'],batch=32,variant='full'),indent=2)+'\n')
 return d

def main():
 cases=json.loads((HERE/'CASES.json').read_text());oracles={r['name']:oracle(r) for r in cases};jobs=[];pack=HERE/'transfer'
 for row in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()):
  src=ROOT/row['source'];assert sha(src)==row['source_sha256'];d=HERE/'staging'/sha(src);d.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,d/'kernel.c')
  for file in ['scalar.c','tiled.c','source.h','driver.c','measurement.c','expected.S','expected.bin']:link(oracles[row['name']]/file,d/file)
  (d/'source.c').write_text('#define kernel bn_operation\n#include "kernel.c"\n#undef kernel\n#include "source.h"\nfloat input[N],aux[N],output[ND],p[C],q[C];\n__attribute__((noinline)) void kernel(void){bn_operation('+args(row)+');}\n')
  files=['kernel.c','scalar.c','tiled.c','source.h','driver.c','measurement.c','expected.S','expected.bin','source.c'];hashes={f:sha(d/f) for f in files};key=hashlib.sha256(json.dumps(hashes,sort_keys=True).encode()).hexdigest();dest=SWEEP/'inputs'/key
  for f in files:link(d/f,dest/f);link(d/f,pack/dest.relative_to(ROOT)/f)
  aliases=[dict(case=row['name'],source=row['source'],source_sha256=row['source_sha256'],vlen=v,lmul=row['lmul'],factors=row['factors'],kind=row['kind']) for v in row['vlens']]
  nd=2*32*row['C']*row['S']+(7 if row['mode']=='forward' else 5)*row['C']
  jobs.append(dict(identity='bn_full_'+row['kind']+'_'+row['name']+'_'+sha(src)[:12],image_key=key,aliases=aliases,vlen=min(row['vlens']),outputs=nd,input_hashes=hashes,extra_flags=['-fno-unroll-loops','-fno-math-errno']))
 path=SWEEP/'inputs/jobs_bn_full.json';path.write_text(json.dumps(jobs,indent=2)+'\n');link(path,pack/path.relative_to(ROOT));print('Prepared',len(jobs),'images',flush=True)
if __name__=='__main__':main()
