#!/usr/bin/env python3
"""Append FP32 training BN to the actual validated forward+ReLU Pluto output."""
from pathlib import Path
import json,re,subprocess,hashlib,argparse
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent

def loops(axes,ranges,body,indent=0):
 return '\n'.join('  '*(indent+i)+f'for(int {a}=0;{a}<{ranges[a]};{a}++)' for i,a in enumerate(axes))+'\n'+'  '*(indent+len(axes))+body+'\n'

def generate(layouts=('matrix','NCHW'),canonical_forward=False,vector_forward=False):
 previous=json.loads((ROOT/'experiments/tilemind_flow/fusion/minivggnet_forward_relu_20261115/cases.json').read_text())
 cases=[]
 for old in previous:
  if old['layout'] not in layouts:continue
  fc=old['layer']=='fc1';k=old['outputs'];h=old.get('height',1);nstat=32*h*h
  src=ROOT/old['directory']/('vectorization/out.c' if vector_forward else 'out.c');text=src.read_text()
  start=text.index('void forward_relu(void)');head=text[:start]
  body=text[text.index('{',start)+1:text.rfind('}')]
  body=re.sub(r'\b(t\d+|lbv|ubv)\b',lambda m:'orig_'+m[1],body)
  declarations,forward=body.split('for (',1);forward='for ('+forward
  if canonical_forward:
   canonical=src.with_name('input.c').read_text()
   forward=canonical.split('#pragma scop',1)[1].split('#pragma endscop',1)[0]
   declarations=''
  shape=f'[32][{k}]' if fc else f'[32][{h}][{h}][{k}]' if old['layout']=='NHWC' else f'[32][{k}][{h}][{h}]'
  arrays=f'float bn_mean[{k}],bn_var[{k}],bn_gamma[{k}],bn_beta[{k}],bn_running_mean[{k}],bn_running_var[{k}];\n'
  arrays+=f'float bn_sum[{k}],bn_sqsum[{k}],bn_invstd[32][{k}],Xnorm{shape},Y{shape};\n'
  ranges=dict(k=k,n=32,y=h,x=h)
  red=['n'] if fc else ['n','y','x']
  suffix='[n][k]' if fc else '[n][y][x][k]' if old['layout']=='NHWC' else '[n][k][y][x]'
  ref='R'+suffix;norm='Xnorm'+suffix;out='Y'+suffix
  bn=f'for(int k=0;k<{k};k++) {{\n  bn_sum[k]=0.0f;\n'
  bn+=loops(red,ranges,'bn_sum[k]+='+ref+';',1)
  bn+=f'  bn_mean[k]=bn_sum[k]*(1.0f/{nstat});\n  bn_sqsum[k]=0.0f;\n'
  bn+=loops(red,ranges,'bn_sqsum[k]+=('+ref+'-bn_mean[k])*('+ref+'-bn_mean[k]);',1)
  bn+=f'  bn_var[k]=bn_sqsum[k]*(1.0f/{nstat});\n}}\n'
  if old['layout']=='NHWC':
   # Keep channel-contiguous traversal in the input, without reordering the
   # n,y,x additions within any one channel's FP32 reduction.
   bn=loops(['k'],ranges,'bn_sum[k]=0.0f;')
   bn+=loops(['n','y','x','k'],ranges,'bn_sum[k]+='+ref+';')
   bn+=loops(['k'],ranges,f'bn_mean[k]=bn_sum[k]*(1.0f/{nstat});')
   bn+=loops(['k'],ranges,'bn_sqsum[k]=0.0f;')
   bn+=loops(['n','y','x','k'],ranges,'bn_sqsum[k]+=('+ref+'-bn_mean[k])*('+ref+'-bn_mean[k]);')
   bn+=loops(['k'],ranges,f'bn_var[k]=bn_sqsum[k]*(1.0f/{nstat});')
  bn+=f'''for(int k=0;k<{k};k++) {{
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float){nstat}/((float){nstat}-1.0f)));
}}
'''
  work=norm+'=('+ref+'-bn_mean[k])*bn_invstd[n][k];\n'+out+'=bn_gamma[k]*'+norm+'+bn_beta[k];'
  if old['layout']=='NHWC':
   bn+=loops(['n','k'],ranges,'bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);')
   bn+=loops(['n','y','x','k'],ranges,'{ '+work+' }')
  else:
   bn+=f'for(int n=0;n<32;n++) for(int k=0;k<{k};k++) {{\n bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);\n'
   bn+=(' '+work+'\n' if fc else loops(['y','x'],ranges,'{ '+work+' }',1))+'}\n'
  if fc:directory=ROOT/'fc/tilemind_flow/minivggnet/fc1/fwd_fused_fc_relu_bn/pluto_fusion_20261115'
  else:directory=ROOT/'conv/tilemind_flow/minivggnet'/old['layer']/'fwd_fused_conv_relu_bn'/old['layout']/'pluto_fusion_20261115'
  if vector_forward:directory=directory/'from_vector_relu'
  directory.mkdir(parents=True,exist_ok=True)
  code='/* Actual prior fused forward+ReLU output, then training BN in one SCoP.\n * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.\n * No tiling, unrolling or RVV generation. All intermediate outputs retained.\n */\n'
  code+=head+arrays+'void forward_relu_bn(void) {\n'+declarations+'\n#pragma scop\n'+forward+'\n'+bn+'#pragma endscop\n}\n'
  if canonical_forward:code=code.replace('Actual prior fused forward+ReLU output','Equivalent canonical forward+ReLU statements, without inherited skew')
  (directory/'input.c').write_text(code)
  case=dict(old,directory=str(directory.relative_to(ROOT)),forward_relu_source=str(src.relative_to(ROOT)),forward_relu_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),bn_channels=k,bn_spatial_size=h*h,bn_reduction_elements=nstat)
  case['forward_input_kind']='vector_ordered_pluto_output' if vector_forward else 'canonical_unskewed' if canonical_forward else 'prior_pluto_output'
  case['bn_traversal']='n_y_x_k' if old['layout']=='NHWC' else 'channel_outer'
  if canonical_forward:
   case['canonical_source']=str(src.with_name('input.c').relative_to(ROOT));case['canonical_sha256']=hashlib.sha256(src.with_name('input.c').read_bytes()).hexdigest()
  cases.append(case)
 (HERE/('cases_staged.json' if vector_forward else 'cases_nhwc.json' if tuple(layouts)==('NHWC',) else 'cases.json')).write_text(json.dumps(cases,indent=2)+'\n')
 return cases

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--layout',nargs='+',choices=['matrix','NCHW','NHWC'],default=['matrix','NCHW']);p.add_argument('--canonical-forward',action='store_true');p.add_argument('--lastwriter',action='store_true');p.add_argument('--vector-forward',action='store_true');a=p.parse_args()
 assert not(a.canonical_forward and a.vector_forward)
 for c in generate(a.layout,a.canonical_forward,a.vector_forward):
  d=ROOT/c['directory'];cmd=[str(Path.home()/'pluto/polycc'),'input.c','--pet','--maxfuse','--notile','--prevector','--noparallel','--nounrolljam','--debug','-o','out.c']
  if a.lastwriter:cmd.insert(3,'--lastwriter')
  (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
  with (d/'pluto.log').open('w') as f:r=subprocess.run(['/usr/bin/time','-v','-o','resources.log','prlimit','--as=1073741824','--cpu=60','--',*cmd],cwd=d,stdout=f,stderr=subprocess.STDOUT,timeout=90)
  print(c['layer'],'exit',r.returncode,flush=True);assert r.returncode==0

if __name__=='__main__':main()
