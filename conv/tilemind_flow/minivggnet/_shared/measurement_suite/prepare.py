#!/usr/bin/env python3
"""Offline preparation only: native references, host/Spike checks, FPGA images.

This file has no board, SSH-to-board, JTAG, serial, GPIO or deployment path.
Heavy work belongs on coroni; --jobs is a global child-command budget.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor,as_completed
import gzip
import hashlib
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

from driver import driver,contract

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'.workspace-root').exists())
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096']


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def save(path,data):
    path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    temp=path.with_suffix(path.suffix+'.tmp');temp.write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n');temp.replace(path)


def call(command,log,timeout=1200):
    log=Path(log);log.parent.mkdir(parents=True,exist_ok=True)
    with log.open('w') as handle:
        subprocess.run(['prlimit','--as=2147483648','--',*map(str,command)],
                       stdout=handle,stderr=subprocess.STDOUT,check=True,timeout=timeout)


def flags(args,spike=False):
    result=['-march=rv64gcv_zfh_zvfh' if spike else '-march=rv64imafc_zve64f',
            '-mabi=lp64d' if spike else '-mabi=lp64','-mno-relax',
            '--sysroot='+str(args.ara_root/'install/riscv-llvm/riscv64-unknown-elf'),
            '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
            '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',
            '-O3','-fno-fast-math','-ffp-contract=off','-fno-common','-fno-builtin-printf',
            '-ffunction-sections','-fdata-sections','-std=gnu99','-Wno-unused-command-line-argument',
            '-I'+str(args.fpga_runtime/'include'),'-D'+('SPIKE=1' if spike else 'FPGA=1')]
    if not spike:result+=['-resource-dir='+str(args.fpga_runtime/'resource-dir')]
    return result


def load_plan(args):
    contents=json.loads((args.source/'run_plan.json').read_text());rows=contents['runs']
    for i,row in enumerate(rows):
        row['id']=i
        assert row['bitstream'] in TAGS and row['vlen'] not in (256,8192)
        assert sha((args.source/row['source']).resolve())==row['rvv_sha256']
    return rows


def table(path,rows):
    code=['extern unsigned active_kernel;','const unsigned kernel_count=%d;'%len(rows)]
    code+=['void compute_'+r['rvv_sha256'][:20]+'(void);' for r in rows]
    code+=['void run_case(void){switch(active_kernel){']
    code+=['case %d:compute_%s();break;'%(i,r['rvv_sha256'][:20]) for i,r in enumerate(rows)]
    code+=['default:break;}}'];Path(path).write_text('\n'.join(code)+'\n')


def output_alias(case):
    if case['layout']=='flat' and case['operation']!='dweights':return 'B'
    return 'ONE' if case.get('kernel_batch')==1 else 'D'


def compile_kernel(args,row,mode):
    source=(args.source/row['source']).resolve()
    case=json.loads((args.source/row['case']/'case.json').read_text())
    folder=args.out_dir/'objects'/mode;folder.mkdir(parents=True,exist_ok=True)
    alias=output_alias(case);key=row['rvv_sha256']+'_'+alias
    obj=folder/(key+'.o');stamp=folder/(key+'.json')
    inputs=dict(source_sha256=sha(source),mode=mode,alias=alias,compiler=args.compiler_sha,
                flags=flags(args,mode=='spike') if mode!='host' else ['gcc','-O3','-fno-fast-math','-ffp-contract=off'])
    inputs['local_headers']={p.name:sha(p) for p in source.parent.glob('*.h')}
    if mode=='host':
        source=source.with_name('host.c');inputs['host_sha256']=sha(source)
    extra=['-D'+row.get('entry','kernel')+'=compute_'+row['rvv_sha256'][:20],
           '-D'+row.get('output_symbol','O')+'='+alias,*row.get('extra_defines',[])]
    inputs['symbol_defines']=extra
    if stamp.exists() and obj.exists() and json.loads(stamp.read_text())==inputs:return obj
    command=['gcc','-O3','-fno-fast-math','-ffp-contract=off','-std=gnu99'] if mode=='host' else [args.cc,*flags(args,mode=='spike')]
    call([*command,*extra,'-c',source,'-o',obj],obj.with_suffix('.log'))
    save(stamp,inputs);return obj


def runtime(args,spike):
    if spike:
        names=['crt.S.o.spike','syscalls.c.o.spike','util.c.o.spike','printf.c.o.spike','serial.c.o.spike']
        return [args.spike_runtime/name for name in names],args.spike_runtime/'test.ld',None
    names=['crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16']
    return [args.fpga_runtime/name for name in names],args.fpga_runtime/'link.fpga.ld',args.fpga_runtime/'libm.a'


def image(args,group,spike=False,host=False,compile_missing=False):
    rows=group['rows'];assert 1<=len(rows)<=4
    assert len({r['case'] for r in rows})==len({r['bitstream'] for r in rows})==1
    mode='host' if host else 'spike' if spike else 'fpga'
    directory=args.out_dir/('checks' if mode!='fpga' else 'images')/group['name']/mode
    directory.mkdir(parents=True,exist_ok=True);context=args.out_dir/'cases'/rows[0]['case']
    tablefile=directory/'table.c';table(tablefile,rows)
    if host:command=['gcc','-O3','-fno-fast-math','-ffp-contract=off','-std=gnu99']
    else:command=[args.cc,*flags(args,spike)]
    tableobj=directory/'table.o';call([*command,'-fno-jump-tables','-c',tablefile,'-o',tableobj],directory/'table.log')
    objects=[]
    for row in rows:
        if compile_missing:objects.append(compile_kernel(args,row,mode))
        else:
            case=json.loads((args.source/row['case']/'case.json').read_text())
            obj=args.out_dir/'objects'/mode/(row['rvv_sha256']+'_'+output_alias(case)+'.o');assert obj.exists(),obj
            objects.append(obj)
        for extra_source in row.get('extra_sources',[]):
            extra_path=(args.source/extra_source).resolve();extra_obj=args.out_dir/'objects'/mode/(sha(extra_path)+'.o')
            if not extra_obj.exists():
                call([*command,'-c',extra_path,'-o',extra_obj],extra_obj.with_suffix('.log'))
            if extra_obj not in objects:objects.append(extra_obj)
    elf=directory/('check' if host else 'study.elf')
    if host:
        call([*command,context/'driver_host.o',context/'reference_host.o',tableobj,*objects,'-lm','-o',elf],directory/'link.log')
        call([elf],directory/'result.log')
    else:
        rt,ld,libm=runtime(args,spike)
        libs=['-L'+str(args.ara_root/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm'] if spike else [libm,args.fpga_runtime/'resource-dir/lib/libclang_rt.builtins-riscv64.a']
        call([*command,'-fuse-ld=lld',*rt,context/('driver_spike.o' if spike else 'driver_fpga.o'),
              context/('reference_spike.o' if spike else 'reference_fpga.o'),tableobj,*objects,
              '-static','-nostartfiles','-nostdlib','-T'+str(ld),'-Wl,--gc-sections',*libs,'-o',elf],directory/'link.log')
        if spike:
            simulator=args.ara_root/'install/riscv-isa-sim/bin/spike'
            call([simulator,'-m128','--isa=rv64gcv_zfh','--varch=vlen:%d,elen:64'%rows[0]['vlen'],elf],directory/'result.log',1800)
    if host or spike:
        text=(directory/'result.log').read_text()
        values=re.findall(r'^RESULT kernel=(\d+) data=0 total=\d+ outputs=(\d+) bad=(\d+)$',text,re.M)
        assert len(values)==len(rows) and {int(v[0]) for v in values}==set(range(len(rows))) and all(v[2]=='0' for v in values),directory
        assert 'CHECK PASS' in text
        return dict(mode=mode,kernels=len(rows),all_outputs_checked=True,pass_check=True,log=str(directory/'result.log'),elf_sha256=sha(elf))
    symbols=subprocess.check_output([args.llvm/'llvm-nm','-n','-S',elf],text=True)
    sym={x[-1]:int(x[0],16) for line in symbols.splitlines() if len(x:=line.split()) in (3,4)}
    assert sym['_stack_top']==0x5ff00000 and sym['timer']<0x4e000000
    binary=directory/'study.bin';call([args.llvm/'llvm-objcopy','-O','binary',elf,binary],directory/'copy.log')
    assert binary.stat().st_size<0x0e000000
    with binary.open('rb') as src,gzip.open(directory/'study.bin.gz','wb',compresslevel=3) as dst:shutil.copyfileobj(src,dst)
    metadata=dict(group=group,binary_sha256=sha(binary),binary_md5=hashlib.md5(binary.read_bytes()).hexdigest(),
                  compressed_sha256=sha(directory/'study.bin.gz'),binary_bytes=binary.stat().st_size,
                  driver_sha256=sha(context/'driver.c'),reference_sha256=sha(context/'expected.bin'),
                  flags=flags(args),runtime=args.runtime_hashes,memory_symbols=sym,
                  ready_for_fpga_execution=True,fpga_executed=False,fpga_pass=False)
    save(directory/'manifest.json',metadata)
    return dict(group=group['name'],case=rows[0]['case'],bitstream=rows[0]['bitstream'],
                binary=str((directory/'study.bin.gz').relative_to(args.out_dir)),manifest=str((directory/'manifest.json').relative_to(args.out_dir)),
                binary_sha256=metadata['binary_sha256'],binary_bytes=metadata['binary_bytes'])


def prepare_case(args,name,rows):
    case=json.loads((args.source/name/'case.json').read_text());context=args.out_dir/'cases'/name;context.mkdir(parents=True,exist_ok=True)
    content=driver(case);path=context/'driver.c';path.write_text(content);save(context/'case.json',case);save(context/'contract.json',contract(case))
    stub=context/'reference_table.c';stub.write_text('const unsigned kernel_count=1;void run_case(void){}\n')
    reference=context/'reference_native'
    call(['gcc','-O3','-fno-fast-math','-ffp-contract=off','-DFC_REFERENCE=1',path,stub,'-o',reference],context/'reference_build.log')
    with (context/'expected.bin').open('wb') as handle:subprocess.run([reference],stdout=handle,check=True,timeout=1800)
    expected_bytes=math.prod(case['arrays']['O'])*4
    if case['layout']=='flat' and case['operation']!='dweights':expected_bytes=case['shape']['N']*(case['shape']['C'] if case['operation']=='dinput' else case['shape']['K'])*case['shape']['H']**2*4
    assert (context/'expected.bin').stat().st_size==expected_bytes
    # Independent existing scalar/adjoint checker, using the passed driver's
    # weight dataset. It checks every scalar output before dumping dense data.
    sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
    from kernels import harness
    check=harness(case,args.source/name/'input.c')
    check=check.replace('(k*3+c*2+r*5+s*4)%7-3','(k*3+c*5+r*7+s*11)%13-6')
    dump='FILE *file=fopen("'+str(context/'independent.bin')+'","wb");if(!file)return 2;'
    if case['layout']=='flat' and case['operation']!='dweights':
        n=case['shape']['N'];co=case['shape']['C'] if case['operation']=='dinput' else case['shape']['K'];h=case['shape']['H']
        dump+=f'for(int n=0;n<{n};n++)for(int k=0;k<{co};k++)for(int y=0;y<{h};y++)if(fwrite(&O[n][k][y*{h+2}],4,{h},file)!={h})return 3;'
    else:dump+='if(fwrite(O,1,sizeof(O),file)!=sizeof(O))return 3;'
    check=check.replace('return bad!=0;','if(bad)return 1;'+dump+'fclose(file);return 0;')
    (context/'independent.c').write_text(check)
    call(['gcc','-O3','-fno-fast-math','-ffp-contract=off',context/'independent.c','-lm','-o',context/'independent'],context/'independent_build.log')
    call([context/'independent'],context/'independent.log',1800)
    assert sha(context/'independent.bin')==sha(context/'expected.bin'),name
    assembly=context/'reference.S';assembly.write_text('.section .rodata\n.balign 64\n.global expected\nexpected:\n.incbin "'+str(context/'expected.bin')+'"\n')
    for mode in ['host','spike','fpga']:
        command=['gcc','-O3','-fno-fast-math','-ffp-contract=off','-DHOST_CHECK=1'] if mode=='host' else [args.cc,*flags(args,mode=='spike')]
        for source,stem in [(path,'driver'),(assembly,'reference')]:
            call([*command,'-c',source,'-o',context/(stem+'_'+mode+'.o')],context/(stem+'_'+mode+'.log'))
    save(context/'REFERENCE_READY.json',dict(driver_sha256=sha(path),reference_sha256=sha(context/'expected.bin'),independent_scalar_full_output_pass=True,fpga_pass=False))
    print('REFERENCE_READY',name,flush=True)
    return name


def choose_sample(args,name,rows):
    available=[r for r in rows if r['case']==name and r['bitstream']=='L4_V512']
    selected=[]
    for key in [lambda r:r['lmul'],lambda r:r['factors'].get('v',1),
                lambda r:sum(v>1 for v in r['factors'].values()),lambda r:r['registers_reserved']]:
        row=max(available,key=key)
        if row not in selected:selected.append(row)
    for row in available:
        if len(selected)>=4:break
        if row not in selected:selected.append(row)
    return dict(name='pilot_'+name,rows=selected,case=name,bitstream='L4_V512')


def check_case(args,name,rows):
    if rows[0].get('baseline'):
        checks=[]
        for tag in TAGS:
            selected=[r for r in rows if r['case']==name and r['bitstream']==tag]
            checks.append(image(args,dict(name='pilot_'+name+'_'+tag,rows=selected),spike=True,compile_missing=True))
        ready=json.loads((args.out_dir/'cases'/name/'REFERENCE_READY.json').read_text())
        ready.update(checks=checks,fpga_execution_pending=True,case=name,baseline=True)
        save(args.out_dir/'cases'/name/'READY.json',ready);print('BASELINE_READY',name,flush=True)
        return ready
    group=choose_sample(args,name,rows)
    checks=[image(args,group,host=True,compile_missing=True),image(args,group,spike=True,compile_missing=True)]
    ready=json.loads((args.out_dir/'cases'/name/'REFERENCE_READY.json').read_text())
    ready.update(checks=checks,fpga_compilation_ready=True,fpga_execution_pending=True,case=name)
    save(args.out_dir/'cases'/name/'READY.json',ready);print('CASE_READY',name,flush=True)
    return ready


def parallel(items,action,jobs):
    with ThreadPoolExecutor(max_workers=jobs) as executor:
        futures=[executor.submit(action,item) for item in items]
        return [future.result() for future in futures]


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source',type=Path,default=ROOT/'experiments/tilemind_flow/tilemind/minivgg_double_buffer_20261112')
    ap.add_argument('--out-dir',type=Path,required=True);ap.add_argument('--ara-root',type=Path,required=True)
    ap.add_argument('--fpga-runtime',type=Path,required=True);ap.add_argument('--spike-runtime',type=Path,required=True)
    ap.add_argument('--jobs',type=int,default=30);ap.add_argument('--case-jobs',type=int,default=18)
    ap.add_argument('--only',nargs='*');ap.add_argument('--skip-checks',action='store_true')
    ap.add_argument('--ids',type=int,nargs='+',help='Build a separate custom group of1..4 supplied run IDs; use --stage images')
    ap.add_argument('--stage',choices=['references','checks','objects','images','all'],default='all')
    args=ap.parse_args()
    for name in ['source','out_dir','ara_root','fpga_runtime','spike_runtime']:setattr(args,name,getattr(args,name).resolve())
    if not 1<=args.jobs<=30:ap.error('jobs must be1..30')
    args.llvm=args.ara_root/'install/riscv-llvm/bin';args.cc=args.llvm/'clang';args.compiler_sha=sha(args.cc)
    args.runtime_hashes={p.name:sha(p) for p in args.fpga_runtime.glob('*.o.fpga16')}
    args.runtime_hashes['link.fpga.ld']=sha(args.fpga_runtime/'link.fpga.ld')
    os.environ['PATH']=str(args.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
    args.out_dir.mkdir(parents=True,exist_ok=True);rows=load_plan(args)
    if args.only:rows=[r for r in rows if r['case'] in args.only]
    if args.ids:
        assert args.stage=='images' and 1<=len(args.ids)<=4 and len(set(args.ids))==len(args.ids)
        lookup={r['id']:r for r in rows};rows=[lookup[i] for i in args.ids]
        assert len({r['case'] for r in rows})==len({r['bitstream'] for r in rows})==1
    assert rows
    names=sorted({r['case'] for r in rows})
    if args.stage in ('references','all'):
        parallel(names,lambda name:prepare_case(args,name,rows),min(args.case_jobs,args.jobs))
    if args.stage in ('checks','all') and not args.skip_checks:
        # Each case executes one child command at a time.
        checks=parallel(names,lambda name:check_case(args,name,rows),min(args.case_jobs,args.jobs))
        save(args.out_dir/'checks_summary.json',checks)
    if args.stage in ('objects','images','all'):
        unique={r['rvv_sha256']+'_'+output_alias(json.loads((args.source/r['case']/'case.json').read_text())):r for r in rows}
        parallel(list(unique.values()),lambda row:compile_kernel(args,row,'fpga'),args.jobs)
        if args.stage=='objects':
            save(args.out_dir/'OBJECTS_READY.json',dict(objects=len(unique),source_hashes_verified=True,fpga_executed=False));return
        for name in names:assert (args.out_dir/'cases'/name/'READY.json').exists(),name
        if args.ids:
            group=dict(name='custom_'+'_'.join(map(str,args.ids)),bitstream=rows[0]['bitstream'],case=rows[0]['case'],rows=rows)
            result=image(args,group);save(args.out_dir/'selections'/(group['name']+'.json'),result)
            print('CUSTOM_PREPARED',result,flush=True);return
        bykey={}
        for row in rows:bykey.setdefault((row['bitstream'],row['case']),[]).append(row)
        groups=[]
        for (tag,name),items in sorted(bykey.items(),key=lambda x:(TAGS.index(x[0][0]),x[0][1])):
            for offset in range(0,len(items),4):groups.append(dict(name='p%04d'%len(groups),bitstream=tag,case=name,rows=items[offset:offset+4]))
        save(args.out_dir/'group_plan.json',groups)
        built=parallel(groups,lambda group:image(args,group),args.jobs)
        save(args.out_dir/'images.json',built)
        checked=[json.loads((args.out_dir/'cases'/name/'READY.json').read_text()) for name in names]
        modes={check['mode'] for case in checked for check in case.get('checks',[])}
        save(args.out_dir/'READY.json',dict(cases=len(names),runs=len(rows),binaries=len(built),max_kernels_per_binary=4,
             compiler_sha256=args.compiler_sha,runtime=args.runtime_hashes,bitstreams=TAGS,
             native_references_checked=all(case['independent_scalar_full_output_pass'] for case in checked),
             sampled_host_and_spike_checks={'host','spike'}<=modes,
             validation_modes=sorted(modes),
             all_fpga_images_linked=True,fpga_executed=False,fpga_pass=False,
             source_plan_sha256=sha(args.source/'run_plan.json')))
        print('PREPARED',len(rows),'runs in',len(built),'binaries;NO BOARD ACTION',flush=True)


if __name__=='__main__':main()
