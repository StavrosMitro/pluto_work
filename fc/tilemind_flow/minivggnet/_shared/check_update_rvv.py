#!/usr/bin/env python3
"""Compile simple FC1 update for both ABIs and check all eligible Spike profiles.

Large objects, expected bytes and ELF stay on coroni. No FPGA build/run path.
"""
import argparse
import json
import os
import re
from pathlib import Path
import subprocess
from check_tilemind import ROOT, HERE, sha, save, call, parallel, flags, runtime


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out-dir', type=Path, required=True)
    ap.add_argument('--ara-root', type=Path, required=True)
    ap.add_argument('--fpga-runtime', type=Path, default=ROOT/'tools/fpga/runtime')
    ap.add_argument('--spike-runtime', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=15)
    args = ap.parse_args()
    assert 1 <= args.jobs <= 30
    for key in ('out_dir','ara_root','fpga_runtime','spike_runtime'):
        setattr(args,key,getattr(args,key).resolve())
    args.llvm=args.ara_root/'install/riscv-llvm/bin'; args.cc=args.llvm/'clang'
    os.environ['PATH']=str(args.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
    args.out_dir.mkdir(parents=True,exist_ok=True)
    source_root=ROOT/'fc/tilemind_flow/minivggnet/history/fc1/update/rvv'
    plan=json.loads((source_root/'run_plan.json').read_text())
    sources={name:source_root/row['source'] for name,row in plan['policies'].items()}
    driver=HERE/'update_rvv_check_driver.c'
    ref=args.out_dir/'expected'; ref.mkdir(exist_ok=True)
    call(['gcc','-O2','-fno-fast-math','-ffp-contract=off','-DUPDATE_REFERENCE=1',driver,'-lm','-o',ref/'reference'],ref/'build.log')
    with (ref/'expected.bin').open('wb') as output:
        subprocess.run([str(ref/'reference')],stdout=output,check=True,timeout=180)
    assert (ref/'expected.bin').stat().st_size==2*2*2*4096*512*4
    assembly=ref/'expected.S'
    assembly.write_text('.section .rodata\n.balign 128\n.global expected\nexpected:\n.incbin "'+str(ref/'expected.bin')+'"\n')
    opts=flags(args,True)
    call([args.cc,*opts,'-c',assembly,'-o',ref/'expected.o'],ref/'assembly.log')
    call([args.cc,*opts,'-c',driver,'-o',ref/'driver.o'],ref/'driver.log')

    def build(task):
        mode,policy,lmul=task
        source=sources[policy]
        d=args.out_dir/mode/policy; d.mkdir(parents=True,exist_ok=True)
        obj=d/('m%d.o'%lmul); options=flags(args,mode=='spike')
        call([args.cc,*options,'-DFC_UPDATE_LMUL=%d'%lmul,'-c',source,'-o',obj],obj.with_suffix('.log'))
        row=dict(mode=mode,policy=policy,lmul=lmul,source_sha256=sha(source),
                 common_sha256=sha(source_root/'common.h'),object_sha256=sha(obj),flags=options)
        if mode=='fpga':
            asm=d/('m%d.asm'%lmul)
            call([args.llvm/'llvm-objdump','-d',obj],asm)
            text=asm.read_text()
            assert 'vfmacc.vf' in text and 'vfnmsac.vf' in text
            row['vsetvli_sites']=len(re.findall(r'\bvsetvli\s',text))
            assert row['vsetvli_sites']==2,(lmul,row['vsetvli_sites'])
        save(obj.with_suffix('.json'),row)
        return row
    variants=sorted({(r['policy'],r['lmul']) for r in plan['runs']})
    objects=parallel([(mode,p,l) for mode in ('fpga','spike') for p,l in variants],build,args.jobs)
    save(args.out_dir/'objects.json',objects)
    rt,ld,_=runtime(args,True)
    executables={}
    for policy,lmul in variants:
        exe=args.out_dir/'spike'/policy/('m%d.elf'%lmul)
        call([args.cc,*opts,'-fuse-ld=lld',*rt,ref/'driver.o',args.out_dir/'spike'/policy/('m%d.o'%lmul),ref/'expected.o',
              '-static','-nostartfiles','-nostdlib','-T'+str(ld),
              '-L'+str(args.ara_root/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm','-o',exe],
             exe.with_suffix('.link.log'))
        executables[(policy,lmul)]=exe

    profiles=[(r['policy'],r['vlen'],r['lmul']) for r in plan['runs']]
    def check(profile):
        policy,vlen,lmul=profile; log=args.out_dir/('%s_v%d_m%d.log'%(policy,vlen,lmul))
        call([args.ara_root/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',
              '--varch=vlen:%d,elen:64'%vlen,executables[(policy,lmul)]],log,1800)
        text=log.read_text().replace('\r','')
        for data in range(2):
            for step in range(2):
                assert 'UPDATE_CHECK data=%d step=%d outputs=2097152 bad=0'%(data,step) in text,log
        assert 'UPDATE CHECK PASS' in text,log
        row=dict(policy=policy,vlen=vlen,lmul=lmul,validation='PASS',datasets=2,steps_per_dataset=2,
                 outputs_per_step=2097152,checked_arrays=['weights','velocity','d_weights'],
                 comparison='bitwise against explicit fused-FP32 oracle',log=log.name)
        print('SPIKE_PASS',policy,vlen,lmul,flush=True)
        return row
    results=parallel(profiles,check,args.jobs)
    save(args.out_dir/'CHECKS.json',dict(spike=results,spike_pass=len(results),fpga_abi_objects=len(variants),
         source_sha256={p:sha(s) for p,s in sources.items()},common_sha256=sha(source_root/'common.h'),
         driver_sha256=sha(driver),expected_sha256=sha(ref/'expected.bin'),plan_sha256=sha(source_root/'run_plan.json'),
         compiler_sha256=sha(args.cc),rvv_unrolling=False,fpga_executed=False,fpga_images_built=False))
    print('UPDATE_RVV_READY; NO FPGA EXECUTION',flush=True)


if __name__=='__main__':
    main()
