#!/usr/bin/env python3
"""Sampled direct-dW and im2col/GEMM host + actual RVV Spike validation.

Independent scatter/int64 references are calculated natively, embedded as
golden tensors, and checked elementwise on Spike. No scalar oracle execution
on Spike and no claim of FPGA cycle measurements.
"""
import argparse
import concurrent.futures
import json
from pathlib import Path
import re
import sys
ROOT=Path(__file__).resolve().parent
import batch_tiling as batch
sys.path.insert(0,str(ROOT/'dinput'))
import spike_smoke as spike
OUT=ROOT/'backward_validation'
FLAGS=[x if not x.startswith('-march=') else '-march=rv64imafc_zve64f_zfh_zvfh' for x in spike.FLAGS]

def compile_one(src,obj,extra=()):
    batch.operation([str(spike.CC),*FLAGS,*extra,'-c',str(src),'-o',str(obj)],obj.parent,obj.name+'.compile.log')
    return obj

def runtime():
    directory=OUT/'runtime';directory.mkdir(parents=True,exist_ok=True)
    sources=[ROOT/'input_stationary/spike_crt.S',ROOT/'input_stationary/spike_runtime.c',
             *[spike.ARA/'apps/common'/p for p in ('printf.c','serial.c','string.c')]]
    result=[]
    for src in sources:
        obj=directory/(src.stem+'.o')
        if not obj.exists():compile_one(src,obj)
        result.append(obj)
    return result

def definitions(row):
    return [f'-D{k}={v}' for k,v in dict(**row['shape'],LAYOUT={'nchw':0,'nhwc':1,'flat':2}[row['layout']]).items()]

def one(job,rt):
    suite,row,vlens=job;directory=OUT/suite/(row['directory'].replace('/','__'))
    directory.mkdir(parents=True,exist_ok=True)
    target=ROOT/row['directory'];defs=definitions(row)
    record=directory/'result.json'
    key=dict(source=batch.sha(target/'rvv.c'),defs=defs,vlens=vlens)
    if suite=='gemm':key['gemm']=batch.sha(ROOT/row['gemm'])
    if record.exists():
        old=json.loads(record.read_text())
        if old.get('complete') and old.get('key')==key and all(batch.sha(directory/p)==h for p,h in old['artifacts'].items()):return old
    checker=ROOT/'dweights'/('check_gemm.c' if suite=='gemm' else 'check.c')
    original=checker.read_text();source=original
    dump='''
  FILE *gold=fopen("gold.bin","wb"); if(!gold)return 90;
  for(size_t i=0;i<(size_t)K*C*9;i++) {
    float expected=(float)(int32_t)ref[i] SCALE;
    if(fwrite(&expected,4,1,gold)!=1)return 91;
  }
  if(fclose(gold))return 92;
'''.replace(' SCALE',' * 0.015625f' if suite=='gemm' else '')
    source=source.replace('  dweight();',dump+('  dweight();' if suite=='gemm' else '  return 0;'))
    (directory/'native.c').write_text(source)
    native_sources=[str(directory/'native.c')]
    if suite=='gemm':native_sources += [str(target/'rvv.c'),str(ROOT/'dweights/im2col_gemm_host.c')]
    else:native_sources += [str(ROOT/'dweights/batch_only'/('reduction' if row['layout']!='nhwc' else 'output_stationary')/row['group']/'out.c')]
    command=['gcc-13' if suite=='gemm' else 'clang','-O2','-march=native','-std=gnu99','-DDW_HOST',*defs,
             '-fno-fast-math','-ffp-contract=off','-fsanitize=undefined,bounds',
             '-I'+str(ROOT/'dweights'),*native_sources,'-lm','-o','native.check']
    batch.operation(command,directory,'native.build.log')
    native_log=batch.operation([str(directory/'native.check')],directory,'native.log',300)
    if suite=='gemm':assert 'GEMM PASS' in native_log,native_log[-1000:]
    assert (directory/'gold.bin').stat().st_size==row['shape']['K']*row['shape']['C']*9*4
    # Reuse the exact input initialization, not the native scatter calculation.
    stop='  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int x=0;x<P;x++)' if suite=='gemm' else '  uint64_t contributions=0;'
    prefix,body=original.split('int main(void) {',1)
    init=body[:body.index(stop)]
    init=re.sub(r'  const size_t count=.*?if\(!ref\)return 2;','',init,flags=re.S)
    if suite=='direct':
        prefix=prefix.replace('#include <stdio.h>','#include "printf.h"').replace('#include <stdlib.h>','')
    prefix=prefix.replace('static int64_t ref[K*C*9];','')
    driver=prefix+'\nextern const float dw_gold[];\nint main(void) {\n'+init+r'''
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)WEIGHT_GRAD(k,c,r,s)=123456;
  unsigned long before,after;
  asm volatile("fence; csrr %0, instret" : "=r"(before) :: "memory");
  dweight();
  asm volatile("fence; csrr %0, instret" : "=r"(after) :: "memory");
  size_t bad=0,checked=0;
  for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {
    size_t i=((k*C+c)*3+r)*3+s;
    float value=WEIGHT_GRAD(k,c,r,s);
    if(value!=dw_gold[i]) {
      if(bad<3) {union{float f;unsigned u;}a={value},e={dw_gold[i]};printf("BAD k=%d c=%d r=%d s=%d got=%x expected=%x\n",k,c,r,s,a.u,e.u);}
      bad++;
    }
    checked++;
  }
  printf("BACKWARD %s checked=%lu bad=%lu instret=%lu datasets=1\n",bad?"FAIL":"PASS",(unsigned long)checked,(unsigned long)bad,after-before);
'''
    if suite=='gemm':driver+='printf("PHASE pack=%lu gemm=%lu combine=%lu tiles=%lu\\n",dw_gemm_profile.pack,dw_gemm_profile.gemm,dw_gemm_profile.combine,dw_gemm_profile.tiles);\n'
    driver+='return bad?1:0;\n}\n'
    (directory/'main.c').write_text(driver)
    (directory/'gold.S').write_text('.section .rodata\n.balign 4\n.global dw_gold\ndw_gold:\n.incbin "'+str(directory/'gold.bin')+'"\n')
    extra=[*defs,'-I'+str(ROOT/'dweights')]
    objects=[*rt,compile_one(directory/'main.c',directory/'main.o',extra),
             compile_one(directory/'gold.S',directory/'gold.o'),
             compile_one(target/'rvv.c',directory/'rvv.o',extra)]
    if suite=='gemm':objects.append(compile_one(ROOT/row['gemm'],directory/'gemm.o'))
    elf=directory/'sample.elf'
    batch.operation([str(spike.CC),*FLAGS,'-o',str(elf),*map(str,objects),'-static','-nostdlib',
                     '-Wl,--gc-sections','-T'+str(spike.ARA/'apps/riscv-tests/benchmarks/common/test.ld')],directory,'link.log')
    checks=[]
    for vlen in vlens:
        log=batch.operation([str(spike.SPIKE),'-m64','--isa=rv64imafcv_zfh',
             f'--varch=vlen:{vlen},elen:64',str(elf)],directory,f'spike_v{vlen}.log',300)
        found=re.search(r'BACKWARD PASS checked=(\d+) bad=0 instret=(\d+)',log)
        assert found and 'SPIKE_TRAP' not in log,log[-1200:]
        checks.append(dict(vlen=vlen,result='PASS',checked=int(found[1]),instret=int(found[2]),
                           phases=re.search(r'PHASE .*',log)[0] if 'PHASE ' in log else None))
        print('SPIKE',suite,row['directory'],vlen,'PASS',flush=True)
    result=dict(complete=True,key=key,suite=suite,row=row,checks=checks,
                native_check='PASS' if suite=='gemm' else 'reference_only; direct host checks retained in rvv_batch_only',
                fpga_run=False,metric='Spike instret/cycle CSR phases, not FPGA cycles')
    result['artifacts']={p.name:batch.sha(p) for p in directory.iterdir() if p.is_file() and p.name!='result.json'}
    batch.save(record,result);return result

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--suite',choices=['direct','gemm','all'],default='all');args=parser.parse_args()
    OUT.mkdir(exist_ok=True);rt=runtime();jobs=[]
    if args.suite in ('all','direct'):
        source=json.loads((ROOT/'dweights/rvv_batch_only/summary.json').read_text())
        choices={('nchw','conv1_2',16,1,3,'sl'),('flat','conv2_2',16,8,1,'ld'),
                 ('nhwc','conv2_2',64,1,1,'ld'),('flat','conv1_2',64,2,3,'sl')}
        for row in source['results']:
            info=row['lowering']
            if (row['layout'],row['layer'],row['shape']['N'],info['lmul'],info['unroll_s'],info['mode']) in choices:
                vlens=[4096] if (row['layout'],row['layer'],row['shape']['N'],info['lmul'])==('flat','conv1_2',64,2) else [256,4096]
                jobs.append(('direct',row,vlens))
    if args.suite in ('all','gemm'):
        source=json.loads((ROOT/'dweights/im2col_gemm/summary.json').read_text())
        choices={('nchw','conv1_2',16,32),('nhwc','conv2_2',16,16),('flat','conv1_2',16,16)}
        for row in source['results']:
            if (row['layout'],row['layer'],row['shape']['N'],row['bits']) in choices:
                jobs.append(('gemm',row,[4096] if row['layout']=='flat' else [256,4096]))
    with concurrent.futures.ThreadPoolExecutor(2) as workers:results=list(workers.map(lambda job:one(job,rt),jobs))
    batch.save(OUT/(args.suite+'_summary.json'),dict(complete=all(r['complete'] for r in results),
          spike_checks=sum(len(r['checks']) for r in results),samples=len(results),results=results,fpga_run=False))
    print('BACKWARD VALIDATION COMPLETE',args.suite,len(results),'samples',flush=True)

if __name__=='__main__':main()
