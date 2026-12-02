#!/usr/bin/env python3
"""Fresh BN5 training forward and BN1..BN5 full backward scalar flows."""
from pathlib import Path
import ctypes as ct
import hashlib,json,re,subprocess,sys,shutil
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];DEST=ROOT/'operators/tilemind_flow/minivggnet'
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from fusion import run as tile_flow
PLUTO=Path.home()/'pluto/polycc';FORMAT=Path.home()/'.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format'
CASES=[dict(name='bn5_NC_forward',mode='forward',C=512,S=1,layout='NC'),dict(name='bn1_bn2_NCHW_backward_full',mode='backward',C=32,S=1024,layout='NCHW'),dict(name='bn3_bn4_NCHW_backward_full',mode='backward',C=64,S=256,layout='NCHW'),dict(name='bn5_NC_backward_full',mode='backward',C=512,S=1,layout='NC')]
def cell(name,sub):
 m=re.match(r'(bn\d(?:_bn\d)?)_(NCHW|NC)_(forward|backward_full)$',name);return DEST/m[1]/('fwd' if m[3]=='forward' else 'bwd')/m[2]/sub
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):p.write_text(json.dumps(x,indent=2)+'\n')
def signature(row):
 C,S=row['C'],row['S'];shape=f'[restrict 32][{C}]'+(f'[{S}]' if S>1 else '')
 if row['mode']=='forward':
  return f'void kernel(const float input{shape}, float output{shape}, float x_norm{shape}, const float gamma[restrict {C}], const float beta[restrict {C}], float mean[restrict {C}], float variance[restrict {C}], float running_mean[restrict {C}], float running_var[restrict {C}], float sum[restrict {C}], float sq[restrict {C}], float inv[restrict {C}])'
 return f'void kernel(const float d_output{shape}, const float x_norm{shape}, const float gamma[restrict {C}], const float variance[restrict {C}], float dxnorm{shape}, float d_gamma[restrict {C}], float d_beta[restrict {C}], float S1[restrict {C}], float S2[restrict {C}], float d_input{shape}, float inv[restrict {C}])'
def source(row,literal):
 C,S=row['C'],row['S'];N=32*S
 def at(a,n='n',c='c',s='s'):return f'{a}[{n}][{c}]'+(f'[{s}]' if S>1 else '')
 def samples(body):return 'for(int n=0;n<32;n++){\n'+(f'for(int s=0;s<{S};s++){{\n' if S>1 else '')+body+('}\n' if S>1 else '')+'}\n'
 head='#include <math.h>\n#include <stddef.h>\n'+signature(row)+' {\n'
 if row['mode']=='forward':
  if literal:
   body='for(int c=0;c<512;c++){\nfloat avg=0.0f;\n'+samples('avg += '+at('input')+';\n')+'sum[c]=avg;\navg *= (1.0f/32.0f);\nfloat var=0.0f;\n'+samples('float diff='+at('input')+'-avg;\nvar += diff*diff;\n')+'sq[c]=var;\nmean[c]=avg;\nvariance[c]=var*(1.0f/32.0f);\n}\n'
  else:
   body='for(int c=0;c<512;c++){\nsum[c]=0.0f;\n'+samples('sum[c] += '+at('input')+';\n')+'mean[c]=sum[c]*(1.0f/32.0f);\nsq[c]=0.0f;\n'+samples('sq[c] += ('+at('input')+'-mean[c])*('+at('input')+'-mean[c]);\n')+'variance[c]=sq[c]*(1.0f/32.0f);\n}\n'
  body+='for(int c=0;c<512;c++){\nrunning_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*mean[c];\nrunning_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(variance[c]*(32.0f/31.0f));\n}\n'
  body+='for(int n=0;n<32;n++){\nfor(int c=0;c<512;c++){\n'
  if literal:body+='const float inv_std=1.0f/sqrtf(variance[c]+0.00001);\ninv[c]=inv_std;\n'
  else:body+='inv[c]=1.0f/sqrtf(variance[c]+0.00001);\n'
  body+=at('x_norm')+'=('+at('input')+'-mean[c])*'+('inv_std' if literal else 'inv[c]')+';\n'+at('output')+'=gamma[c]*'+at('x_norm')+'+beta[c];\n}\n}\n'
 else:
  if literal:
   body=f'for(int c=0;c<{C};c++){{\nconst float g=gamma[c];\nfloat dg=0.0f,db=0.0f,s1=0.0f,s2=0.0f;\n'
   body+=samples('const float d='+at('d_output')+',xn='+at('x_norm')+';\nconst float dxn=d*g;\n'+at('dxnorm')+'=dxn;\ndg+=xn*d;\ndb+=d;\ns1+=dxn;\ns2+=dxn*xn;\n')
   body+='d_gamma[c]=dg;d_beta[c]=db;S1[c]=s1;S2[c]=s2;\n}\n'
  else:
   body=f'for(int c=0;c<{C};c++){{\nd_gamma[c]=0.0f;d_beta[c]=0.0f;S1[c]=0.0f;S2[c]=0.0f;\n'
   body+=samples(at('dxnorm')+'='+at('d_output')+'*gamma[c];\nd_gamma[c]+='+at('x_norm')+'*'+at('d_output')+';\nd_beta[c]+='+at('d_output')+';\nS1[c]+='+at('dxnorm')+';\nS2[c]+='+at('dxnorm')+'*'+at('x_norm')+';\n')+'}\n'
  body+=f'for(int n=0;n<32;n++){{\nfor(int c=0;c<{C};c++){{\n'
  if literal:
   body+='const float inv_std=1.0f/sqrtf(variance[c]+0.00001);\ninv[c]=inv_std;\nconst float s1_c=S1[c],s2_c=S2[c];\n'
   body+=(f'for(int s=0;s<{S};s++){{\n' if S>1 else '')+'float dxn='+at('dxnorm')+',xn='+at('x_norm')+f';\nfloat term=(s1_c+xn*s2_c)/(float){N};\n'+at('d_input')+'=inv_std*(dxn-term);\n'+('}\n' if S>1 else '')
  else:
   body+='inv[c]=1.0f/sqrtf(variance[c]+0.00001);\n'+(f'for(int s=0;s<{S};s++){{\n' if S>1 else '')+at('d_input')+'=inv[c]*('+at('dxnorm')+'-(S1[c]+'+at('x_norm')+f'*S2[c])/(float){N});\n'+('}\n' if S>1 else '')
  body+='}\n}\n'
 return head+('' if literal else '#pragma scop\n')+body+('' if literal else '#pragma endscop\n')+'}\n'

def native_check(row,reference,candidate):
 import numpy as np
 C,S=row['C'],row['S'];N=32*C*S
 libs=[]
 for path in (reference,candidate):
  libpath=path.with_suffix('.so');log=path.with_suffix('.build.log')
  with log.open('w') as f:subprocess.run(['gcc','-shared','-fPIC','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-Wno-unknown-pragmas',path,'-lm','-o',libpath],check=True,stdout=f,stderr=subprocess.STDOUT)
  lib=ct.CDLL(str(libpath));lib.kernel.argtypes=[ct.c_void_p]*(12 if row['mode']=='forward' else 11);libs.append(lib)
 rng=np.random.default_rng(20261118);checks=[]
 for dataset in range(5):
  if row['mode']=='forward':
   x=(rng.standard_normal(N)*[1,0,.001,100,1][dataset]).astype(np.float32)
   if dataset==4:x=(np.arange(N,dtype=np.int32)%17-8).astype(np.float32)*.25+64
   seed=[x,np.full(N,-77,dtype=np.float32),np.full(N,-77,dtype=np.float32),rng.uniform(-2,2,C).astype(np.float32),rng.uniform(-1,1,C).astype(np.float32),np.full(C,-77,dtype=np.float32),np.full(C,-77,dtype=np.float32),rng.standard_normal(C).astype(np.float32),rng.uniform(.1,2,C).astype(np.float32),np.full(C,-77,dtype=np.float32),np.full(C,-77,dtype=np.float32),np.full(C,-77,dtype=np.float32)]
   observe=[1,2,5,6,7,8,9,10,11]
  else:
   dy=(rng.standard_normal(N)*[1,0,.001,100,1][dataset]).astype(np.float32);xn=rng.standard_normal(N).astype(np.float32)
   if dataset==4:xn=(np.arange(N,dtype=np.int32)%17-8).astype(np.float32)*.25+16
   var=rng.uniform(0,3,C).astype(np.float32);var[0]=0.0
   seed=[dy,xn,rng.uniform(-2,2,C).astype(np.float32),var,np.full(N,-77,dtype=np.float32),*[np.full(C,-77,dtype=np.float32) for _ in range(4)],np.full(N,-77,dtype=np.float32),np.full(C,-77,dtype=np.float32)]
   observe=[4,5,6,7,8,9,10]
  got=[]
  for lib in libs:
   args=[a.copy() for a in seed];lib.kernel(*(a.ctypes.data for a in args));got.append(args)
  bad={str(i):int(np.count_nonzero(got[0][i].view(np.uint32)!=got[1][i].view(np.uint32))) for i in observe}
  checks.append(dict(dataset=dataset,bad=bad,passed=not any(bad.values())))
 return dict(passed=all(c['passed'] for c in checks),checks=checks)

def main():
 rows=[]
 for row in CASES:
  name=row['name'];d=cell(name,'scalar');pl=cell(name,'pluto');d.mkdir(parents=True,exist_ok=True);pl.mkdir(parents=True,exist_ok=True)
  for namepart,literal in [('scalar.c',True),('pluto_input.c',False)]:
   p=d/namepart;p.write_text(source(row,literal));subprocess.run([FORMAT,'-style=LLVM','-i',p],check=True)
  record=dict(row,input_check=native_check(row,d/'scalar.c',d/'pluto_input.c'));assert record['input_check']['passed']
  for mode,flags in [('fusion_only',['--nointratileopt','--noprevector']),('vector_order',['--intratileopt','--prevector'])]:
   out=HERE/name/mode;out.mkdir(parents=True,exist_ok=False);shutil.copyfile(d/'pluto_input.c',out/'input.c')
   cmd=[str(PLUTO),'input.c','--pet','--maxfuse','--notile',*flags,'--nounrolljam','--noparallel','--debug','-o','out.c'];save(out/'command.json',cmd)
   with (out/'pluto.log').open('w') as f:proc=subprocess.run(cmd,cwd=out,stdout=f,stderr=subprocess.STDOUT,timeout=90)
   assert proc.returncode==0,(name,mode)
   check=native_check(row,d/'scalar.c',out/'out.c');assert check['passed'],(name,mode,check)
   target=pl/('fused.c' if mode=='fusion_only' else 'reordered_vector.c');shutil.copyfile(out/'out.c',target);subprocess.run([FORMAT,'-style=LLVM','-i',target],check=True)
   record[mode]=check;print(name,mode,'PASS',flush=True)
  tiledir=HERE/name/'tilemind';tiledir.mkdir(exist_ok=False)
  src=pl/'reordered_vector.c';spec=dict(source=str(src),source_sha256=sha(src),function='kernel',layout=row['layout'],group=name);save(tiledir/'spec.json',spec)
  try:
   result=tile_flow(tiledir/'spec.json',tiledir/'flow',PLUTO,cache_bytes=2097152,timeout=90)
   check=native_check(row,d/'scalar.c',Path(result['tiled_source']));assert check['passed'],(name,check)
   target=pl/'tiled.c';shutil.copyfile(result['tiled_source'],target);subprocess.run([FORMAT,'-style=LLVM','-i',target],check=True)
   record['tiling']=dict(result,check=check);print(name,'TILED',result['tiles'],result['footprint_bytes'],'PASS',flush=True)
  except Exception as exc:record['tiling_error']=repr(exc);print(name,'TILING ERROR',repr(exc),flush=True)
  record['source_hashes']={p.name:sha(p) for p in [*d.glob('*.c'),*pl.glob('*.c')]};save(pl/'provenance.json',record);rows.append(record);save(HERE/'FLOW_RESULTS.json',rows)
 save(HERE/'CASES.json',CASES)

if __name__=='__main__':main()
