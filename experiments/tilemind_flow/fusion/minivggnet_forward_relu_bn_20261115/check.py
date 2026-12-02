#!/usr/bin/env python3
"""Validate forward, ReLU and training BN outputs/stats against scalar oracles."""
from pathlib import Path
import argparse,importlib.util,json,concurrent.futures,hashlib,re,subprocess
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('forward_relu_checks',ROOT/'experiments/tilemind_flow/fusion/minivggnet_forward_relu_20261115/check.py')
old=importlib.util.module_from_spec(spec);spec.loader.exec_module(old)

def harness(c,source):
 fc=c['layer']=='fc1';k=c['bn_channels'];h=c.get('height',1);size=32*h*h
 ref=lambda name:f'{name}[n][k]' if fc else f'{name}[n][y][x][k]' if c['layout']=='NHWC' else f'{name}[n][k][y][x]'
 spatial='' if fc else f'for(int y=0;y<{h};y++)for(int x=0;x<{h};x++)'
 text=old.harness(c,source).replace('forward_relu();','forward_relu_bn();')
 text=text.replace('#include <stdio.h>','#include <stdio.h>\n#include <math.h>')
 text=text.replace('int main(void) {',f'static float ref_mean[{k}],ref_var[{k}];\nint main(void) {{')
 init=f'''for(int k=0;k<{k};k++) {{
 bn_mean[k]=999;bn_var[k]=888;
 bn_gamma[k]=(float)(k%7-3)*0.125f;bn_beta[k]=(float)(k%11-5)*0.25f;
 bn_running_mean[k]=(float)(k%13-6)*0.25f;
 bn_running_var[k]=0.5f+(float)k/32.0f;
}}
for(size_t q=0;q<sizeof(Y)/sizeof(float);q++){{((float*)Y)[q]=7654321.0f;((float*)Xnorm)[q]=7654321.0f;}}
forward_relu_bn();'''
 text=text.replace('forward_relu_bn();',init)
 oracle=f'''size_t bn_bad=0;
for(int k=0;k<{k};k++) {{
 float mean=0.0f;
 for(int n=0;n<32;n++){spatial} mean+={ref('R')};
 mean*=1.0f/{size};
 float var=0.0f;
 for(int n=0;n<32;n++){spatial}{{float diff={ref('R')}-mean;var+=diff*diff;}}
 var*=1.0f/{size};
 ref_mean[k]=mean;ref_var[k]=var;
 float N=(float){size};float bessel=N/(N-1.0f);
 float rm=(1.0f-0.1f)*((float)(k%13-6)*0.25f)+0.1f*mean;
 float rv=(1.0f-0.1f)*(0.5f+(float)k/32.0f)+0.1f*(var*bessel);
 bn_bad+=bits(bn_mean[k])!=bits(mean)||bits(bn_var[k])!=bits(var)||bits(bn_running_mean[k])!=bits(rm)||bits(bn_running_var[k])!=bits(rv);
}}
for(int n=0;n<32;n++)for(int k=0;k<{k};k++){{
 float inv=1.0f/sqrtf(ref_var[k]+0.00001);
 {spatial}{{
  float xn=({ref('R')}-ref_mean[k])*inv;
  float expected_y=bn_gamma[k]*xn+bn_beta[k];
  bn_bad+=bits({ref('Xnorm')})!=bits(xn)||bits({ref('Y')})!=bits(expected_y);
 }}
}}
printf("BN_CHECK data=%d outputs=%d bad=%lu\\n",d,{32*k*h*h},(unsigned long)bn_bad);
if(bn_bad)return 2;
'''
 token='if(bad||((d==0||d==2)&&(!positive||!negative||!zero)))return 1;\n'
 assert token in text
 return text.replace(token,token+oracle)

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--out-dir',required=True,type=Path);p.add_argument('--jobs',type=int,default=6);p.add_argument('--cases',type=Path,default=HERE/'cases.json');p.add_argument('--bounds',action='store_true');p.add_argument('--sources',nargs='+',choices=['input.c','out.c','vectorization/out.c'],default=['input.c','out.c']);a=p.parse_args();a.out_dir.mkdir(parents=True,exist_ok=True)
 assert 1<=a.jobs<=30;cases=json.loads(a.cases.read_text())
 def check(task):
  c,name=task;d=ROOT/c['directory'];src=d/name
  assert re.search(r'Number of statements:\s*14\b',(d/'pluto.log').read_text()),d
  out=a.out_dir/(c['layer']+'_'+c['layout']+'_'+c.get('policy','baseline')+'_'+name.replace('/','_'));out.mkdir(exist_ok=True)
  driver=out/'check.c';driver.write_text(harness(c,str(src)))
  cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fno-unroll-loops','-Wno-unknown-pragmas',str(driver),'-lm','-o',str(out/'check')]
  if a.bounds:cmd[1:1]=['-fsanitize=bounds','-fno-sanitize-recover=bounds']
  r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=90);(out/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
  r=subprocess.run([str((out/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=300);(out/'result.log').write_text(r.stdout)
  if r.returncode==0:assert len(re.findall(r'^BN_CHECK data=\d outputs=\d+ bad=0$',r.stdout,re.M))==3,r.stdout
  row=dict(layer=c['layer'],layout=c['layout'],policy=c.get('policy'),source=name,source_path=str(src.relative_to(ROOT)),source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),datasets=3,comparison='bitwise forward/ReLU/x_norm/BN output/mean/variance/EMA',validation='PASS' if r.returncode==0 else 'FAIL',exit_code=r.returncode,bounds_sanitizer=a.bounds,result=r.stdout,command=cmd)
  (out/'CHECK.json').write_text(json.dumps(row,indent=2)+'\n');print(row['validation'],c['layer'],c.get('policy','baseline'),name,flush=True);return row
 with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:rows=list(ex.map(check,[(c,n) for c in cases for n in a.sources if (ROOT/c['directory']/n).exists()]))
 (a.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,passed=sum(r['validation']=='PASS' for r in rows),total=len(rows),fpga_executed=False,rvv_generated=False),indent=2)+'\n')

if __name__=='__main__':main()
