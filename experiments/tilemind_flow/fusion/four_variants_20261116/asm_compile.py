#!/usr/bin/env python3
"""Compile every emitted assembly source on coroni, deduplicating exact bytes."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
import subprocess

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--root',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=16);a=p.parse_args();root=a.root.resolve()
    here=root/'experiments/tilemind_flow/fusion/four_variants_20261116';out=here/'compile_asm';out.mkdir(exist_ok=True)
    rows=[]
    for name in ['ASM_SIMPLE.json','ASM_ALL.json' if (here/'ASM_ALL.json').exists() else 'ASM_PROGRESS.json','ASM_CONTROLS.json']:
        rows+=json.loads((here/name).read_text())
    sources={}
    for row in rows:
        source=root/row['source'];assert sha(source)==row['source_sha256']
        assert not re.search(r'\b(?:__riscv_\w+|f_load|f_store|f_vl|fv|iv|mv)\b|fusion_rvv.h',source.read_text()),source
        sources[row['source_sha256']]=min(row['source'],sources.get(row['source_sha256'],row['source']))
    ara=Path('/home/smitropoulos/ara_alnet');cc=ara/'install/riscv-llvm/bin/clang';dump=cc.parent/'llvm-objdump'
    base=['-mno-relax','--sysroot='+str(ara/'install/riscv-llvm/riscv64-unknown-elf'),
        '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
        '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float',
        '-mcmodel=medany','-O2','-fno-fast-math','-ffp-contract=off','-std=gnu99']
    def one(job):
        digest,source,mode=job;folder=out/digest;folder.mkdir(exist_ok=True)
        flags=['-march=rv64gcv_zfh_zvfh','-mabi=lp64d'] if mode=='spike' else ['-march=rv64imafc_zve64f','-mabi=lp64']
        command=[str(cc)]+flags+base+['-c',str(root/source),'-o',str(folder/(mode+'.o'))]
        check=folder/(mode+'.json')
        if check.exists():
            previous=json.loads(check.read_text())
            if previous['status']=='PASS' and previous['command']==command:return previous
        try:
            r=subprocess.run(command,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,universal_newlines=True,timeout=300)
            (folder/(mode+'.log')).write_text(r.stdout);audit={}
            if r.returncode==0:
                d=subprocess.check_output([str(dump),'-d',str(folder/(mode+'.o'))],universal_newlines=True)
                audit=dict(vector_fma=len(re.findall(r'\bvfmacc\.',d)),relu_max=len(re.findall(r'\bvfmax\.',d)),
                    ordered_reductions=len(re.findall(r'\bvfredosum\.',d)),
                    whole_vector_spills=len(re.findall(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',d)),
                    scalar_stack_access_sites=len(re.findall(r'\b(?:ld|sd|lw|sw|fld|fsd|flw|fsw)\b[^\n]*\(sp\)',d)))
            result=dict(source_sha256=digest,source=source,mode=mode,command=command,
                status='PASS' if r.returncode==0 and audit.get('whole_vector_spills')==0 else 'FAIL',audit=audit,
                binary_sha256=sha(folder/(mode+'.o')) if r.returncode==0 else None,compiler_output=r.stdout)
        except subprocess.TimeoutExpired:result=dict(source_sha256=digest,source=source,mode=mode,command=command,status='TIMEOUT')
        check.write_text(json.dumps(result,indent=2)+'\n');return result
    jobs=[(digest,source,mode) for digest,source in sources.items() for mode in ['spike','fpga']]
    checked=[]
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:
        for i,r in enumerate(pool.map(one,jobs),1):
            checked.append(r)
            if i%100==0:print(i,'/',len(jobs),'compiled',flush=True)
    good={(r['source_sha256'],r['mode']):r['status'] for r in checked}
    report=dict(sources=len(rows),unique_sources=len(sources),object_compilations=len(checked),
        passed=sum(all(good[(r['source_sha256'],mode)]=='PASS' for mode in ['spike','fpga']) for r in rows),
        compiler=str(cc),compiler_sha256=sha(cc),checks=checked,
        numerical_validation='separate representative CHECKS.json; compiling is not numerical validation',fpga_executed=False)
    (out/'CHECKS.json').write_text(json.dumps(report,indent=2)+'\n')
    print(report['passed'],'/',report['sources'],'sources PASS',flush=True)

if __name__=='__main__':main()
