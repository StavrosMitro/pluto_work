#!/usr/bin/env python3
"""Compile all gather variants; native checks, and optional real Spike samples.

Objects/ELFs are written only to --work-dir. Small reports are kept alongside
the generated sources. Native and Spike use the same complete check driver.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import subprocess
import numpy as np

HERE=Path(__file__).resolve().parent
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()

def oracle(shape,path):
    n,c,k,h,w=[shape[x] for x in ('N','C','K','H','W')]
    nn,cc,yy,xx=np.indices((n,c,h,w))
    bn,kk,by,bx=np.indices((n,k,h,w))
    results=[]
    for seed in (0,1):
        dense=((nn*17+cc*7+yy*5+xx*3+seed*11)%5-2).astype(np.float64)
        dy=((bn*13+kk*3+by*7+bx*11+seed*5)%7-3).astype(np.float64)
        xp=np.pad(dense,((0,0),(0,0),(1,1),(1,1)))
        result=np.empty((k,c,3,3),dtype=np.float32)
        for r in range(3):
            for s in range(3):result[:,:,r,s]=np.einsum('nkhw,nchw->kc',dy,xp[:,:,r:r+h,s:s+w])
        results.append(result)
    np.stack(results).astype('<f4').tofile(path)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--case',type=Path,required=True,help='n32_fp32 directory')
    p.add_argument('--work-dir',type=Path,required=True)
    p.add_argument('--ara-root',type=Path,default=Path.home()/'ara')
    p.add_argument('--jobs',type=int,default=4)
    p.add_argument('--native',action='store_true')
    p.add_argument('--compile',action='store_true')
    p.add_argument('--spike',nargs='*',default=[],help='Exact kernel directory names')
    a=p.parse_args();case=a.case.resolve();work=a.work_dir.resolve();ara=a.ara_root.resolve()
    require_jobs=0<a.jobs<=30
    if not require_jobs:raise ValueError('jobs must be 1..30')
    work.mkdir(parents=True,exist_ok=True)
    manifest=json.loads((case/'unrolls/manifest.json').read_text())
    shape=json.loads((case/'reference/contract.json').read_text())
    expected=work/'expected.bin';oracle(shape,expected)
    assembly=work/'expected.S'
    assembly.write_text('.section .rodata\n.balign 128\n.global expected\nexpected:\n.incbin "'+str(expected)+'"\n')
    driver=HERE/'check_unrolled_driver.c';cc=ara/'install/riscv-llvm/bin/clang'
    base=['--target=riscv64-unknown-elf','-O3','-fno-vectorize','-fno-slp-vectorize',
          '-fno-fast-math','-ffp-contract=off','-mcmodel=medany','-mno-relax']
    modes={'fpga':['-march=rv64imafc_zve64f','-mabi=lp64'],
           'spike':['-march=rv64gcv_zfh','-mabi=lp64d']}
    defs=[f'-D{x}={shape[x]}' for x in ('N','C','K','H','W')]
    common=[str(HERE/'scalar.c'),str(HERE/'offsets_rvv.c')]
    runtime=[ara/'apps/riscv-tests/benchmarks/common'/x for x in ('crt.S.o.spike','syscalls.c.o.spike')]
    runtime += [ara/'apps/common'/x for x in ('util.c.o.spike','printf.c.o.spike','serial.c.o.spike')]
    runtime_hashes={str(x):sha(x) for x in runtime}
    shared_key=dict(driver=sha(driver),scalar=sha(HERE/'scalar.c'),offsets=sha(HERE/'offsets_rvv.c'),
                    expected=sha(expected),compiler=sha(cc),native_flags=['-O2','-fno-fast-math','-ffp-contract=off'])
    def call(cmd,log,timeout=1200):
        with log.open('w') as output:
            subprocess.run(list(map(str,cmd)),stdout=output,stderr=subprocess.STDOUT,timeout=timeout,check=True)
    def check(row):
        folder=case/'unrolls'/row['name'];dst=work/row['name'];dst.mkdir(exist_ok=True)
        if sha(folder/'rvv.c')!=row['rvv_sha256'] or sha(folder/'host.c')!=row['host_sha256']:
            raise ValueError('Changed generated source '+row['name'])
        report=dict(name=row['name'],rvv_sha256=row['rvv_sha256'],host_sha256=row['host_sha256'],
                    shared=shared_key,compiled={},native=False,spike=False)
        if not a.compile and not a.native and row['name'] not in a.spike:
            report['skipped']=True
            return report
        if a.compile:
            for mode,flags in modes.items():
                obj=dst/(mode+'.o')
                call([cc,*base,*flags,'-c',folder/'rvv.c','-o',obj],dst/(mode+'_compile.log'))
                report['compiled'][mode]={'sha256':sha(obj),'flags':base+flags}
        flags=[*defs,'-DENTRY='+row['entry'],'-I'+str(HERE)]
        if a.native:
            native=dst/'native'
            call(['cc','-O2','-fno-fast-math','-ffp-contract=off',*flags,driver,*common,
                  folder/'host.c',assembly,'-o',native],dst/'native_build.log')
            call([native],dst/'native_run.log')
            report['native']=True
        if row['name'] in a.spike:
            elf=dst/'spike.elf'
            call([cc,*base,*modes['spike'],'-fuse-ld=lld',*flags,'-nostartfiles',
                  '-T',ara/'apps/riscv-tests/benchmarks/common/test.ld',*runtime,
                  driver,*common,folder/'rvv.c',assembly,
                  '-L'+str(ara/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm','-o',elf],dst/'spike_build.log')
            call([ara/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',
                  f'--varch=vlen:{row["vlen"]},elen:64',elf],dst/'spike_run.log')
            report['spike']=True;report['spike_elf_sha256']=sha(elf);report['runtime_sha256']=runtime_hashes
        (dst/'result.json').write_text(json.dumps(report,indent=2)+'\n')
        print(row['name'], 'PASS',flush=True)
        return report
    names={r['name'] for r in manifest['variants']}
    if not set(a.spike)<=names:raise ValueError('Unknown Spike sample')
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:results=list(pool.map(check,manifest['variants']))
    summary=dict(layer=shape['layer'],entries=len(results),report_directory=str(work),results=results,
                 two_datasets_full_output=True,fpga_run=False)
    # Keep stage-specific reports so sampled Spike validation cannot overwrite
    # evidence from an earlier all-source compilation/native stage.
    label=('compile' if a.compile else '')+('_native' if a.native else '')+('_spike' if a.spike else '')
    (case/'unrolls'/('validation'+label+'.json')).write_text(json.dumps(summary,indent=2)+'\n')
    print('COMPLETE',shape['layer'],len(results),flush=True)

if __name__=='__main__':main()
