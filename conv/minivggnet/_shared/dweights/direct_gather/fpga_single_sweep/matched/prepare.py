#!/usr/bin/env python3
"""Offline single-image gather-dWeights builder, adapted from the FC sweep.
Run on coroni. Native independent references, both ABIs, linked ELF/runtime
audits and final-source Spike validation precede READY. No board access.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import copy
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[6]
SHARED=HERE.parent.parent
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def save(p,data):
    p=Path(p);p.parent.mkdir(parents=True,exist_ok=True)
    tmp=p.with_suffix(p.suffix+'.tmp');tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(p)
def call(cmd,log,timeout=1200):
    with Path(log).open('w') as f:
        subprocess.run(['prlimit','--as=2147483648','--',*map(str,cmd)],stdout=f,stderr=subprocess.STDOUT,timeout=timeout,check=True)
def flags(a,spike):
    out=['-march=rv64gcv_zfh_zvfh' if spike else '-march=rv64imafc_zve64f',
         '-mabi=lp64d' if spike else '-mabi=lp64','-mno-relax',
         '--sysroot='+str(a.ara_root/'install/riscv-llvm/riscv64-unknown-elf'),
         '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
         '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',
         '-O3','-fno-fast-math','-ffp-contract=off','-fno-common','-fno-builtin-printf',
         '-ffunction-sections','-fdata-sections','-std=gnu99','-Wno-unused-command-line-argument',
         '-I'+str(a.fpga_runtime/'include'),'-I'+str(SHARED),'-DSPIKE=1' if spike else '-DFPGA=1']
    if not spike:out+=['-resource-dir='+str(a.fpga_runtime/'resource-dir')]
    return out
def runtime(a,spike):
    if spike:
        return [a.spike_runtime/x for x in ['crt.S.o.spike','syscalls.c.o.spike','util.c.o.spike','printf.c.o.spike','serial.c.o.spike']],a.spike_runtime/'test.ld',[
            '-L'+str(a.ara_root/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm']
    return [a.fpga_runtime/x for x in ['crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16']],a.fpga_runtime/'link.fpga.ld',[
        a.fpga_runtime/'libm.a',a.fpga_runtime/'resource-dir/lib/libclang_rt.builtins-riscv64.a']
def options(a,row,spike):return flags(a,spike)+[f'-D{x}={row[x]}' for x in ('C','K','H','W')]+['-DENTRY='+row['entry']]

def reference(a,row):
    d=a.out_dir/'references'/row['layer'];d.mkdir(parents=True,exist_ok=True)
    defines=[f'-D{x}={row[x]}' for x in ('C','K','H','W')]
    call(['gcc','-O3','-fno-fast-math','-ffp-contract=off','-DREFERENCE=1','-I'+str(SHARED),*defines,HERE/'measurement_driver.c','-o',d/'native'],d/'native_build.log')
    with (d/'expected.bin').open('wb') as f:subprocess.run([str(d/'native')],stdout=f,check=True,timeout=300)
    assert (d/'expected.bin').read_bytes()==(HERE/'expected'/f'{row["layer"]}.bin').read_bytes(),'Independent oracle mismatch'
    assembly=d/'expected.S'
    assembly.write_text('.section .rodata\n.balign 128\n.global expected\n.type expected,@object\nexpected:\n.incbin "'+str(d/'expected.bin')+'"\n.size expected, .-expected\n')
    for mode in ('fpga','spike'):
        call([a.cc,*flags(a,mode=='spike'),'-c',assembly,'-o',d/(mode+'.o')],d/(mode+'.log'))
    print('REFERENCE_PASS',row['layer'],flush=True)

def symbols(a,elf):
    text=subprocess.check_output([str(a.llvm/'llvm-nm'),'-n','-S','--defined-only',str(elf)],text=True)
    result={}
    for line in text.splitlines():
        fields=line.split()
        if len(fields)==4:result[fields[3]]=(int(fields[0],16),int(fields[1],16))
        elif len(fields)==3:result[fields[2]]=(int(fields[0],16),0)
    return result
def instructions(elf,syms,name):
    data=elf.read_bytes();assert data[:6]==b'\x7fELF\x02\x01'
    shoff=struct.unpack_from('<Q',data,40)[0];entsize,count=struct.unpack_from('<HH',data,58)
    address,size=syms[name]
    for n in range(count):
        _,kind,flg,addr,off,length,*_=struct.unpack_from('<IIQQQQIIQQ',data,shoff+n*entsize)
        if kind==1 and addr<=address and address+size<=addr+length:
            code=data[off+address-addr:off+address-addr+size];break
    else:raise ValueError('Missing function bytes')
    result=[];i=0
    while i<len(code):
        word=int.from_bytes(code[i:i+2],'little');length=4 if word&3==3 else 2
        result.append((address+i,int.from_bytes(code[i:i+length],'little'),length));i+=length
    return result
def signed(x,b):return x-(1<<b) if x&(1<<(b-1)) else x
def calls(ins,target):
    found=[]
    for j,(pc,word,length) in enumerate(ins):
        if length==4 and word&0x7f==0x67 and j:
            prev,p,plen=ins[j-1]
            if plen==4 and p&0x7f==0x17 and (p>>7)&31==(word>>15)&31:
                address=(prev+signed(p&0xfffff000,32)+signed(word>>20,12))&~1
                if address==target:found.append(pc)
        if length==4 and word&0x7f==0x6f:
            imm=((word>>31)<<20)|(((word>>21)&1023)<<1)|(((word>>20)&1)<<11)|(((word>>12)&255)<<12)
            if pc+signed(imm,21)==target:found.append(pc)
    return found
def audit(a,elf,row,binary):
    syms=symbols(a,elf)
    assert syms['_start'][0]==0x40000000 and syms['_stack_top'][0]==0x5ff00000
    assert syms['eoc_address_reg'][0]==0x5ffff010
    n,c,k,h,w=32,row['C'],row['K'],row['H'],row['W']
    sizes={'dense_x':n*c*h*w*4,'dense_dy':n*k*h*w*4,'padded_x':n*c*(h+2)*(w+2)*4,
           'gather_offsets':h*w*c*9*4,'dweights':k*c*9*4}
    bss,end=syms['__bss_start'][0],syms['timer'][0]
    assert 0x40000000<bss<end<0x4e000000
    for name,size in sizes.items():
        address,actual=syms[name]
        assert size==actual and address%128==0 and bss<=address and address+size<=end,(name,syms[name],size)
    assert syms['expected'][1]==sizes['dweights']
    candidates=[name for name in syms if re.match(r'conv[12]_[12]_dweights_v',name)]
    assert candidates==[row['entry']],candidates
    ins=instructions(elf,syms,'main');cycles=[]
    for j,(pc,word,length) in enumerate(ins):
        if length==4 and word&0x7f==0x73 and (word>>20)&0xfff==0xc00:
            assert j and ins[j-1][1]&0x7f==0x0f,'Timer missing fence'
            cycles.append(pc)
    wrappers=calls(ins,syms['run_layer'][0]);kernel_calls=calls(instructions(elf,syms,'run_layer'),syms[row['entry']][0])
    assert len(cycles)==2 and len(wrappers)==1 and cycles[0]<wrappers[0]<cycles[1]
    assert len(kernel_calls)==1
    with binary.open('rb') as f:
        for region in json.loads((HERE/'runtime_contract.json').read_text())['regions']:
            f.seek(region['address']-0x40000000);assert f.read(len(bytes.fromhex(region['bytes_hex'])))==bytes.fromhex(region['bytes_hex']),region['name']
    return dict(buffers={name:dict(address=syms[name][0],bytes=size) for name,size in sizes.items()},
                bss_start=bss,bss_end=end,timer_reads=cycles,wrapper_call=wrappers[0],kernel_call=kernel_calls[0],runtime_contract_pass=True)

def build(a,row):
    d=a.out_dir/'tasks'/f'g{row["task_id"]:04d}';d.mkdir(parents=True,exist_ok=True)
    source=ROOT/row['source'];assert sha(source)==row['rvv_sha256']
    inputs={'source':sha(source),'driver':sha(HERE/'measurement_driver.c'),'scalar':sha(SHARED/'scalar.c'),
            'scalar_header':sha(SHARED/'scalar.h'),'offset_builder':sha(SHARED/'offsets_rvv.c'),
            'expected':sha(a.out_dir/'references'/row['layer']/'expected.bin'),
            'compiler':sha(a.cc),'runtime':a.runtime_hashes,
            'flags':{mode:options(a,row,mode=='spike') for mode in ('fpga','spike')}}
    final=d/'manifest.json'
    if final.exists():
        old=json.loads(final.read_text())
        if old['inputs']==inputs and sha(d/'study.bin.gz')==old['gzip_sha256']:
            print('REUSE',row['task_id'],flush=True);return old
    for mode in ('fpga','spike'):
        folder=d/mode;folder.mkdir(exist_ok=True);opts=options(a,row,mode=='spike')
        objects=[]
        for name,src in [('kernel',source),('driver',HERE/'measurement_driver.c'),('scalar',SHARED/'scalar.c'),('offsets',SHARED/'offsets_rvv.c')]:
            obj=folder/(name+'.o');call([a.cc,*opts,'-c',src,'-o',obj],folder/(name+'.log'));objects.append(obj)
        rt,ld,libs=runtime(a,mode=='spike');elf=folder/'study.elf'
        call([a.cc,*opts,'-fuse-ld=lld',*rt,*objects,a.out_dir/'references'/row['layer']/(mode+'.o'),
              '-static','-nostartfiles','-nostdlib','-Wl,--gc-sections','-Wl,-Map='+str(folder/'study.map'),'-T'+str(ld),*libs,'-o',elf],folder/'link.log')
        call([a.llvm/'llvm-objdump','-d','--disassemble-symbols=main,run_layer',elf],folder/'main.asm')
    binary=d/'study.bin';call([a.llvm/'llvm-objcopy','-O','binary',d/'fpga/study.elf',binary],d/'objcopy.log')
    checked=audit(a,d/'fpga/study.elf',row,binary)
    with binary.open('rb') as src,gzip.open(d/'study.bin.gz','wb',compresslevel=3) as out:shutil.copyfileobj(src,out)
    log=d/'spike_result.log'
    call([a.ara_root/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',
          f'--varch=vlen:{row["vlen"]},elen:64',d/'spike/study.elf'],log,1800)
    text=log.read_text().replace('\r','')
    records=re.findall(r'^RESULT kernel=0 data=0 total=(\d+) outputs=(\d+) bad=(\d+)$',text,re.M)
    assert len(records)==1 and int(records[0][1])==row['outputs'] and records[0][2]=='0' and 'CHECK PASS' in text,log
    result=dict(task_id=row['task_id'],row=row,image_key=f'g{row["task_id"]:04d}',inputs=inputs,
                binary_sha256=sha(binary),gzip_sha256=sha(d/'study.bin.gz'),elf_sha256=sha(d/'fpga/study.elf'),
                compressed_binary=str(d/'study.bin.gz'),elf=str(d/'fpga/study.elf'),
                manifest=str(final),binary_bytes=binary.stat().st_size,
                single_kernel=True,dataset=0,spike_measurement_pass=True,
                spike_result_sha256=sha(log),elf_audit=checked,fpga_executed=False)
    save(final,result);print('READY_IMAGE',row['task_id'],row['layer'],row['bitstream'],flush=True)
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--ara-root',type=Path,required=True)
    p.add_argument('--fpga-runtime',type=Path,required=True)
    p.add_argument('--spike-runtime',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=20)
    a=p.parse_args();assert 1<=a.jobs<=30
    for key in ('out_dir','ara_root','fpga_runtime','spike_runtime'):setattr(a,key,getattr(a,key).resolve())
    a.llvm=a.ara_root/'install/riscv-llvm/bin';a.cc=a.llvm/'clang'
    os.environ['PATH']=str(a.ara_root/'install/riscv-isa-sim/bin')+os.pathsep+os.environ.get('PATH','')
    a.out_dir.mkdir(parents=True,exist_ok=True)
    a.runtime_hashes={str(p):sha(p) for folder in (a.fpga_runtime,a.spike_runtime) for p in folder.rglob('*') if p.is_file()}
    rows=json.loads((HERE/'task_plan.json').read_text())['runs']
    unique={r['layer']:r for r in rows}
    with ThreadPoolExecutor(max_workers=min(4,a.jobs)) as pool:list(pool.map(lambda r:reference(a,r),unique.values()))
    unique_images={}
    for row in rows:unique_images.setdefault((row['source'],row['vlen']),row)
    with ThreadPoolExecutor(max_workers=a.jobs) as pool:built=list(pool.map(lambda r:build(a,r),unique_images.values()))
    lookup={(t['row']['source'],t['row']['vlen']):t for t in built}
    tasks=[]
    for row in rows:
        task=copy.deepcopy(lookup[(row['source'],row['vlen'])]);task.update(task_id=row['task_id'],row=row);tasks.append(task)
    ready=dict(status='READY',runs=len(tasks),tasks=tasks,timeout_seconds=60,
               timeout_policy='no retry; reprogram after five consecutive timeouts',
               task_plan_sha256=sha(HERE/'task_plan.json'),driver_sha256=sha(HERE/'measurement_driver.c'),
               runtime_contract_sha256=sha(HERE/'runtime_contract.json'),fpga_executed=False)
    save(a.out_dir/'READY.json',ready)
    print('READY',len(tasks),flush=True)

if __name__=='__main__':main()
