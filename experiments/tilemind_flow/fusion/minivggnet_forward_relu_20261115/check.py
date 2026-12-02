#!/usr/bin/env python3
"""Independent full-output checks of scalar forward+ReLU before/after Pluto."""
from pathlib import Path
import argparse,json,subprocess,tempfile,hashlib,concurrent.futures,re
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent

def harness(case,source):
 fc=case['layer']=='fc1';layout=case['layout'];c=case.get('channels',case.get('inputs'));k=case['outputs'];h=case.get('height',1)
 if fc:
  ip=lambda n,c,y,x:f'I[{n}][{c}]'
  wp=lambda k,c,r,s:f'W[{c}][{k}]'
  op=lambda name,n,k,y,x:f'{name}[{n}][{k}]'
 elif layout=='NHWC':
  ip=lambda n,c,y,x:f'I[{n}][{y}][{x}][{c}]'
  wp=lambda k,c,r,s:f'W[{r}][{s}][{c}][{k}]'
  op=lambda name,n,k,y,x:f'{name}[{n}][{y}][{x}][{k}]'
 elif layout=='FLAT':
  ip=lambda n,c,y,x:f'I[{n}][{c}][({y})*{h+2}+({x})]'
  wp=lambda k,c,r,s:f'W[{k}][{c}][{r}][{s}]'
  op=lambda name,n,k,y,x:f'{name}[{n}][{k}][({y})*{h+2}+({x})]'
 else:
  ip=lambda n,c,y,x:f'I[{n}][{c}][{y}][{x}]'
  wp=lambda k,c,r,s:f'W[{k}][{c}][{r}][{s}]'
  op=lambda name,n,k,y,x:f'{name}[{n}][{k}][{y}][{x}]'
 text='#include "'+source+'"\n#include <stdio.h>\n#include <stdint.h>\n'
 text+=f'''static float xv(int n,int c,int y,int x,int d) {{
 if(d==0)return 1.0f;if(d==2)return 0.0f;
 return (float)((n*7+c*3+y*5+x*11+d*13)%17-8)*0.25f;
}}
static float wv(int k,int c,int r,int s,int d) {{
 if(d==0) {{int first=c<{c//2};return k%3==0 ? (first?-2.0f:1.0f) : k%3==1 ? (first?-1.0f:2.0f) : (first?-1.0f:1.0f);}}
 return (float)((k*11+c*5+r*7+s*3+d)%13-6)*0.25f;
}}
static float bv(int k,int d) {{return d==0 ? 0.0f : d==2 ? (float)(k%3-1) : (float)(k%5-2)*0.5f;}}
static unsigned bits(float f) {{union {{float f;unsigned u;}}v;v.f=f;return v.u;}}
int main(void) {{
 for(int d=0;d<3;d++) {{
  for(size_t q=0;q<sizeof(I)/sizeof(float);q++)((float*)I)[q]=0;
  for(size_t q=0;q<sizeof(O)/sizeof(float);q++)((float*)O)[q]=1234567.0f;
  for(size_t q=0;q<sizeof(R)/sizeof(float);q++)((float*)R)[q]=1234567.0f;
'''
 if fc:
  text+=f'for(int n=0;n<32;n++)for(int c=0;c<{c};c++)'+ip('n','c','0','0')+'=xv(n,c,0,0,d);\n'
  text+=f'for(int k=0;k<{k};k++){{bias[k]=bv(k,d);for(int c=0;c<{c};c++)'+wp('k','c','0','0')+'=wv(k,c,0,0,d);}\n'
 else:
  text+=f'for(int n=0;n<32;n++)for(int c=0;c<{c};c++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++)'+ip('n','c','y+1','x+1')+'=xv(n,c,y,x,d);\n'
  text+=f'for(int k=0;k<{k};k++){{bias[k]=bv(k,d);for(int c=0;c<{c};c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)'+wp('k','c','r','s')+'=wv(k,c,r,s,d);}\n'
 text+='forward_relu();\nsize_t bad=0,checked=0,positive=0,negative=0,zero=0;\n'
 text+=f'for(int n=0;n<32;n++)for(int k=0;k<{k};k++)'
 if not fc:text+=f'for(int y=0;y<{h};y++)for(int x=0;x<{h+2 if layout=="FLAT" else h};x++)'
 text+='{double sum=bv(k,d);\n'
 if fc:text+=f'for(int c=0;c<{c};c++) sum+=(double)xv(n,c,0,0,d)*wv(k,c,0,0,d);\n'
 else:
  text+=f'for(int c=0;c<{c};c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){{\n'
  if layout=='FLAT':
   text+=f'int q=(y+r)*{h+2}+x+s;int iy=q/{h+2}-1,ix=q%{h+2}-1;\n'
  else:text+='int iy=y+r-1,ix=x+s-1;\n'
  text+=f'if(iy>=0&&iy<{h}&&ix>=0&&ix<{h})sum+=(double)xv(n,c,iy,ix,d)*wv(k,c,r,s,d);\n}}\n'
 text+='float raw=(float)sum;float relu=raw>0.0f?raw:0.0f;\n'
 text+='bad+=bits('+op('O','n','k','y','x')+')!=bits(raw)||bits('+op('R','n','k','y','x')+')!=bits(relu);\n'
 text+='checked++;positive+=raw>0;negative+=raw<0;zero+=raw==0;\n}\n'
 text+='printf("FUSION_CHECK data=%d outputs=%lu bad=%lu positive=%lu negative=%lu zero=%lu\\n",d,(unsigned long)checked,(unsigned long)bad,(unsigned long)positive,(unsigned long)negative,(unsigned long)zero);\n'
 text+='if(bad||((d==0||d==2)&&(!positive||!negative||!zero)))return 1;\n}\nputs("FUSION CHECK PASS");return 0;\n}\n'
 return text

def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out-dir',required=True,type=Path);ap.add_argument('--jobs',type=int,default=14);args=ap.parse_args()
 assert 1<=args.jobs<=30;args.out_dir.mkdir(parents=True,exist_ok=True)
 cases=json.loads((HERE/'cases.json').read_text())
 def check(task):
  case,name=task;d=ROOT/case['directory'];src=d/name
  assert re.search(r'Number of statements:\s*3\b',(d/'pluto.log').read_text()),d
  dest=args.out_dir/(case['layer']+'_'+case['layout']+'_'+name);dest.mkdir(exist_ok=True)
  driver=dest/'check.c';driver.write_text(harness(case,str(src)))
  cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fno-unroll-loops','-Wno-unknown-pragmas',str(driver),'-lm','-o',str(dest/'check')]
  r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=90)
  (dest/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
  r=subprocess.run([str((dest/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=300)
  (dest/'result.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
  out=dict(layer=case['layer'],layout=case['layout'],source=name,source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),datasets=3,comparison='bitwise raw and post-ReLU outputs',validation='PASS',result=r.stdout,command=cmd)
  (dest/'CHECK.json').write_text(json.dumps(out,indent=2)+'\n');print('PASS',case['layer'],case['layout'],name,flush=True)
  return out
 with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:rows=list(pool.map(check,[(c,s) for c in cases for s in ['input.c','out.c']]))
 (args.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,passed=len(rows),fpga_executed=False,rvv_generated=False),indent=2)+'\n')

if __name__=='__main__':main()
