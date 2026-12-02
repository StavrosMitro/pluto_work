#!/usr/bin/env python3
"""Check experiment intermediates against existing forward/BN references."""
from pathlib import Path
import argparse,concurrent.futures,hashlib,importlib.util,json,re,subprocess
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent


def module(name,path):
    spec=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m);return m


def main():
    p=argparse.ArgumentParser();p.add_argument('--out-dir',type=Path,required=True);a=p.parse_args();a.out_dir.mkdir(parents=True,exist_ok=True)
    fwd=module('fwd',HERE.parent/'minivggnet_forward_relu_20261115/check.py')
    bn=module('bn',HERE.parent/'minivggnet_forward_relu_bn_20261115/check.py')
    case=json.loads((HERE/'cases_bn.json').read_text())[0]
    tasks=[('normalized',HERE/'input.c',False),('tiled',HERE/'flow_declared_axis/pluto/out.c',False),
           ('bn_input',HERE/'post_bn/input.c',True),('bn_output',HERE/'post_bn/out.c',True)]
    def check(task):
        label,src,is_bn=task;out=a.out_dir/label;out.mkdir(exist_ok=True)
        driver=out/'check.c';driver.write_text((bn if is_bn else fwd).harness(case,str(src)))
        cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fno-unroll-loops',
             '-fsanitize=bounds','-fno-sanitize-recover=bounds','-Wno-unknown-pragmas',str(driver),'-lm','-o',str(out/'check')]
        r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=90)
        (out/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
        r=subprocess.run([str((out/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=300)
        (out/'result.log').write_text(r.stdout)
        if r.returncode==0:
            assert len(re.findall(r'^FUSION_CHECK data=\d outputs=\d+ bad=0 ',r.stdout,re.M))==3
            if is_bn:assert len(re.findall(r'^BN_CHECK data=\d outputs=\d+ bad=0$',r.stdout,re.M))==3
        row=dict(stage=label,source=str(src.relative_to(ROOT)),source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),
                 status='PASS' if r.returncode==0 else 'FAIL',datasets=3,bounds_sanitizer=True,exit_code=r.returncode,result=r.stdout,command=cmd)
        (out/'CHECK.json').write_text(json.dumps(row,indent=2)+'\n');print(label,row['status'],flush=True);return row
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as ex:rows=list(ex.map(check,[t for t in tasks if t[1].exists()]))
    (a.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,total=len(rows),passed=sum(r['status']=='PASS' for r in rows),fpga_executed=False),indent=2)+'\n')


if __name__=='__main__':main()
