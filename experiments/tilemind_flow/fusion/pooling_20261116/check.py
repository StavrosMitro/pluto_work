#!/usr/bin/env python3
"""Full forward/BN oracle plus independent pool-value/argmax validation."""
from pathlib import Path
import argparse
import concurrent.futures
import hashlib
import importlib.util
import json
import re
import subprocess

ROOT=Path(__file__).resolve().parents[4]
HERE=Path(__file__).resolve().parent


def module(name,path):
    spec=importlib.util.spec_from_file_location(name,path)
    result=importlib.util.module_from_spec(spec);spec.loader.exec_module(result)
    return result


def harness(case,src):
    flat=case['layout']=='FLAT'
    checker=module('base_checker',HERE.parent/('flat_staged_bn_20261115/check.py' if flat
                                           else 'minivggnet_forward_relu_bn_20261115/check.py'))
    code=checker.harness(case,str(src))
    code=code.replace('forward_relu_bn();','forward_relu_bn_pool();')
    initialization='''for(size_t q=0;q<sizeof(P)/sizeof(float);q++) {
 ((float*)P)[q]=1234567.0f;((int*)PoolIdx)[q]=-99;
}
forward_relu_bn_pool();'''
    code=code.replace('forward_relu_bn_pool();',initialization)
    p='P[n][py][px][k]' if case['layout']=='NHWC' else 'P[n][k][py][px]'
    idx=p.replace('P[','PoolIdx[')
    y='Y[n][2*py+dy][2*px+dx][k]' if case['layout']=='NHWC' else 'Y[n][k][2*py+dy][2*px+dx]'
    # BN oracle has already validated EVERY Y value, not only pooled maxima.
    oracle=f'''size_t pool_bad=0,pool_checked=0,tie_windows=0;
for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int py=0;py<8;py++)for(int px=0;px<8;px++) {{
 float best=-INFINITY;int winner=-1,matches=0;
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++) {{
  float value={y};
  if(value>best){{best=value;winner=dy*2+dx;}}
 }}
 for(int dx=0;dx<2;dx++)for(int dy=0;dy<2;dy++)matches+=({y}==best);
 tie_windows+=matches>1;
 pool_bad+=bits({p})!=bits(best)||{idx}!=winner;
 pool_checked++;
}}
printf("POOL_CHECK data=%d outputs=%lu bad=%lu ties=%lu\\n",d,(unsigned long)pool_checked,(unsigned long)pool_bad,(unsigned long)tie_windows);
if(pool_bad||!tie_windows)return 4;
'''
    token=('if(bn_bad || ((d==0||d==1)&&!guard_sensitive))return 3;\n' if flat
           else 'if(bn_bad)return 2;\n')
    assert token in code
    return code.replace(token,token+oracle)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--sources',nargs='+',choices=['input.c','out.c'],default=['input.c','out.c'])
    p.add_argument('--jobs',type=int,default=3)
    p.add_argument('--cases',type=Path,default=HERE/'cases.json')
    p.add_argument('--layouts',nargs='+',choices=['NCHW','FLAT','NHWC'],default=['NCHW','FLAT','NHWC'])
    a=p.parse_args();assert 1<=a.jobs<=30;a.out_dir.mkdir(parents=True,exist_ok=True)
    cases=json.loads(a.cases.read_text())

    def check(task):
        case,name=task;src=ROOT/case['directory']/name
        out=a.out_dir/(case['layout']+'_'+name.replace('.c',''));out.mkdir(exist_ok=True)
        driver=out/'check.c';driver.write_text(harness(case,src))
        cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',
             '-fno-unroll-loops','-fsanitize=bounds','-fno-sanitize-recover=bounds',
             '-Wno-unknown-pragmas',str(driver),'-lm','-o',str(out/'check')]
        r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=90)
        (out/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
        r=subprocess.run([str((out/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=300)
        (out/'result.log').write_text(r.stdout)
        passed=r.returncode==0
        for pattern in [r'^FUSION_CHECK data=\d outputs=\d+ bad=0 ',
                        r'^BN_CHECK data=\d outputs=\d+ bad=0',
                        r'^POOL_CHECK data=\d outputs=131072 bad=0 ties=\d+$']:
            passed &= len(re.findall(pattern,r.stdout,re.M))==3
        row=dict(layout=case['layout'],source=str(src.relative_to(ROOT)),
                 source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),
                 status='PASS' if passed else 'FAIL',datasets=3,bounds_sanitizer=True,
                 comparison='bitwise all O/R/Xnorm/Y/BN statistics; pooled values and exact argmax including ties',
                 exit_code=r.returncode,result=r.stdout,command=cmd)
        (out/'CHECK.json').write_text(json.dumps(row,indent=2)+'\n')
        print(case['layout'],name,row['status'],flush=True);return row

    tasks=[(c,s) for c in cases if c['layout'] in a.layouts for s in a.sources if (ROOT/c['directory']/s).exists()]
    assert tasks
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        rows=list(pool.map(check,tasks))
    (a.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,total=len(rows),
        passed=sum(r['status']=='PASS' for r in rows),fpga_executed=False,rvv_generated=False),indent=2)+'\n')


if __name__=='__main__':main()
