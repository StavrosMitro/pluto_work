#!/usr/bin/env python3
"""Execute exact handwritten backward RVV objects against scatter/scalar oracles."""
from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import shutil
import subprocess

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
FORWARD=HERE.parent/'maxpool_forward_20261117'
spec=importlib.util.spec_from_file_location('forward_compile_support',FORWARD/'rvv_check.py')
support=importlib.util.module_from_spec(spec)
import sys
sys.path.insert(0,str(FORWARD));spec.loader.exec_module(support)
CC=support.CC;SPIKE=support.SPIKE;OUT=HERE/'rvv_checks_hoisted'

def call(cmd,log):
    with log.open('w') as f:subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=180)

def main():
    OUT.mkdir(exist_ok=False);jobs=[];builds=[]
    for row in json.loads((HERE/'CASES.json').read_text()):
        folder=OUT/(row['layer']+'_'+row['layout']);folder.mkdir()
        cell=(ROOT/row['source']).parent.parent;source=cell/'generated'/'simple.c'
        if not source.exists():source=cell/'rvv'/'simple.c'
        reference=ROOT/row['scalar_reference'];fn=row['function']
        shutil.copyfile(source,folder/'simple.c');shutil.copyfile(reference,folder/'scalar.c')
        driver=(HERE/'driver.c').read_text().replace('REFERENCE',fn+'_reference').replace('CANDIDATE',fn)
        (folder/'driver.c').write_text(driver)
        defines=[f'-DNO={row["input_elements"]}',f'-DNI={row["output_elements"]}',
                 f'-DC={row["channels"]}',f'-DH={row["height"]}',f'-DOH={row["height"]//2}',
                 f'-DSOURCE_NHWC={int(row["layout"]!="NCHW")}',f'-DDEST_NHWC={int(row["layout"]=="NHWC")}']
        for mode in ('spike','fpga'):
            flags=support.flags(mode)
            call([CC,*flags,'-c',folder/'simple.c','-o',folder/(mode+'.o')],folder/(mode+'_build.log'))
            call([CC,*flags,'-S',folder/'simple.c','-o',folder/(mode+'.s')],folder/(mode+'_asm.log'))
            assembly=(folder/(mode+'.s')).read_text();inside=False;outside=[]
            for line in assembly.splitlines():
                if '#APP' in line:inside=True
                elif '#NO_APP' in line:inside=False
                elif not inside and re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+',line):outside.append(line)
            assert not outside,outside
            assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',assembly)
            call([CC,*flags,'-D'+fn+'='+fn+'_reference','-c',folder/'scalar.c','-o',folder/('ref_'+mode+'.o')],folder/('ref_'+mode+'.log'))
            runtime=FORWARD/('rvv_checks_all_layouts/runtime_'+mode)
            call([CC,*flags,*defines,'-fuse-ld=lld',runtime/'crt.o',runtime/'syscalls.o',
                  folder/'driver.c',folder/(mode+'.o'),folder/('ref_'+mode+'.o'),
                  '-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-T'+str(runtime/'test.ld'),
                  '-o',folder/(mode+'.elf')],folder/(mode+'_link.log'))
            builds.append(dict(layer=row['layer'],layout=row['layout'],mode=mode,
                source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),outside_inline_asm=outside,status='PASS'))
            for vlen in (128,512,1024,2048,4096):jobs.append((folder,mode,vlen))
    (OUT/'BUILDS.json').write_text(json.dumps(builds,indent=2)+'\n')
    def run(job):
        folder,mode,vlen=job;log=folder/(mode+'_v'+str(vlen)+'.log')
        call([SPIKE,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(vlen)+',elen:64',folder/(mode+'.elf')],log)
        text=log.read_text();passed=text.count('bad=0\n')==8 and 'BACKWARD PASS' in text
        r=dict(case=folder.name,abi='lp64d' if mode=='spike' else 'lp64',vlen=vlen,status='PASS' if passed else 'FAIL')
        print(r,flush=True);return r
    results=[]
    with ThreadPoolExecutor(max_workers=4) as pool:
        for f in as_completed([pool.submit(run,j) for j in jobs]):
            results.append(f.result());(OUT/'CHECKS.json').write_text(json.dumps(dict(total=60,completed=len(results),passed=sum(r['status']=='PASS' for r in results),checks=results),indent=2)+'\n')
    assert len(results)==60 and all(r['status']=='PASS' for r in results)

if __name__=='__main__':main()
