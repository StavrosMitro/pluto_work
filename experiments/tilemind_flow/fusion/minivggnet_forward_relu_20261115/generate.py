#!/usr/bin/env python3
"""Generate scalar forward+ReLU SCoPs, no tiling or unrolling. Stock Pluto only."""
from pathlib import Path
import json,subprocess
ROOT=Path(__file__).resolve().parents[4]
HERE=Path(__file__).resolve().parent

def loop(axes,ranges,statement,indent=0):
 return '\n'.join('  '*(indent+i)+f'for(int {a}=0;{a}<{ranges[a]};{a}++)' for i,a in enumerate(axes))+'\n'+'  '*(indent+len(axes))+statement+'\n'

def generate():
 cases=[]
 fc=ROOT/'fc/tilemind_flow/minivggnet/fc1/fwd_fused_fc_relu/pluto_fusion_20261115'
 ranges={'n':32,'j':4096,'p':512}
 code='''/* FC1 forward + ReLU: bias seed, complete reduction, then SELECT.
 * Separate O (preactivation) and R (ReLU result), no tiling/unrolling.
 */
float I[32][4096], W[4096][512], bias[512], O[32][512], R[32][512];
void forward_relu(void) {
#pragma scop
'''
 code+=loop(['n','p'],ranges,'O[n][p]=bias[p];')
 code+=loop(['n','j','p'],ranges,'O[n][p]+=I[n][j]*W[j][p];')
 code+=loop(['n','p'],ranges,'R[n][p]=O[n][p]>0.0f ? O[n][p] : 0.0f;')
 code+='#pragma endscop\n}\n'
 cases.append(dict(layer='fc1',layout='matrix',directory=str(fc.relative_to(ROOT)),batch=32,inputs=4096,outputs=512))
 fc.mkdir(parents=True,exist_ok=True);(fc/'input.c').write_text(code)
 for layer,c,h in [('conv1_2',32,32),('conv2_2',64,16)]:
  for layout in ['NCHW','NHWC','FLAT']:
   d=ROOT/'conv/tilemind_flow/minivggnet'/layer/'fwd_fused_conv_relu'/layout/'pluto_fusion_20261115'
   k=c
   if layout=='NCHW':
    declarations=f'float I[32][{c}][{h+2}][{h+2}],W[{k}][{c}][3][3],bias[{k}],O[32][{k}][{h}][{h}],R[32][{k}][{h}][{h}];\n'
    point=['n','k','y','x'];red=['c','r','s'];out='O[n][k][y][x]';result='R[n][k][y][x]'
    product='I[n][c][y+r][x+s]*W[k][c][r][s]'
   elif layout=='NHWC':
    declarations=f'float I[32][{h+2}][{h+2}][{c}],W[3][3][{c}][{k}],bias[{k}],O[32][{h}][{h}][{k}],R[32][{h}][{h}][{k}];\n'
    point=['n','y','x','k'];red=['r','s','c'];out='O[n][y][x][k]';result='R[n][y][x][k]'
    product='I[n][y+r][x+s][c]*W[r][s][c][k]'
   else:
    declarations=f'float I[32][{c}][{(h+2)*(h+2)+2}],W[{k}][{c}][3][3],bias[{k}],O[32][{k}][{h*(h+2)}],R[32][{k}][{h*(h+2)}];\n'
    point=['n','k','t'];red=['c','r','s'];out='O[n][k][t]';result='R[n][k][t]'
    product=f'I[n][c][t+r*{h+2}+s]*W[k][c][r][s]'
   ranges=dict(n=32,c=c,k=k,y=h,x=h,t=h*(h+2),r=3,s=3)
   code='''/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
'''+declarations+'void forward_relu(void) {\n#pragma scop\n'
   code+=loop(point,ranges,out+'=bias[k];')
   code+=loop(point+red,ranges,out+'+='+product+';')
   code+=loop(point,ranges,result+'='+out+'>0.0f ? '+out+' : 0.0f;')
   code+='#pragma endscop\n}\n'
   d.mkdir(parents=True,exist_ok=True);(d/'input.c').write_text(code)
   cases.append(dict(layer=layer,layout=layout,directory=str(d.relative_to(ROOT)),batch=32,channels=c,outputs=k,height=h,width=h))
 (HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')
 return cases

def main():
 for case in generate():
  d=ROOT/case['directory']
  cmd=[str(Path.home()/'pluto/polycc'),'input.c','--pet','--maxfuse','--notile','--prevector','--noparallel','--nounrolljam','--debug','-o','out.c']
  (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
  with (d/'pluto.log').open('w') as f:
   p=subprocess.run(['prlimit','--as=1073741824','--cpu=60','--',*cmd],cwd=d,stdout=f,stderr=subprocess.STDOUT,timeout=90)
  print(case['layer'],case['layout'],'Pluto exit',p.returncode,flush=True)
  assert p.returncode==0

if __name__=='__main__':main()
