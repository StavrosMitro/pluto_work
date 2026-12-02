#!/usr/bin/env python3
"""Build/audit single-kernel FC FPGA images and verify measurement drivers in Spike.

Offline only. Run on coroni, max 30 concurrent child commands. No board access.
191 execution slots share 142 identical-code images where VLEN agnosticism allows.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'.workspace-root').exists())
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/measurement_suite'))
_spec=importlib.util.spec_from_file_location('conv_measurement_prepare',ROOT/'conv/tilemind_flow/minivggnet/_shared/measurement_suite/prepare.py')
_module=importlib.util.module_from_spec(_spec);_spec.loader.exec_module(_module)
flags,runtime=_module.flags,_module.runtime


def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def save(p,x):
    p=Path(p);p.parent.mkdir(parents=True,exist_ok=True)
    t=p.with_suffix(p.suffix+'.tmp');t.write_text(json.dumps(x,indent=2,ensure_ascii=False)+'\n');t.replace(p)
def call(cmd,log,timeout=600):
    log=Path(log);log.parent.mkdir(parents=True,exist_ok=True)
    with log.open('w') as f:
        subprocess.run(['prlimit','--as=2147483648','--',*map(str,cmd)],stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def parallel(items,fn,jobs):
    with ThreadPoolExecutor(max_workers=jobs) as pool:return list(pool.map(fn,items))


def sources(row):
    base=ROOT/'fc/tilemind_flow/minivggnet/history'/row['layer']
    return (base/'update/rvv' if row['operation']=='update' else base)/row['source']


def header_hashes(row):
    src=sources(row)
    p=src.parent.parent/('common.h' if row['operation']=='update' else 'arrays.h')
    return {str(p.relative_to(ROOT)):sha(p)}


def load():
    p=json.loads((HERE/'task_plan.json').read_text())
    actual=p['runs'];expected=[]
    for layer in ('fc1','fc2'):
        expected += [dict(r,layer=layer) for r in json.loads((ROOT/'fc/tilemind_flow/minivggnet'/layer/'run_plan.json').read_text())['runs']]
    expected += [dict(r,layer='fc1',operation='update') for r in json.loads((ROOT/'fc/tilemind_flow/minivggnet/history/fc1/update/rvv/run_plan.json').read_text())['runs']]
    def key(r):return (r['layer'],r['operation'],r['bitstream'],r['source'],tuple(r.get('defines',[])))
    assert len(actual)==len(expected)==191
    assert [key(r) for r in actual]==[key(r) for r in expected]
    assert len({key(r) for r in actual})==191
    for i,(r,e) in enumerate(zip(actual,expected)):
        assert r['rvv_sha256']==e['rvv_sha256']==sha(sources(r))
        r['task_id']=i;r['source_run_id']=r['id']
        if r['operation']=='update':assert sha(sources(r).parent.parent/'common.h')==r['common_sha256']
    return actual


def case(row):return 'update' if row['operation']=='update' else row['layer']+'_'+row['operation']
def opts(args,row,mode):
    if row['operation']=='update':return [*flags(args,mode=='spike'),*['-D'+d for d in row.get('defines',[])]]
    inputs,outputs=(4096,512) if row['layer']=='fc1' else (512,100)
    return [*flags(args,mode=='spike'),'-DFC_BATCH=32','-DFC_IN='+str(inputs),'-DFC_OUT='+str(outputs),
            '-DFC_DW='+str(int(row['operation']=='dweights')),'-DFC_ENTRY='+row['entry'],
            '-I'+str(ROOT/'fc/tilemind_flow/minivggnet/history'/row['layer']/row['operation']/'unrolls')]


def reference(args,row):
    name=case(row);d=args.out_dir/'references'/name;d.mkdir(parents=True,exist_ok=True)
    driver=HERE/('measurement_update_driver.c' if name=='update' else 'measurement_fc_driver.c')
    options=['-O3','-fno-fast-math','-ffp-contract=off','-std=gnu99']
    if name=='update':options+=['-DUPDATE_REFERENCE=1'];count=2*4096*512
    else:
        inputs,outputs=(4096,512) if row['layer']=='fc1' else (512,100)
        options+=['-DFC_REFERENCE=1','-DFC_BATCH=32','-DFC_IN='+str(inputs),'-DFC_OUT='+str(outputs),
                  '-DFC_DW='+str(int(row['operation']=='dweights')),
                  '-I'+str(ROOT/'fc/tilemind_flow/minivggnet/history'/row['layer']/row['operation']/'unrolls')]
        count=(inputs if row['operation']=='dweights' else 32)*outputs
    call(['gcc',*options,driver,'-lm','-o',d/'reference'],d/'native_build.log')
    with (d/'expected.bin').open('wb') as out:
        subprocess.run([str(d/'reference')],stdout=out,check=True,timeout=180)
    assert (d/'expected.bin').stat().st_size==count*4
    if name=='update':old=ROOT/'artifacts/fc/fc1_update_policies_20261114/expected/expected.bin'
    else:
        folder='fc1_tilemind_20261114' if row['layer']=='fc1' else 'fc2_tilemind_20261114'
        old=ROOT/'artifacts/fc'/folder/'references'/row['operation']/'expected.bin'
    with old.open('rb') as f:assert f.read(count*4)==(d/'expected.bin').read_bytes(),name
    asm=d/'expected.S'
    asm.write_text('.section .rodata\n.balign 128\n.global expected\n.type expected,@object\nexpected:\n.incbin "'+str(d/'expected.bin')+'"\n.size expected, .-expected\n')
    for mode in ('fpga','spike'):
        call([args.cc,*flags(args,mode=='spike'),'-c',asm,'-o',d/(mode+'.o')],d/(mode+'.log'))
    info=dict(case=name,bytes=count*4,expected_sha256=sha(d/'expected.bin'),original_multidataset=str(old),
              prefix_matches_prior_validated_reference=True,driver_sha256=sha(driver),dataset=0,step=0 if name=='update' else None)
    save(d/'reference.json',info);print('REFERENCE_PASS',name,flush=True)
    return info


def symbols(args,elf):
    text=subprocess.check_output([str(args.llvm/'llvm-nm'),'-n','-S','--defined-only',str(elf)],text=True)
    result={}
    for line in text.splitlines():
        v=line.split()
        if len(v)==4:result[v[3]]=(int(v[0],16),int(v[1],16))
        elif len(v)==3:result[v[2]]=(int(v[0],16),0)
    return result


def main_instructions(elf,syms):
    data=elf.read_bytes();assert data[:6]==b'\x7fELF\x02\x01'
    shoff=struct.unpack_from('<Q',data,40)[0];entsize,num=struct.unpack_from('<HH',data,58)
    address,size=syms['main'];code=None
    for n in range(num):
        _,kind,flg,addr,off,length,*_=struct.unpack_from('<IIQQQQIIQQ',data,shoff+n*entsize)
        if kind==1 and addr<=address and address+size<=addr+length:
            code=data[off+address-addr:off+address-addr+size];break
    assert code is not None
    instructions=[];i=0
    while i<len(code):
        h=int.from_bytes(code[i:i+2],'little');length=4 if h&3==3 else 2
        instructions.append((address+i,int.from_bytes(code[i:i+length],'little'),length));i+=length
    return instructions


def audit(args,elf,row,expected_bytes):
    syms=symbols(args,elf)
    assert syms['_start'][0]==0x40000000
    assert syms['_stack_top'][0]==0x5ff00000 and syms['eoc_address_reg'][0]==0x5ffff010
    bss=syms['__bss_start'][0];end=syms['timer'][0]
    assert 0x40000000<bss<end<0x4e000000
    if row['operation']=='update':sizes={n:4096*512*4 for n in ('weights','velocity','d_weights')}
    else:
        inp,out=(4096,512) if row['layer']=='fc1' else (512,100)
        sizes=({'input':32*inp*4,'d_output':32*out*4,'d_weights':inp*out*4} if row['operation']=='dweights'
               else {'a':32*inp*4,'b':inp*out*4,'c':32*out*4,'bias':out*4})
    for name,size in sizes.items():
        address,actual=syms[name]
        assert actual==size and address%128==0,(name,actual,size,address)
        assert bss<=address and address+size<=end,(name,'outside initialized BSS range')
    assert syms['expected'][1]==expected_bytes
    functions=[name for name in syms if re.match(r'fc[12]_(?:fwd_|dweights_|update_kernel)',name)]
    assert functions==[row['entry']],functions
    ins=main_instructions(elf,syms);cycles=[];calls=[]
    def signed(x,b):return x-(1<<b) if x&(1<<(b-1)) else x
    for j,(pc,w,length) in enumerate(ins):
        if length==4 and w&0x7f==0x73 and (w>>20)&0xfff==0xc00:
            cycles.append(pc);assert j and ins[j-1][1]&0x7f==0x0f,'missing timer fence'
        if length==4 and w&0x7f==0x67 and j:
            prev,p,plen=ins[j-1]
            if plen==4 and p&0x7f==0x17 and (p>>7)&31==(w>>15)&31:
                target=(prev+signed(p&0xfffff000,32)+signed(w>>20,12))&~1
                if target==syms[row['entry']][0]:calls.append(pc)
        if length==4 and w&0x7f==0x6f:
            imm=((w>>31)<<20)|(((w>>21)&1023)<<1)|(((w>>20)&1)<<11)|(((w>>12)&255)<<12)
            if pc+signed(imm,21)==syms[row['entry']][0]:calls.append(pc)
    assert len(cycles)==2 and len(calls)==1 and cycles[0]<calls[0]<cycles[1],(cycles,calls)
    return dict(symbols={n:dict(address=a,size=s) for n,(a,s) in syms.items() if n in {*sizes,'expected','main',row['entry'],'__bss_start','timer','_stack_top','_start','eoc_address_reg'}},
                cycle_read_addresses=cycles,kernel_call_address=calls[0],single_kernel=True,timing_scope_verified=True)


def image_key(row,driver_hash):
    context=[row['layer'],row['operation'],row['rvv_sha256'],row['entry'],row.get('defines',[]),header_hashes(row),driver_hash]
    return hashlib.sha256(json.dumps(context,sort_keys=True).encode()).hexdigest()[:24]


def build(args,task):
    key,row=task;folder=args.out_dir/'images'/key;folder.mkdir(parents=True,exist_ok=True)
    driver=HERE/('measurement_update_driver.c' if row['operation']=='update' else 'measurement_fc_driver.c')
    ref=args.out_dir/'references'/case(row)
    reference_info=json.loads((ref/'reference.json').read_text())
    manifest=folder/'manifest.json'
    inputs=dict(source_sha256=sha(sources(row)),headers_sha256=header_hashes(row),driver_sha256=sha(driver),runtime_hashes=args.runtime_hashes,
                expected_sha256=reference_info['expected_sha256'],defines=row.get('defines',[]),compiler_sha256=args.compiler_sha)
    if manifest.exists():
        old=json.loads(manifest.read_text())
        if (old['inputs']==inputs and old['fpga_flags']==opts(args,row,'fpga') and
                old['spike_flags']==opts(args,row,'spike') and
                sha(folder/'study.bin.gz')==old['gzip_sha256']):
            return old
    for mode in ('fpga','spike'):
        d=folder/mode;d.mkdir(exist_ok=True)
        options=opts(args,row,mode)
        call([args.cc,*options,'-c',sources(row),'-o',d/'kernel.o'],d/'kernel.log')
        call([args.cc,*options,'-c',driver,'-o',d/'driver.o'],d/'driver.log')
        rt,ld,libm=runtime(args,mode=='spike')
        libs=([args.fpga_runtime/'libm.a',args.fpga_runtime/'resource-dir/lib/libclang_rt.builtins-riscv64.a'] if mode=='fpga'
              else ['-L'+str(args.ara_root/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm'])
        elf=d/'study.elf'
        command=[args.cc,*options,'-fuse-ld=lld',*rt,d/'driver.o',d/'kernel.o',ref/(mode+'.o'),
                 '-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-Wl,-Map='+str(d/'study.map'),'-T'+str(ld),*libs,'-o',elf]
        call(command,d/'link.log')
        call([args.llvm/'llvm-objdump','-d','--disassemble-symbols=main',elf],d/'main.asm')
    checked=audit(args,folder/'fpga/study.elf',row,reference_info['bytes'])
    binary=folder/'study.bin'
    call([args.llvm/'llvm-objcopy','-O','binary',folder/'fpga/study.elf',binary],folder/'objcopy.log')
    assert binary.stat().st_size<0x0e000000
    with binary.open('rb') as src,gzip.open(folder/'study.bin.gz','wb',compresslevel=3) as out:shutil.copyfileobj(src,out)
    result=dict(image_key=key,inputs=inputs,row=row,timing_scope='one full kernel invocation; required seeding/loads/stores/tails inside; initialization/poison/validation/logging outside',
                dataset=0,update_step=0 if row['operation']=='update' else None,outputs=(reference_info['bytes']//8 if row['operation']=='update' else reference_info['bytes']//4),
                binary_bytes=binary.stat().st_size,binary_sha256=sha(binary),binary_md5=hashlib.md5(binary.read_bytes()).hexdigest(),
                gzip_sha256=sha(folder/'study.bin.gz'),elf_sha256=sha(folder/'fpga/study.elf'),
                elf_audit=checked,fpga_flags=opts(args,row,'fpga'),spike_flags=opts(args,row,'spike'),fpga_executed=False)
    save(manifest,result);print('IMAGE_READY',key,row['layer'],row['operation'],flush=True)
    return result


def spike(args,task):
    row,image=task;d=args.out_dir/'checks'/('fc%04d'%row['task_id']);d.mkdir(parents=True,exist_ok=True)
    log=d/'result.log'
    call([args.ara_root/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',
          '--varch=vlen:%d,elen:64'%row['vlen'],args.out_dir/'images'/image['image_key']/'spike/study.elf'],log,1800)
    text=log.read_text().replace('\r','')
    records=re.findall(r'^RESULT kernel=(\d+) data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',text,re.M)
    assert len(records)==1 and records[0][0:2]==('0','0') and int(records[0][3])==image['outputs'] and records[0][4]=='0',log
    assert 'CHECK PASS' in text and 'CHECK FAIL' not in text,log
    result=dict(task_id=row['task_id'],bitstream=row['bitstream'],image_key=image['image_key'],validation='PASS',
                driver='final measurement source, Spike ABI/runtime',dataset=0,kernel_calls=1,all_outputs_checked=True,fpga_executed=False)
    save(d/'CHECK.json',result);print('MEASUREMENT_SPIKE_PASS',row['task_id'],flush=True)
    return result


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out-dir',type=Path,required=True)
    ap.add_argument('--ara-root',type=Path,required=True)
    ap.add_argument('--fpga-runtime',type=Path,default=ROOT/'tools/fpga/runtime')
    ap.add_argument('--spike-runtime',type=Path,required=True)
    ap.add_argument('--jobs',type=int,default=30)
    ap.add_argument('--ids',type=int,nargs='+')
    args=ap.parse_args();assert 1<=args.jobs<=30
    for k in ('out_dir','ara_root','fpga_runtime','spike_runtime'):setattr(args,k,getattr(args,k).resolve())
    args.llvm=args.ara_root/'install/riscv-llvm/bin';args.cc=args.llvm/'clang';args.compiler_sha=sha(args.cc)
    args.runtime_hashes={str(p.relative_to(args.fpga_runtime)):sha(p) for p in args.fpga_runtime.rglob('*') if p.is_file()}
    os.environ['PATH']=str(args.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
    rows=load()
    if args.ids is not None:rows=[r for r in rows if r['task_id'] in args.ids]
    assert rows
    args.out_dir.mkdir(parents=True,exist_ok=True)
    refs={case(r):r for r in rows}
    parallel(list(refs.values()),lambda r:reference(args,r),min(args.jobs,5))
    tasks={}
    for r in rows:
        driver=HERE/('measurement_update_driver.c' if r['operation']=='update' else 'measurement_fc_driver.c')
        key=image_key(r,sha(driver));r['image_key']=key;tasks[key]=r
    images=parallel(list(tasks.items()),lambda t:build(args,t),args.jobs)
    lookup={m['image_key']:m for m in images}
    checks=parallel([(r,lookup[r['image_key']]) for r in rows],lambda t:spike(args,t),args.jobs)
    slots=[]
    for r in rows:
        d=args.out_dir/'tasks'/('fc%04d'%r['task_id']);d.mkdir(parents=True,exist_ok=True)
        m=lookup[r['image_key']]
        for name,source in [('study.elf',args.out_dir/'images'/r['image_key']/'fpga/study.elf'),('study.bin.gz',args.out_dir/'images'/r['image_key']/'study.bin.gz')]:
            dest=d/name
            if dest.exists():dest.unlink()
            os.link(source,dest)
        data=dict(task_id=r['task_id'],row=r,image_key=r['image_key'],binary_sha256=m['binary_sha256'],gzip_sha256=m['gzip_sha256'],
                  manifest=str(args.out_dir/'images'/r['image_key']/'manifest.json'),compressed_binary=str(d/'study.bin.gz'),elf=str(d/'study.elf'),
                  single_kernel=True,dataset=0,spike_measurement_pass=True,fpga_executed=False)
        save(d/'manifest.json',data);slots.append(data)
    save(args.out_dir/'READY.json',dict(status='READY' if len(rows)==191 else 'PILOT_READY',runs=len(rows),unique_images=len(images),
        task_plan_sha256=sha(HERE/'task_plan.json'),drivers_sha256={p.name:sha(p) for p in HERE.glob('measurement*driver.c')},
        compiler_sha256=args.compiler_sha,runtime_hashes=args.runtime_hashes,fpga_elf_audits_pass=len(images),
        measurement_spike_pass=len(checks),tasks=slots,fpga_executed=False,
        verification_limit='Final FPGA ABI ELF audited statically; identical measurement source executed with Spike ABI/runtime. No FPGA execution claimed.'))
    print('READY',len(rows),'runs',len(images),'unique images; NO FPGA EXECUTION',flush=True)


if __name__=='__main__':main()
