#!/usr/bin/env python3
"""Native full-output checks; execute on coroni, never on the FPGA."""
from pathlib import Path
import argparse, concurrent.futures, hashlib, importlib.util, json, re, subprocess

ROOT=Path(__file__).resolve().parents[3]
HERE=Path(__file__).resolve().parent


def load(name, path):
    spec=importlib.util.spec_from_file_location(name, path)
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    return module


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out-dir', required=True, type=Path)
    p.add_argument('--jobs', type=int, default=12)
    a=p.parse_args();assert 1<=a.jobs<=30;a.out_dir.mkdir(parents=True,exist_ok=True)
    relu=load('relu_check',HERE.parent/'minivggnet_forward_relu_20261115/check.py')
    bn=load('bn_check',HERE.parent/'minivggnet_forward_relu_bn_20261115/check.py')
    tasks=[(c,'out.c','vector') for c in json.loads((HERE/'cases.json').read_text())]
    tasks += [(dict(c,kind='relu_bn'), name, 'natural_nhwc')
              for c in json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_nhwc.json').read_text())
              for name in ['input.c','out.c']]
    tasks += [(dict(c,kind='relu_bn'), name, 'staged_bn')
              for c in json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())
              for name in ['input.c','out.c']]
    tasks += [(c,'out.c','staged_vector') for c in json.loads((HERE/'cases_staged_vector.json').read_text())]
    def check(task):
        c, name, stage=task;src=ROOT/c['directory']/name
        d=a.out_dir/('_'.join([c['layer'],c['layout'],c['kind'],stage,name]));d.mkdir(exist_ok=True)
        driver=d/'check.c'
        driver.write_text((bn if c['kind']=='relu_bn' else relu).harness(c,str(src)))
        cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',
             '-fno-unroll-loops','-Wno-unknown-pragmas',str(driver),'-lm','-o',str(d/'check')]
        r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=90)
        (d/'build.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
        r=subprocess.run([str((d/'check').resolve())],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=300)
        (d/'result.log').write_text(r.stdout);assert r.returncode==0,(src,r.stdout)
        assert len(re.findall(r'^FUSION_CHECK data=\d outputs=\d+ bad=0 ',r.stdout,re.M))==3,r.stdout
        if c['kind']=='relu_bn':
            assert len(re.findall(r'^BN_CHECK data=\d outputs=\d+ bad=0$',r.stdout,re.M))==3,r.stdout
        row=dict(layer=c['layer'],layout=c['layout'],kind=c['kind'],stage=stage,
                 source=str(src.relative_to(ROOT)),source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),
                 datasets=3,validation='PASS',result=r.stdout,command=cmd)
        (d/'CHECK.json').write_text(json.dumps(row,indent=2)+'\n')
        print('PASS',c['layer'],c['layout'],c['kind'],stage,name,flush=True)
        return row
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as ex: rows=list(ex.map(check,tasks))
    (a.out_dir/'CHECKS.json').write_text(json.dumps(dict(checks=rows,passed=len(rows),fpga_executed=False,rvv_generated=False),indent=2)+'\n')


if __name__=='__main__':main()
