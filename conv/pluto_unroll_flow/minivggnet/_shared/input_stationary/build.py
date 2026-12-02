#!/usr/bin/env python3
"""Build isolated FP32 IS images, 1 FPGA dataset, no board/SD/Spike access."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from concurrent.futures import ThreadPoolExecutor
from collections import defaultdict
import hashlib, json, re, struct; from workspace_paths import subprocess
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run as heavy_run
import harness
ARA=_ws.resource(__import__('pathlib').Path.home()/'ara')
CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang');OBJCOPY=_ws.resource(CC.with_name('llvm-objcopy'));OBJDUMP=_ws.resource(CC.with_name('llvm-objdump'))
SYSROOT=_ws.resource(ARA/'install/riscv-llvm/riscv64-unknown-elf')

def inspect_image(elf,binary,rows,variant):
    symbols={}
    for line in subprocess.check_output([str(_ws.resource(CC.with_name('llvm-nm'))),'-S',str(elf)],text=True).splitlines():
        fields=line.split()
        if len(fields)==4:symbols[fields[3]]=(int(fields[0],16),int(fields[1],16))
        elif len(fields)==3:symbols[fields[2]]=(int(fields[0],16),0)
    assert symbols['_stack_top'][0]==0x5FF00000
    data=binary.read_bytes();base=0x40000000
    prefix='dse_pluto_' if variant=='nchw' else 'dse_'
    table_name=prefix+'kernels';count_name='dse_num_pluto_kernels' if variant=='nchw' else 'dse_num_kernels';stride=48 if variant=='nchw' else 32
    address,size=symbols[table_name];count_address,_=symbols[count_name]
    count=struct.unpack_from('<I',data,count_address-base)[0]
    assert count==len(rows) and size==count*stride
    entries=[]
    for i,row in enumerate(rows):
        raw=data[address-base+i*stride:address-base+(i+1)*stride]
        pointer,function=struct.unpack_from('<QQ',raw);start=pointer-base
        name=data[start:data.index(b'\0',start)].decode('ascii')
        assert name==row['kernel'] and function==symbols['dse_'+name][0]
        lmul=struct.unpack_from('<I',raw,16)[0]
        maxavl=struct.unpack_from('<I',raw,44 if variant=='nchw' else 20)[0]
        mode=struct.unpack_from('<I',raw,40 if variant=='nchw' else 28)[0]
        assert lmul==row['lmul'] and maxavl==row['max_avl'] and mode==(row['mode']==('sl' if variant=='nchw' else 'db'))
        entries.append(dict(kernel=name,function_address=function,lmul=lmul,max_avl=maxavl,raw_hex=raw.hex()))
    if variant=='nchw':
        assert struct.unpack_from('<I',data,symbols['dse_num_gen_kernels'][0]-base)[0]==0
    return dict(table=table_name,address=address,count_address=count_address,stride=stride,count=count,entries=entries)

def main():
    mf=_ws.resource(_workspace_root / 'experiments/input_stationary/manifest.json');manifest=json.loads(mf.read_text());rows=manifest['kernels']
    assert not manifest['requires_host_validation']
    assert hashlib.sha256((_ws.resource(ROOT/manifest['host_validation']['path'])).read_bytes()).hexdigest()==manifest['host_validation']['sha256']
    checked=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/host_validation.json')).read_text());checks=checked['kernels']
    assert {128,256,512,1024,8192} <= set(checked['vlens'])
    assert {(r['variant'],r['kernel'],r['source_sha256'],v) for r in rows for v in checked['vlens']}=={(r['variant'],r['kernel'],r['source_sha256'],r['vlen']) for r in checks if r['result']=='PASS' and r['datasets']==2 and r['first_output_read_initialized'] and r['every_output_written']}
    source_pool_count=len(rows)
    targets={m[0]:int(m[1]) for p in _ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/bitstreams'), '*.bit') if (m:=re.search(r'L\d+_V(\d+)',p.name))}
    assert len(targets)==6
    omitted=[r for r in rows if r['lmul']>1 and all(v//32*(r['lmul']//2)>=r['max_avl'] for v in targets.values())]
    omitted_names={r['kernel'] for r in omitted}
    rows=[r for r in rows if r['kernel'] not in omitted_names]
    (_ws.resource(_workspace_root / 'experiments/input_stationary/fpga_exclusions.json')).write_text(json.dumps([dict(variant=r['variant'],group=r['group'],kernel=r['kernel'],source_sha256=r['source_sha256'],lmul=r['lmul'],max_avl=r['max_avl'],status='NOT_BUILT_ALWAYS_SKIP',skip_on=sorted(targets),reason='no VL gain over preceding LMUL on any available bitstream; source retained and fully host-validated') for r in omitted],indent=2)+'\n')
    flags=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','-fuse-ld=lld',f'--sysroot={SYSROOT}',f'-resource-dir={ARA}/install/riscv-llvm-fp16only-rt/resource-dir',f'-L{SYSROOT}/lib/rv64imac/lp64','-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',f'-I{ARA}/apps/common','-O3','-g','-fno-fast-math','-ffp-contract=off','-fno-common','-fno-builtin-printf','-Wall','-Wextra','-Wno-unused-command-line-argument','-DFPGA=1','-DNUM_DATA=1','-ffunction-sections','-fdata-sections','-std=gnu99','-DSEW=32']
    runtime=[_ws.resource(_ws.resource(ARA/'apps/common')/x) for x in ('crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16')]
    link=['-static','-nostartfiles',str(_ws.resource(SYSROOT/'lib/rv64imac/lp64/libm.a')),'-Wl,--gc-sections','-T'+str(_ws.resource(_workspace_root / 'tools/fpga/link.fpga.ld'))]
    groups=defaultdict(list)
    for row in rows:groups[row['variant'],row['group']].append(row)
    images=[];audits=[];tables=[]
    for (v,group),rr in groups.items():
        root=ROOTS[v];layer=rr[0]['layer'];b=rr[0]['block'];c,p,ref=LAYERS[layer];inc=harness.prepare(v,layer,b)
        obj=_ws.resource(_ws.resource(root/'obj')/group);obj.mkdir(parents=True,exist_ok=True);out=_ws.resource(root/'bin');out.mkdir(exist_ok=True)
        defs=[f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={b or 1}',f'-DREF_CHECKSUM={ref}','-I'+str(inc)]
        def compile_one(source):
            target=_ws.resource(obj/(source.stem+'.o'));command=[str(CC),*flags,*defs,'-c',str(source),'-o',str(target)]
            key=hashlib.sha256(source.read_bytes()+json.dumps(command).encode()).hexdigest();stamp=_ws.resource(target.with_suffix('.sha256'))
            if not target.exists() or not stamp.exists() or stamp.read_text()!=key:
                with _ws.resource(target.with_suffix('.log')).open('w') as f:heavy_run(command,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
                stamp.write_text(key)
            return target
        for r in rr:assert hashlib.sha256((_ws.resource(ROOT/r['source'])).read_bytes()).hexdigest()==r['source_sha256']
        with ThreadPoolExecutor(2) as pool:list(pool.map(compile_one,[_ws.resource(inc/'main.c')]+[_ws.resource(ROOT/r['source']) for r in rr]))
        for row in rr:
            disasm=subprocess.check_output([str(OBJDUMP),'--mattr=+v,+d','-d',str(_ws.resource(obj/(row['kernel']+'.o')))],text=True)
            fp_spills=len(re.findall(r'\s(?:flw|fsw)\s+[^\n]*\(sp\)',disasm))
            audits.append(dict(variant=v,kernel=row['kernel'],scalar_fp_stack_instructions=fp_spills,object_sha256=hashlib.sha256((_ws.resource(obj/(row['kernel']+'.o'))).read_bytes()).hexdigest()))
        for index,offset in enumerate(range(0,len(rr),160)):
            batch=rr[offset:offset+160];name=f'is_{v}_{group}_batch{index}'
            t=_ws.resource(obj/f'table_{index}.c');t.write_text(harness.table(batch,v));compile_one(t)
            elf=_ws.resource(out/(name+'.elf'));binary=_ws.resource(out/(name+'.fpga.bin'))
            command=[str(CC),*flags,'-o',str(elf),*map(str,runtime),str(_ws.resource(obj/'main.o')),str(_ws.resource(t.with_suffix('.o'))),*[str(_ws.resource(obj/(r['kernel']+'.o'))) for r in batch],*link]
            with (_ws.resource(out/(name+'.link.log'))).open('w') as f:heavy_run(command,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=120)
            subprocess.run([str(OBJCOPY),'-O','binary',str(elf),str(binary)],check=True)
            tables.append(dict(image=name,**inspect_image(elf,binary,batch,v)))
            disasm=subprocess.check_output([str(OBJDUMP),'--mattr=+v,+d','-d',str(elf)],text=True)
            if re.search(r'\s(fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s',disasm):raise RuntimeError('Unexpected double instruction: '+name)
            images.append(dict(name=name,variant=v,group=group,count=len(batch),datasets=1,kernels=[r['kernel'] for r in batch],path=str(_ws.relative(binary, ROOT)),bytes=binary.stat().st_size,md5=hashlib.md5(binary.read_bytes()).hexdigest(),sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),main_sha256=hashlib.sha256((_ws.resource(inc/'main.c')).read_bytes()).hexdigest(),link_command=command))
            print('BUILT',name,len(batch),binary.stat().st_size,flush=True)
    (_ws.resource(_workspace_root / 'experiments/input_stationary/binary_audit.json')).write_text(json.dumps(audits,indent=2)+'\n')
    (_ws.resource(_workspace_root / 'experiments/input_stationary/image_tables.json')).write_text(json.dumps(tables,indent=2)+'\n')
    (_ws.resource(_workspace_root / 'experiments/input_stationary/catalog.json')).write_text(json.dumps(dict(fpga_run=False,deployed=False,datasets=1,source_pool_kernels=source_pool_count,compiled_kernels=len(rows),always_skip_not_built=len(omitted),target_vlens=targets,flags=flags,stack='0x5FF00000',images=images),indent=2)+'\n')
    print('COMPLETE',len(images),'isolated images; NOT deployed',flush=True)
if __name__=='__main__':main()
