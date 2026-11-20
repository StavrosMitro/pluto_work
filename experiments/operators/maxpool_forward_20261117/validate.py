#!/usr/bin/env python3
"""Bitwise full-batch values/argmax checks of real scalar Pluto outputs."""
import hashlib
import json
from pathlib import Path
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]

DRIVER = r'''
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
_Static_assert(sizeof(int)==4 && sizeof(float)==4, "32-bit indices and FP32 required");
void REFERENCE(const float *, float *, int32_t *, int, int, int, int, int);
void CANDIDATE(const float *, float *, int *);
static uint32_t bits(float x) { uint32_t u; memcpy(&u,&x,4); return u; }
static float from_bits(uint32_t u) { float x; memcpy(&x,&u,4); return x; }
static size_t input_pos(int n,int c,int y,int x) {
    return INPUT_NHWC ? (((size_t)n*H+y)*H+x)*C+c
                      : (((size_t)n*C+c)*H+y)*H+x;
}
static size_t output_pos(int n,int c,int y,int x) {
    return OUTPUT_NHWC ? (((size_t)n*OH+y)*OH+x)*C+c
                       : (((size_t)n*C+c)*OH+y)*OH+x;
}
static float value(int data,size_t window,int k) {
    if(data==0) return (float)((int)((window*19+k*37)%257)-128)*0.125f;
    if(data==1) return -3.0f;
    if(data==2) return (float)k-100.0f;
    if(data==3) return k==(int)(window%4)?9.0f:-9.0f;
    if(data==4) return from_bits((window+k)%2?0x80000000u:0u);
    if(data==5) {
        static const uint32_t v[]={0x7fc12345u,0x3f800000u,0x7f800000u,
                                  0xff800000u,0x7fc54321u,0xbf800000u};
        return from_bits(v[(window+k)%6]);
    }
    if(data==6) return -2000000.0f-(float)((window+k*13)%128);
    return k==1 || k==2 ? 7.0f : -1.0f;
}
static void guard_fill(uint32_t *p,size_t words) {
    for(size_t i=0;i<words+32;i++)p[i]=0xa55a1234u;
}
static int guard_bad(const uint32_t *p,size_t words) {
    int bad=0;
    for(size_t i=0;i<16;i++)bad+=p[i]!=0xa55a1234u;
    for(size_t i=words+16;i<words+32;i++)bad+=p[i]!=0xa55a1234u;
    return bad;
}
int main(void) {
    const size_t ni=(size_t)32*C*H*H, no=(size_t)32*C*OH*OH;
    uint32_t *raw_i=malloc((ni+32)*4), *raw_y=malloc((no+32)*4), *raw_idx=malloc((no+32)*4);
    float *reference=malloc(no*4); int32_t *reference_idx=malloc(no*4);
    if(!raw_i||!raw_y||!raw_idx||!reference||!reference_idx)return 2;
    float *input=(float *)(raw_i+16), *output=(float *)(raw_y+16);
    int *indices=(int *)(raw_idx+16);
    int failed=0;
    for(int data=0;data<8;data++) {
        guard_fill(raw_i,ni);guard_fill(raw_y,no);guard_fill(raw_idx,no);
        for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++) {
            size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
            for(int k=0;k<4;k++) input[input_pos(n,c,2*y+k/2,2*x+k%2)]=value(data,w,k);
        }
        REFERENCE(input,reference,reference_idx,C,H,H,OH,OH);
        CANDIDATE(input,output,indices);
        int bad=guard_bad(raw_i,ni)+guard_bad(raw_y,no)+guard_bad(raw_idx,no);
        for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++) {
            size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
            size_t pos=output_pos(n,c,y,x);
            float want=value(data,w,0);int arg=0;
            for(int k=1;k<4;k++) {
                float cur=value(data,w,k);
                if(cur>want){want=cur;arg=k;}
            }
            bad+=bits(reference[pos])!=bits(want) || reference_idx[pos]!=arg;
            bad+=bits(output[pos])!=bits(want) || indices[pos]!=arg;
            for(int k=0;k<4;k++)
                bad+=bits(input[input_pos(n,c,2*y+k/2,2*x+k%2)])!=bits(value(data,w,k));
        }
        printf("CHECK dataset=%d windows=%zu bad=%d\n",data,no,bad);
        failed+=bad;
    }
    free(raw_i);free(raw_y);free(raw_idx);free(reference);free(reference_idx);
    return failed!=0;
}
'''


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    rows = json.loads((HERE / 'CASES.json').read_text())
    results = []
    for row in rows:
        root = HERE / row['layer'] / row['layout']
        sources = {
            'input': ROOT / row['source'],
            'reordered': root / 'flow/probe/scheduled.c',
            'tiled': root / 'flow/pluto/out.c',
        }
        for stage, source in sources.items():
            folder = root / 'validation' / stage
            folder.mkdir(parents=True, exist_ok=False)
            reference = 'mp_op_forward_' + row['layout'].lower() + '_batch32'
            text = DRIVER.replace('REFERENCE', reference).replace('CANDIDATE', row['function'])
            (folder / 'check.c').write_text(text)
            command = ['gcc', '-std=c11', '-O2', '-fno-fast-math', '-ffp-contract=off',
                       '-fno-tree-vectorize', '-Wno-unknown-pragmas',
                       '-Werror=implicit-function-declaration', '-Werror=implicit-int',
                       '-DC=' + str(row['channels']), '-DH=' + str(row['height']),
                       '-DOH=' + str(row['height']//2),
                       '-DINPUT_NHWC=' + str(int(row['layout']=='NHWC')),
                       '-DOUTPUT_NHWC=' + str(int(row['layout']!='NCHW')),
                       str(folder/'check.c'), str(ROOT/row['scalar_reference']), str(source),
                       '-o', str(folder/'check'), '-lm']
            with (folder / 'build.log').open('w') as log:
                built = subprocess.run(command, stdout=log, stderr=subprocess.STDOUT, timeout=45)
            if built.returncode:
                raise RuntimeError((folder / 'build.log').read_text())
            result = subprocess.run([str(folder/'check')], capture_output=True, text=True, timeout=45)
            (folder / 'check.log').write_text(result.stdout+result.stderr)
            record = dict(layer=row['layer'], layout=row['layout'], stage=stage,
                          source=str(source.relative_to(ROOT)), source_sha256=digest(source),
                          reference_sha256=digest(ROOT/row['scalar_reference']),
                          datasets=8, windows_per_dataset=row['output_elements'],
                          bitwise_values=True, exact_indices=True,
                          guards_checked=True, input_unchanged_checked=True,
                          status='PASS' if result.returncode==0 and
                          result.stdout.count('bad=0\n')==8 else 'FAIL')
            (folder / 'CHECK.json').write_text(json.dumps(record,indent=2)+'\n')
            results.append(record)
            print(row['layer'], row['layout'], stage, record['status'], flush=True)
    report = dict(passed=sum(r['status']=='PASS' for r in results), total=len(results),
                  rvv_generated=False, fpga_executed=False, checks=results)
    (HERE / 'CHECKS.json').write_text(json.dumps(report,indent=2)+'\n')
    assert report['passed']==report['total']==18


if __name__ == '__main__':
    main()
