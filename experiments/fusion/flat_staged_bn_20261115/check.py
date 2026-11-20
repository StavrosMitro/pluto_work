#!/usr/bin/env python3
"""Validate all FLAT stream outputs, dense compaction and valid-pixel BN."""
from pathlib import Path
import argparse, concurrent.futures, hashlib, importlib.util, json, re, subprocess
ROOT=Path(__file__).resolve().parents[3];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('flat_reference',HERE.parent/'minivggnet_forward_relu_20261115/check.py')
old=importlib.util.module_from_spec(spec);spec.loader.exec_module(old)


def harness(c,src):
    h=c['height'];k=c['outputs'];nstat=32*h*h;is_bn=c['stage']!='01_compaction';has_d=c['stage']!='03_bn_direct'
    text=old.harness(c,str(src))
    init='for(size_t q=0;q<sizeof(D)/sizeof(float);q++)((float*)D)[q]=7654321.0f;\n' if has_d else ''
    if is_bn:
        init+=f'''for(int k=0;k<{k};k++) {{
 bn_mean[k]=999;bn_var[k]=888;
 bn_gamma[k]=(float)(k%7-3)*0.125f;bn_beta[k]=(float)(k%11-5)*0.25f;
 bn_running_mean[k]=(float)(k%13-6)*0.25f;
 bn_running_var[k]=0.5f+(float)k/32.0f;
}}
for(size_t q=0;q<sizeof(Y)/sizeof(float);q++){{((float*)Y)[q]=7654321.0f;((float*)Xnorm)[q]=7654321.0f;}}
'''
    text=text.replace('forward_relu();',init+c['function']+'();')
    extra=f'''size_t compact_bad=0;
for(int n=0;n<32;n++)for(int k=0;k<{k};k++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++)
 compact_bad+=bits(D[n][k][y][x])!=bits(R[n][k][y*{h+2}+x]);
printf("COMPACT_CHECK data=%d outputs={32*k*h*h} bad=%lu\\n",d,(unsigned long)compact_bad);
if(compact_bad)return 2;
''' if has_d else ''
    if is_bn:
        extra+=f'''size_t bn_bad=0,guard_sensitive=0;
for(int k=0;k<{k};k++) {{
 float mean=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++)mean+=R[n][k][y*{h+2}+x];
 mean*=1.0f/{nstat};
 float var=0.0f;
 for(int n=0;n<32;n++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++) {{
  float diff=R[n][k][y*{h+2}+x]-mean;var+=diff*diff;
 }}
 var*=1.0f/{nstat};
 float rm=(1.0f-0.1f)*((float)(k%13-6)*0.25f)+0.1f*mean;
 float rv=(1.0f-0.1f)*(0.5f+(float)k/32.0f)+0.1f*(var*((float){nstat}/((float){nstat}-1.0f)));
 bn_bad+=bits(bn_mean[k])!=bits(mean)||bits(bn_var[k])!=bits(var)||bits(bn_running_mean[k])!=bits(rm)||bits(bn_running_var[k])!=bits(rv);
 float inv=1.0f/sqrtf(var+0.00001);
 for(int n=0;n<32;n++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++) {{
  float xn=(R[n][k][y*{h+2}+x]-mean)*inv;
  float expected_y=bn_gamma[k]*xn+bn_beta[k];
  bn_bad+=bits(Xnorm[n][k][y][x])!=bits(xn)||bits(Y[n][k][y][x])!=bits(expected_y);
 }}
 float wrong=0.0f;
 for(int n=0;n<32;n++)for(int t=0;t<{h*(h+2)};t++)wrong+=R[n][k][t];
 wrong*=1.0f/{32*h*(h+2)};
 guard_sensitive+=bits(wrong)!=bits(mean);
}}
printf("BN_CHECK data=%d outputs={32*k*h*h} bad=%lu guard_sensitive=%lu\\n",d,(unsigned long)bn_bad,(unsigned long)guard_sensitive);
if(bn_bad || ((d==0||d==1)&&!guard_sensitive))return 3;
'''
    token='if(bad||((d==0||d==2)&&(!positive||!negative||!zero)))return 1;\n'
    assert token in text
    return text.replace(token,token+extra)


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=12);p.add_argument('--direct',action='store_true')
    p.add_argument('--cases',type=Path)
    p.add_argument('--sources',nargs='+',choices=['input.c','out.c','vectorization/out.c'],
                   default=['input.c','out.c','vectorization/out.c'])
    a=p.parse_args();assert 1<=a.jobs<=30
    a.out_dir.mkdir(parents=True,exist_ok=True)
    cases=json.loads((a.cases or HERE/('cases_direct.json' if a.direct else 'cases.json')).read_text())
    def check(task):
        c,name=task;src=ROOT/c['directory']/name
        out=a.out_dir/('_'.join([c['layer'],c.get('policy',c['stage']),name.replace('/','_')]))
        out.mkdir(exist_ok=True);driver=out/'check.c';driver.write_text(harness(c,src))
        cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',
             '-fno-unroll-loops','-fsanitize=bounds','-fno-sanitize-recover=bounds',
             '-Wno-unknown-pragmas',str(driver),'-lm','-o',str(out/'check')]
        r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=90)
        (out/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
        r=subprocess.run([str((out/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=300)
        (out/'result.log').write_text(r.stdout)
        if r.returncode==0 and c['stage']!='03_bn_direct':
            assert len(re.findall(r'^COMPACT_CHECK data=\d outputs=\d+ bad=0$',r.stdout,re.M))==3,r.stdout
        if c['stage']!='01_compaction' and r.returncode==0:
            assert len(re.findall(r'^BN_CHECK data=\d outputs=\d+ bad=0 guard_sensitive=\d+$',r.stdout,re.M))==3,r.stdout
        row=dict(layer=c['layer'],stage=c['stage'],policy=c.get('policy'),source=str(src.relative_to(ROOT)),
                 source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),datasets=3,
                 validation='PASS' if r.returncode==0 else 'FAIL',exit_code=r.returncode,
                 bounds_sanitizer=True,result=r.stdout,command=cmd)
        (out/'CHECK.json').write_text(json.dumps(row,indent=2)+'\n')
        print(row['validation'],c['layer'],c.get('policy',c['stage']),name,flush=True);return row
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        rows=list(ex.map(check,[(c,name) for c in cases for name in a.sources
                                if (ROOT/c['directory']/name).exists()]))
    (a.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,passed=sum(r['validation']=='PASS' for r in rows),
                                                       total=len(rows),fpga_executed=False,rvv_generated=False),indent=2)+'\n')


if __name__=='__main__':main()
