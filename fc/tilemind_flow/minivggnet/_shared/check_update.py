#!/usr/bin/env python3
"""Native, full-output checks of FC1 scalar update and fused dWeights/update.

Compile reference input, retained probe and all final scalar variants against an
independent scalar sgd_step oracle. No RVV generation, FPGA access or timing.
"""
import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import subprocess


DRIVER = r'''
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define IN 4096
#define OUT 512
#define B 32
extern float weights[IN][OUT], velocity[IN][OUT], d_weights[IN][OUT];
extern float learning_rate;
#if FUSED
extern float input[B][IN], d_output[B][OUT];
extern void fc1_dweights_update_kernel(void);
#else
extern void fc1_update_kernel(void);
#endif
static float rw[IN][OUT], rv[IN][OUT], rg[IN][OUT];
static float xval(int n,int k,int dataset,int step) {
 return (float)((n*13+k*7+dataset*3+step*11)%23-11)*0.125f;
}
static float dyval(int n,int i,int dataset,int step) {
 return (float)((n*5+i*11+dataset*7+step*3)%19-9)*0.25f;
}
static int same(float a,float b) {return memcmp(&a,&b,sizeof(float))==0;}
int main(void) {
 const float rates[4]={0.01f,0.25f,0.0f,0.001f};
 unsigned long long checked=0, lo=0, hi=0, unclipped=0;
 for(int dataset=0;dataset<4;dataset++) {
  learning_rate=rates[dataset];
  for(int k=0;k<IN;k++) for(int i=0;i<OUT;i++) {
   weights[k][i]=rw[k][i]=(float)((k*3+i*7+dataset)%41-20)*0.125f;
   velocity[k][i]=rv[k][i]=(float)((k*11+i*5+dataset*13)%49-24)*0.125f;
  }
  for(int step=0;step<2;step++) {
#if FUSED
   for(int n=0;n<B;n++) {
    for(int k=0;k<IN;k++) input[n][k]=xval(n,k,dataset,step);
    for(int i=0;i<OUT;i++) d_output[n][i]=dyval(n,i,dataset,step);
   }
#endif
   for(int k=0;k<IN;k++) for(int i=0;i<OUT;i++) {
#if FUSED
    d_weights[k][i]=0.0f;
    float g=0.0f;
    for(int n=0;n<B;n++) g+=dyval(n,i,dataset,step)*xval(n,k,dataset,step);
    rg[k][i]=g;
#else
    d_weights[k][i]=rg[k][i]=(float)((k*17+i*3+dataset*5+step*7)%61-30)*0.5f;
#endif
    float vi=0.9f*rv[k][i]-learning_rate*(rg[k][i]+5e-4f*rw[k][i]);
    if(vi>1.0f) {vi=1.0f;hi++;}
    else if(vi< -1.0f) {vi=-1.0f;lo++;}
    else unclipped++;
    rv[k][i]=vi;
    rw[k][i]+=vi;
   }
#if FUSED
   fc1_dweights_update_kernel();
#else
   fc1_update_kernel();
#endif
   for(int k=0;k<IN;k++) for(int i=0;i<OUT;i++) {
    if(!same(weights[k][i],rw[k][i]) || !same(velocity[k][i],rv[k][i]) ||
       !same(d_weights[k][i],rg[k][i])) {
     printf("FAIL dataset=%d step=%d k=%d i=%d W=%a/%a V=%a/%a G=%a/%a\n",
       dataset,step,k,i,weights[k][i],rw[k][i],velocity[k][i],rv[k][i],d_weights[k][i],rg[k][i]);
     return 1;
    }
    checked+=3;
   }
  }
 }
 if(!lo || !hi || !unclipped) return 2;
 printf("PASS datasets=4 steps=2 checked=%llu clip_lo=%llu clip_hi=%llu unclipped=%llu\n",
   checked,lo,hi,unclipped);
 return 0;
}
'''


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, required=True, help='FC1 layer directory')
    ap.add_argument('--out-dir', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=8)
    args = ap.parse_args()
    assert 1 <= args.jobs <= 30
    args.out_dir.mkdir(parents=True, exist_ok=True)
    driver = args.out_dir/'driver.c'
    driver.write_text(DRIVER)
    flags = ['-O2', '-fno-fast-math', '-ffp-contract=off', '-fno-tree-vectorize',
             '-Wno-unknown-pragmas']
    tasks = []
    for op in ('update', 'dweights_update'):
        d = args.source/op
        paths = [d/'input.c', d/'flow/probe/scheduled.c',
                 d/'flow/probe/normalized_input.c'] + sorted((d/'flow/scalar').glob('*/out.c'))
        assert len(paths) >= 4, (op, 'incomplete flow')
        tasks += [(op, n, path) for n, path in enumerate(paths)]

    def check(task):
        op, n, path = task
        dest = args.out_dir/(op+'_'+str(n))
        command = ['gcc', *flags, '-DFUSED='+str(int(op=='dweights_update')),
                   str(path), str(driver), '-o', str(dest)]
        build = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               text=True, timeout=90)
        (dest.with_suffix('.build.log')).write_text(build.stdout)
        assert build.returncode == 0, (path, build.stdout)
        result = subprocess.run([str(dest.resolve())], stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, text=True, timeout=180)
        (dest.with_suffix('.log')).write_text(result.stdout)
        assert result.returncode == 0 and result.stdout.startswith('PASS '), (path, result.stdout)
        row = dict(operation=op, source=str(path), sha256=hashlib.sha256(path.read_bytes()).hexdigest(),
                   validation='PASS', datasets=4, steps_per_dataset=2,
                   command=command, output=result.stdout.strip())
        print(op, str(path), result.stdout.strip(), flush=True)
        return row

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        rows = list(pool.map(check, tasks))
    report = dict(checks=rows, passed=len(rows), flags=flags, comparison='bitwise FP32',
                  fpga_executed=False, rvv_generated=False,
                  compiler=subprocess.check_output(['gcc','--version'],text=True).splitlines()[0])
    (args.out_dir/'CHECKS.json').write_text(json.dumps(report,indent=2)+'\n')


if __name__ == '__main__':
    main()
