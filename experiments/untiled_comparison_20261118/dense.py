"""Matched standalone convolution/FC sources, real RVV emitters, no host models."""
from pathlib import Path
import sys,json,re,hashlib,importlib.util,copy,math
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
sys.path[:0]=[str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),str(ROOT/'fc/tilemind_flow/minivggnet/_shared'),str(ROOT/'tools/tilemind')]
import unroll_rvv as convgen
from pycparser import c_ast as ca,c_generator
import ir

def load(name,path):
 sp=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(sp);sp.loader.exec_module(m);return m
fcgen=load('matched_fc_unroll',ROOT/'fc/tilemind_flow/minivggnet/_shared/unroll.py')
drivergen=load('matched_conv_driver',ROOT/'conv/tilemind_flow/minivggnet/_shared/measurement_suite/driver.py')
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def put(d,name,s):p=d/name;p.write_text(s);return p

def full_conv(x,d):
 old=ROOT/x['source'];casepath=old.parents[2]/'case.json'
 # source: <case>/unrolls/<variant>/rvv.c
 case=json.loads(casepath.read_text());base=casepath.parent
 model=json.loads((base/'flow/tilemind/model.json').read_text())
 original=next((base/'flow/scalar').glob('tiles_*/out.c'))
 tree,mapping,points,vector=convgen.load(original,model,case)
 def transform(node):
  if isinstance(node,ca.Compound):node.block_items=[transform(n) for n in ir.children(node)];return node
  if isinstance(node,ca.For):
   name=ir.loop(node)[0];node.stmt=transform(node.stmt)
   axis=mapping.get(name)
   if axis and points.get(axis)!=name:return node.stmt
   if axis:
    node.init.rvalue=ca.Constant('int','0');node.cond=ca.BinaryOp('<=',ca.ID(name),ca.Constant('int',str(case['ranges'][axis]-1)))
   return node
  return node
 tree=transform(copy.deepcopy(tree));decl='int '+','.join('t'+str(i) for i in range(1,30))+'; int lbv,ubv;'
 scalar='\n'.join('float '+a+''.join(f'[{n}]' for n in dims)+';' for a,dims in case['arrays'].items())+'\nvoid kernel(void){'+decl+'\n'+c_generator.CGenerator().visit(tree)+'\n}\n'
 scalarpath=put(d,'untiled_scalar.c',scalar);put(d,'pluto.log',original.with_name('pluto.log').read_text())
 mode=x['row']['variant'].rsplit('_',1)[-1]
 code,info=convgen.generate(scalarpath,model,case,int(x['architecture'].split('_V')[1]),x['row']['lmul'],x['row']['factors'],mode)
 put(d,'kernel.c',code)
 # Original RVV source is pinned. Same generator/options on full point extents.
 prefix=drivergen.driver(case).split('int main(void){')[0]
 alias='B' if case['layout']=='flat' and case['operation']!='dweights' else 'D'
 source='#ifdef NATIVE_REFERENCE\n#define FC_REFERENCE 1\n#endif\n'+prefix+'\n'
 source+='void initialize_data(int data){initialize(data);}\n'
 source+='#ifndef NATIVE_REFERENCE\n#define O '+alias+'\n#define kernel untiled_operation\n#include "kernel.c"\n#undef kernel\n#undef O\n#endif\n'
 source+='void kernel(void){\n#ifdef NATIVE_REFERENCE\nreference(0);\n#else\nprepare();untiled_operation();dense_output();\n#endif\n}\n'
 # Reference depends on fixture contents, not the integer dataset parameter.
 source+='float observe(size_t i){return ((float*)D)[i];}\n'
 count=math.prod(case['arrays']['O'])
 if alias=='B':count=32*(case['shape']['C'] if case['operation']=='dinput' else case['shape']['K'])*case['shape']['H']**2
 return source,count,info

def full_fc(x,d):
 row=x['row'];layer=row['layer'];op=row['operation'];base=ROOT/'fc/tilemind_flow/minivggnet/history'/layer/op
 scalar=next((base/'flow/scalar').glob('tiles_*/out.c'))
 tree,decl,init,arrays=fcgen.read_tiled(scalar)
 probe=fcgen.FlowGen(tree,init,row['lmul'],1,1,row['vlen'])
 chain,_=fcgen.chain_of(tree);P,L=probe.P[1],probe.L[1]
 # Keep precisely the selected point order, with all cache coordinates removed.
 # Full reduction length comes from the scalar operand's declared shape.
 dim={re.search(r'float (\w+)',a)[1]:[int(n) for n in re.findall(r'\[(\d+)\]',a)] for a in arrays}
 red=dim['a'][1] if op=='fwd' else dim['input'][0]
 rows=dim['a'][0] if op=='fwd' else dim['d_weights'][0]
 width=dim['c'][1] if op=='fwd' else dim['d_weights'][1]
 vec=chain[-1][4][0];newvec=('vec',vec[1],'0',str(width-1),vec[4])
 newtree=[('for',P,'0',str(rows-1),[('for',L,'0',str(red-1),[newvec])])]
 factor=row['factors'];R=factor['i' if op=='fwd' else 'k'];Q=factor['vector_strips']
 entry='untiled_fc_operation';gen=fcgen.FlowGen(newtree,init,row['lmul'],R,Q,row['vlen'])
 code=gen.source(entry,decl).replace('#include "../arrays.h"','#include "arrays.h"').replace('cache tiling is unchanged.','full extents, no LLC tiling; selected blocking unchanged.')
 put(d,'kernel.c',code);put(d,'arrays.h','#pragma once\n'+'\n'.join('extern '+a for a in arrays)+'\n')
 defs='\n'.join(arrays)+'\n';IN=dim['a'][1] if op=='fwd' else dim['input'][1];OUT=width
 if op=='fwd':
  fixture=f'for(int n=0;n<32;n++)for(int j=0;j<{IN};j++)a[n][j]=(float)((n*7+j*3+data*5)%11-5);\nfor(int j=0;j<{IN};j++)for(int p=0;p<{OUT};p++)b[j][p]=(float)((j*5+p*3+data*7)%13-6);\nfor(int p=0;p<{OUT};p++)bias[p]=(float)((p+data)%3-1);'
  scalarbody=f'for(int n=0;n<32;n++)for(int p=0;p<{OUT};p++){{float sum=bias[p];for(int j=0;j<{IN};j++)sum+=a[n][j]*b[j][p];c[n][p]=sum;}}'
  observed='((float*)c)[i]';ND=32*OUT
 else:
  fixture=f'for(int n=0;n<32;n++)for(int k=0;k<{IN};k++)input[n][k]=(float)((n*7+k*3+data*5)%11-5);\nfor(int n=0;n<32;n++)for(int p=0;p<{OUT};p++)d_output[n][p]=(float)((n*5+p*3+data*7)%13-6);'
  scalarbody=f'for(int k=0;k<{IN};k++)for(int p=0;p<{OUT};p++){{float sum=0;for(int n=0;n<32;n++)sum+=input[n][k]*d_output[n][p];d_weights[k][p]=sum;}}'
  observed='((float*)d_weights)[i]';ND=IN*OUT
 source='#include <stddef.h>\n'+defs+'void initialize_data(int data){'+fixture+'}\n#ifndef NATIVE_REFERENCE\n#include "kernel.c"\n#endif\nvoid kernel(void){\n#ifdef NATIVE_REFERENCE\n'+scalarbody+'\n#else\n'+entry+'();\n#endif\n}\nfloat observe(size_t i){return '+observed+';}\n'
 return source,ND,dict(rows=R,strips=Q,lmul=row['lmul'],cache_tiling=False)

HEADER='#include <stddef.h>\n#define ND {count}\nvoid initialize_data(int);\nvoid kernel(void);\nfloat observe(size_t);\n'
CHECK=r'''
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"
extern const unsigned char expected_data[];
static int check(int data){int bad=0;for(size_t i=0;i<ND;i++){float f=observe(i);uint32_t got,want;memcpy(&got,&f,4);memcpy(&want,expected_data+((size_t)data*ND+i)*4,4);bad+=got!=want;}return bad;}
'''
DRIVER='int main(void){int bad=0;for(int data=0;data<3;data++){initialize_data(data);kernel();int count=check(data);printf("CHECK data=%d bad=%d\\n",data,count);bad+=count;}printf("OPERATORS %s\\n",bad?"FAIL":"PASS");return bad!=0;}\n'
MEASURE=r'''
static unsigned long cycles(void){unsigned long x;asm volatile("fence;csrr %0,cycle":"=r"(x)::"memory");return x;}
int main(void){
#ifdef FPGA
extern char __bss_start[],end[] __asm__("timer");for(volatile char *p=__bss_start;p<end;p++)*p=0;
#endif
initialize_data(0);unsigned long t=cycles();kernel();t=cycles()-t;int bad=check(0);printf("RESULT kernel=0 data=0 total=%lu outputs=%d bad=%d\n",t,ND,bad);printf("CHECK %s\n",bad?"FAIL":"PASS");return bad!=0;}
'''
ORACLE='#include <stdio.h>\n#include "source.h"\nint main(void){for(int data=0;data<3;data++){initialize_data(data);kernel();for(size_t i=0;i<ND;i++){float f=observe(i);if(fwrite(&f,4,1,stdout)!=1)return 2;}}return 0;}\n'
def pack(d,source,count):
 put(d,'source.c',source);put(d,'source.h',HEADER.format(count=count));put(d,'driver.c',CHECK+DRIVER);put(d,'measurement.c',CHECK+MEASURE);put(d,'oracle.c',ORACLE);put(d,'expected.S','.section .rodata.expected,"a",@progbits\n.balign 128\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')

def main():
 rows=json.loads((HERE/'SELECTION.json').read_text());plans=[];errors=[]
 for x in rows:
  if x['family'] not in ('conv','fc'):continue
  d=HERE/'dense_sources'/str(x['comparison_id']);d.mkdir(parents=True,exist_ok=True)
  try:
   source,count,info=(full_conv if x['family']=='conv' else full_fc)(x,d)
   pack(d,source,count);plans.append(dict(x,directory=str(d.relative_to(ROOT)),outputs=count,untiled_source=str((d/'kernel.c').relative_to(ROOT)),untiled_sha256=sha(d/'kernel.c'),generation=info))
   print('GENERATED',x['comparison_id'],x['case'],x['architecture'],flush=True)
  except Exception as e:
   errors.append(dict(comparison_id=x['comparison_id'],case=x['case'],error=repr(e)));print('ERROR',errors[-1],flush=True)
 (HERE/'DENSE_PLAN.json').write_text(json.dumps(plans,indent=2)+'\n');(HERE/'GENERATION_ERRORS.json').write_text(json.dumps(errors,indent=2)+'\n')
 print('TOTAL',len(plans),'errors',len(errors),flush=True)
if __name__=='__main__':main()
