#!/usr/bin/env python3
"""Build one kernel/method per binary. Parallel checks, no board access/deploy.

--target spike: native independent references + real RVV checks at selected VLENs.
--target fpga: build only, using the existing Cheshire runtime and linker script.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess

HERE = Path(__file__).resolve().parent


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def command(args, log, timeout=600):
    with log.open('w') as stream:
        subprocess.run(list(map(str,args)),stdout=stream,stderr=subprocess.STDOUT,
                       check=True,timeout=timeout)


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--ara-root',type=Path,required=True)
    ap.add_argument('--runtime-dir',type=Path,help='Existing runtime objects (and test.ld for Spike); never rebuilt here')
    ap.add_argument('--resource-dir',type=Path,help='Existing Clang resource directory for FPGA builds')
    ap.add_argument('--target',choices=['spike','fpga'],default='spike')
    ap.add_argument('--suite',type=Path,default=HERE/'selection.json')
    ap.add_argument('--output-dir',type=Path,help='Separate build root; use for diagnostic/candidate builds')
    ap.add_argument('--methods',nargs='+',choices=['separate','split','split_p2'],default=['separate','split'])
    ap.add_argument('--driver-source',type=Path,default=HERE/'driver.c')
    ap.add_argument('--jobs',type=int,default=30)
    ap.add_argument('--check',action='store_true',help='Execute selected Spike profiles (never FPGA)')
    args=ap.parse_args()
    assert 1<=args.jobs<=30
    if args.check and args.target!='spike':ap.error('--check is Spike only')
    ara=args.ara_root.resolve(); cc=ara/'install/riscv-llvm/bin/clang'
    sysroot=ara/'install/riscv-llvm/riscv64-unknown-elf'
    spike=ara/'install/riscv-isa-sim/bin/spike'
    os.environ['PATH']=str(spike.parent)+os.pathsep+os.environ['PATH']
    build=(args.output_dir or HERE/'build'/args.target).resolve();build.mkdir(parents=True,exist_ok=True)
    suite=json.loads(args.suite.read_text())
    flags=['-march=rv64gcv_zfh_zvfh' if args.target=='spike' else '-march=rv64imafc_zve64f',
           '-mabi=lp64d' if args.target=='spike' else '-mabi=lp64','-mno-relax',
           '--sysroot='+str(sysroot),'-fno-vectorize','-fno-slp-vectorize',
           '-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0',
           '-mno-implicit-float','-mcmodel=medany','-O3','-fno-fast-math','-ffp-contract=off',
           '-fno-common','-fno-builtin-printf','-ffunction-sections','-fdata-sections',
           '-std=gnu99','-Wno-unused-command-line-argument',
           '-D'+('SPIKE=1' if args.target=='spike' else 'FPGA=1'),'-I'+str(ara/'apps/common')]
    if args.target=='spike':
        rt=args.runtime_dir or ara/'apps/riscv-tests/benchmarks/common'
        runtime=[rt/n for n in ('crt.S.o.spike','syscalls.c.o.spike')]
        runtime += [(args.runtime_dir or ara/'apps/common')/(n+'.c.o.spike') for n in ('util','printf','serial')]
        linker=rt/'test.ld'
    else:
        runtime=[(args.runtime_dir or ara/'apps/common')/(n+'.o.fpga16') for n in ('crt0.S','printf.c','string.c','serial.c','util.c')]
        linker=HERE/'link.fpga.ld'
        resource=args.resource_dir or ara/'install/riscv-llvm-fp16only-rt/resource-dir'
        flags+=['-resource-dir='+str(resource)]
    assert all(p.is_file() for p in [cc,linker,*runtime]), 'Missing compiler/runtime/linker'

    # References are shared across unrolls with identical pass/shape.
    def reference(case):
        key=case['operation']+'_'+case['layer']; target=build/'references'/key
        target.mkdir(parents=True,exist_ok=True)
        folder=HERE/case['directory']
        command(['gcc','-O3','-fno-tree-vectorize','-fno-fast-math','-ffp-contract=off',
                 '-DFC_REFERENCE=1','-DFLAT_SPLIT=1','-I'+str(folder),HERE/'driver.c','-o',target/'reference'],target/'compile.log')
        with (target/'expected.bin').open('wb') as out:
            subprocess.run([str(target/'reference')],stdout=out,check=True,timeout=600)
        expected=2*case['batch']*case['channels']*case['h']**2*4
        assert (target/'expected.bin').stat().st_size==expected
        return key,target/'expected.bin'
    representative={c['operation']+'_'+c['layer']:c for c in suite['cases']}
    with ThreadPoolExecutor(min(args.jobs,4)) as pool:
        refs=dict(pool.map(reference,representative.values()))

    def compile_case(item):
        case,method=item; folder=HERE/case['directory'];target=build/case['operation']/case['layer']/case['kernel']/method
        target.mkdir(parents=True,exist_ok=True)
        for name,digest in case['sources'].items():assert sha(folder/name)==digest,(folder/name)
        ref=refs[case['operation']+'_'+case['layer']]
        (target/'reference.S').write_text('.section .rodata\n.balign 64\n.global expected\nexpected:\n.incbin "'+str(ref)+'"\n')
        objects=[]
        for src in (args.driver_source,folder/(method+'.c'),target/'reference.S'):
            obj=target/(src.stem+'.o');objects.append(obj)
            command([cc,*flags,'-DFLAT_SPLIT='+str(int(method!='separate')),'-I'+str(folder),'-c',src,'-o',obj],target/(src.stem+'.compile.log'))
        elf=target/'check.elf'
        command([cc,*flags,'-fuse-ld=lld',*objects,*runtime,'-static','-nostartfiles','-nostdlib',
                 '-T'+str(linker),'-Wl,--gc-sections','-L'+str(sysroot/('lib/rv64imafdc/lp64d' if args.target=='spike' else 'lib/rv64imac/lp64')),
                 '-lm',*([resource/'lib/libclang_rt.builtins-riscv64.a'] if args.target=='fpga' else []),'-o',elf],target/'link.log')
        dis=subprocess.check_output([str(cc.with_name('llvm-objdump')),'--mattr=+v','-d',str(elf)],universal_newlines=True)
        (target/'disassembly.txt').write_text(dis)
        forbidden=re.findall(r'\s(?:vid\.v|vcompress\.vm|vcpop\.m|vfirst\.m|vlm\.v|vl[1248]re\d+\.v|vs[1248]r\.v)\s',dis)
        assert not forbidden,forbidden
        if args.target=='fpga':
            assert not re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+)\s',dis),'Unexpected D instruction'
            symbols={}
            for line in subprocess.check_output([str(cc.with_name('llvm-nm')),'-S',str(elf)],universal_newlines=True).splitlines():
                fields=line.split()
                if len(fields)==4:symbols[fields[3]]=(int(fields[0],16),int(fields[1],16))
                elif len(fields)==3:symbols[fields[2]]=(int(fields[0],16),0)
            begin,end=symbols['__bss_start'][0],symbols['timer'][0]
            for name in ('I','W','D','bias','input')+(() if method!='separate' else ('B',)):
                address,length=symbols[name]
                assert begin<=address and address+length<=end,('BSS clearing misses',name)
            assert symbols['_stack_top'][0]>end
            command([cc.with_name('llvm-objcopy'),'-O','binary',elf,target/'check.fpga.bin'],target/'objcopy.log')
        result=dict(directory=str(target.relative_to(HERE)),case=case['directory'],method=method,
                    elf_sha256=sha(elf),source_sha256=sha(folder/(method+'.c')),reference_sha256=sha(ref),
                    driver_sha256=sha(args.driver_source),header_sha256=sha(folder/'common.h'),
                    compiled=True,checks=[],board_run=False,flags=flags,linker_sha256=sha(linker))
        if args.target=='fpga':
            result.update(bss_clear_covers_arrays=True,binary_sha256=sha(target/'check.fpga.bin'))
        print('COMPILED',case['layer'],case['operation'],case['kernel'],method,flush=True)
        return result
    with ThreadPoolExecutor(args.jobs) as pool:
        results=list(pool.map(compile_case,[(c,m) for c in suite['cases'] for m in args.methods]))
    (build/'compilation.json').write_text(json.dumps(results,indent=2)+'\n')
    if args.check:
        # Same binary serves both lane counts for equal VLEN. Check each required VLEN once.
        tasks=[(r,v) for r in results for v in sorted({int(t.split('_V')[1]) for c in suite['cases'] if c['directory']==r['case'] for t in c['bitstreams']})]
        def check(task):
            result,vlen=task;target=HERE/result['directory']; log=target/f'spike_v{vlen}.log'
            command([spike,'-m128','--isa=rv64gcv_zfh',f'--varch=vlen:{vlen},elen:64',target/'check.elf'],log,1200)
            text=log.read_text();values=re.findall(r'RESULT data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)',text)
            assert len(values)==2 and all(v[3]=='0' for v in values) and 'CHECK PASS' in text,text[-1500:]
            return result,dict(vlen=vlen,all_outputs=True,datasets=2,pass_check=True,log=str(log.relative_to(HERE)))
        with ThreadPoolExecutor(args.jobs) as pool:
            for future in as_completed([pool.submit(check,t) for t in tasks]):
                result,record=future.result();result['checks'].append(record)
                print('PASS',result['case'],result['method'],record['vlen'],flush=True)
    report=dict(target=args.target,cases=len(suite['cases']),binaries=len(results),
                selected_experiments=len(suite['selections'])*len(args.methods),
                checked_profiles=sum(len(r['checks']) for r in results),results=results,board_run=False,
                timing='one interval: padding + compute + dense output (separate or split); Spike cycles are not FPGA measurements')
    (build/'report.json').write_text(json.dumps(report,indent=2)+'\n')
    print('DONE',report['binaries'],'binaries,',report['checked_profiles'],'checks',flush=True)


if __name__=='__main__':main()
