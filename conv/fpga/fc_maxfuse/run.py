#!/usr/bin/env python3
"""FC fused dW + momentum-SGD update on all six architectures; per-kernel watchdog."""
import csv, fcntl, hashlib, json, os, re, resource, subprocess, sys, tarfile, time
from pathlib import Path
from collections import Counter
from datetime import datetime
from zoneinfo import ZoneInfo
HERE=Path(__file__).resolve().parent
FPGA=HERE.parent
ROOT=FPGA.parent
FC=ROOT.parent/'fc'
sys.path.insert(0,str(FPGA))
from deploy_uart_jtag import step, XSDB, BASE
from dinput_sweep import program_with_port_retry
ARA=Path('/home/stavros/ara'); A=ARA/'apps'; LLVM=ARA/'install/riscv-llvm/bin'
TAGS=['L2_V1024','L4_V2048','L2_V4096','L4_V8192','L2_V256','L4_V512']
STATE=dict(phase='starting',results=[],timeouts=[],failures=[])
def save():
    STATE['updated']=datetime.now(ZoneInfo('Europe/Athens')).isoformat(timespec='seconds')
    tmp=HERE/'status.tmp';tmp.write_text(json.dumps(STATE,indent=2)+'\n');tmp.replace(HERE/'status.json')
    rows=STATE['results']
    with (HERE/'measurements.csv').open('w') as f:
        w=csv.DictWriter(f,fieldnames=['bitstream','run','variant','result','cycles']);w.writeheader();w.writerows(rows)
def call(args,log,timeout=180,limited=False):
    def limit(): resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
    with Path(log).open('w') as f:
        subprocess.run(list(map(str,args)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout,
                       preexec_fn=limit if limited else None)
def md5(p):return hashlib.md5(Path(p).read_bytes()).hexdigest()
def build():
    STATE['phase']='building';save()
    src=(FC/'unrolled_test/main.c').read_text()
    # Progress stores are outside the measured interval. Phase 1 is kernel execution.
    src=src.replace('int main(void)', '#define PROGRESS ((volatile uint32_t *)0x50000060UL)\n'
        'static void progress(unsigned index,unsigned phase) { PROGRESS[0]=index; PROGRESS[1]=phase; asm volatile("fence" ::: "memory"); }\nint main(void)')
    src=src.replace('    fill_and_reference();','    progress(0,0);\n    fill_and_reference();')
    src=src.replace('        const fc_variant_t *var = &fc_variants[n];',
        '        if ((unsigned)n < PROGRESS[4]) { skipped++; continue; }\n        const fc_variant_t *var = &fc_variants[n];')
    src=src.replace('        poison();','        progress(n,3);\n        poison();\n        progress(n,1);')
    src=src.replace('        int32_t bad = check(var->name);','        progress(n,2);\n        int32_t bad = check(var->name);')
    src=src.replace('    return fails > 254 ? 254 : fails;','    progress(fc_num_variants,4);\n    return fails > 254 ? 254 : fails;')
    assert 'progress(n,2);' in src and 'if ((unsigned)n < PROGRESS[4])' in src
    (HERE/'main.c').write_text(src)
    flags=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','-fuse-ld=lld',
        '--sysroot='+str(ARA/'install/riscv-llvm/riscv64-unknown-elf'),
        '-resource-dir='+str(ARA/'install/riscv-llvm-fp16only-rt/resource-dir'),
        '-L'+str(ARA/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imac/lp64'),
        '-fno-vectorize','-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0',
        '-mno-implicit-float','-mcmodel=medany','-O3','-g','-ffast-math','-fno-common',
        '-fno-builtin-printf','-Wno-unused-command-line-argument','-DFPGA=1',
        '-ffunction-sections','-fdata-sections','-std=gnu99',
        '-I'+str(A/'common'),'-I'+str(FC/'simple'),'-I'+str(FC/'unrolled_test')]
    rt=[A/'common'/x for x in ['crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16']]
    images={}
    for group,dw,nv in [('dwu_maxfuse',2,512)]:
        STATE['building_group']=group;save()
        obj=HERE/'obj'/group;obj.mkdir(parents=True,exist_ok=True)
        sources=[HERE/'main.c',*sorted((FC/group/'unrolled').glob('*.c'))]
        objects=[]
        for source in sources:
            target=obj/(source.stem+'.o');objects.append(target)
            call([LLVM/'clang',*flags,f'-DKIND_DW={dw}',f'-DNV={nv}','-c',source,'-o',target],obj/(source.stem+'.log'),limited=True)
        elf=HERE/(group+'.elf');binary=HERE/(group+'.bin')
        call([LLVM/'clang',*flags,'-o',elf,*rt,*objects,'-static','-nostartfiles',
            ARA/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imac/lp64/libm.a',
            '-Wl,--gc-sections','-T'+str(FPGA/'link.fpga.ld')],obj/'link.log',limited=True)
        call([LLVM/'llvm-objcopy','-O','binary',elf,binary],obj/'copy.log')
        symbols=subprocess.check_output([LLVM/'llvm-nm','-n',elf],text=True)
        sym={p[2]:int(p[0],16) for l in symbols.splitlines() if len(p:=l.split())==3}
        assert sym['_stack_top']==0x5ff00000 and sym['__bss_start']<0x4e000000
        dump=subprocess.check_output([LLVM/'llvm-objdump','--mattr=+v','-d','--no-show-raw-insn',elf],text=True)
        assert not re.search(r'\b(?:fld|fsd|fadd\.d|fmul\.d|fmadd\.d|v[ls][1248]r\.v)\b',dump)
        (obj/'image.dump').write_text(dump)
        images[group]=dict(file=str(binary),md5=md5(binary),bytes=binary.stat().st_size,
            sources={str(s):hashlib.sha256(s.read_bytes()).hexdigest() for s in sources})
        print('BUILT',group,binary.stat().st_size,flush=True)
    (HERE/'images.json').write_text(json.dumps(images,indent=2)+'\n')
    return images
def deploy(images):
    STATE['phase']='deploying';save()
    call(['bash',FPGA/'run_board.sh','console'],HERE/'console.log',30)
    reply=step('echo 1 > /sys/class/gpio/gpio412/value; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; cat /proc/iomem')
    for first,last in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',reply,re.M):
        assert not (int(first,16)<0x4f000000 and int(last,16)>=BASE)
    helper=FPGA/'memread'
    if md5(helper)+'  /tmp/conv_memread' not in step('md5sum /tmp/conv_memread 2>/dev/null'):
        step(': > /tmp/conv_memread')
        data=helper.read_bytes()
        for start in range(0,len(data),40):
            octal=''.join('\\\\%03o'%b for b in data[start:start+40])
            step("printf '"+octal+"' >> /tmp/conv_memread")
        assert md5(helper)+'  /tmp/conv_memread' in step('md5sum /tmp/conv_memread')
        step('chmod 700 /tmp/conv_memread')
    # Use the unchanged loader via its established temporary alignment wrapper.
    original=step('echo PREP_BEGIN; cat /mnt/sd/k4_app_prep.sh; echo PREP_END')
    prep=re.search(r'^PREP_BEGIN\n(.*?)^PREP_END$',original,re.M|re.S)[1]
    assert prep.count('/mnt/sd/load "$BIN"')==1
    (HERE/'prep.sh').write_text(prep.replace('/mnt/sd/load "$BIN"','sh /mnt/sd/conv/fc_maxfuse/load_aligned.sh "$BIN"'))
    package=HERE/'package.tar.gz'
    with tarfile.open(package,'w:gz') as tar:
        for g in images:tar.add(HERE/(g+'.bin'),arcname=g+'.bin')
        tar.add(HERE/'prep.sh',arcname='prep.sh');tar.add(FPGA/'load_aligned.sh',arcname='load_aligned.sh')
        tar.add(HERE/'watch.sh',arcname='watch.sh')
    data=package.read_bytes();assert len(data)<12<<20
    payload=HERE/'payload.bin';payload.write_bytes(data+bytes(-len(data)%4))
    tcl=HERE/'transfer.tcl';tcl.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {name =~ "PSU"}\n'+f'mwr -force -bin -file {{{payload}}} 0x{BASE:X} {payload.stat().st_size//4}\ndisconnect\n')
    call([XSDB,'-no-ini',tcl],HERE/'transfer.log',240)
    reply=step(f'/tmp/conv_memread 0x{BASE:X} {len(data)} > /tmp/fc_maxfuse.tar.gz; md5sum /tmp/fc_maxfuse.tar.gz',60)
    assert md5(package)+'  /tmp/fc_maxfuse.tar.gz' in reply
    reply=step('mkdir -p /mnt/sd/conv/fc_maxfuse /mnt/sd/conv/results; tar -xzf /tmp/fc_maxfuse.tar.gz -C /mnt/sd/conv/fc_maxfuse; echo EXTRACT=$?; sync',60)
    assert '\nEXTRACT=0\n' in reply
    for g,image in images.items():
        assert image['md5']+'  /mnt/sd/conv/fc_maxfuse/'+g+'.bin' in step('md5sum /mnt/sd/conv/fc_maxfuse/'+g+'.bin')
def run(images,rows):
    STATE['phase']='running';save()
    for tag in TAGS:
        for group in images:
            expected=[r for r in rows if r['bitstream']==tag and r['run']==group]
            if not expected:continue
            completed={r['variant'] for r in STATE['results']+STATE['timeouts'] if r.get('bitstream')==tag and r.get('run')==group}
            remaining=[r for r in expected if r['variant'] not in completed]
            if not remaining:continue
            table_names=re.findall(r'\{"([^"]+)"',(FC/group/'unrolled/table.c').read_text())
            start=min(table_names.index(r['variant']) for r in remaining)
            while start<52:
                directory=HERE/f'{tag}_{group}_{start}'
                retry=0
                while directory.exists():
                    retry+=1;directory=HERE/f'{tag}_{group}_{start}_retry{retry}'
                directory.mkdir(exist_ok=False)
                STATE.update(bitstream=tag,group=group,start_index=start);save()
                program_with_port_retry(tag,directory)
                remote='/mnt/sd/conv/fc_maxfuse/'+group+'.bin'
                reply=step(f'sh /mnt/sd/conv/fc_maxfuse/prep.sh {remote} > /tmp/fc_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/fc_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',60)
                assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
                # Verify loaded image and clear per-run diagnostics while reset is asserted.
                # The established read helper accepts at most 16 MiB per call.
                # Hash the concatenation to verify the entire 30 MiB fused image.
                reads=[f'/tmp/conv_memread 0x{0x40000000+off:X} {min(16<<20,images[group]["bytes"]-off)}'
                    for off in range(0,images[group]['bytes'],16<<20)]
                assert images[group]['md5'] in step('( '+ '; '.join(reads)+' ) | md5sum',60)
                step(f'devmem 0x50000050 32 0; devmem 0x50000060 32 0; devmem 0x50000064 32 0; devmem 0x50000070 32 {start}')
                name=f'fc_{group}_{start}';stem=tag+'_'+name
                reply=step(f'sh /mnt/sd/conv/fc_maxfuse/watch.sh /mnt/sd/conv/results/{stem}.txt',1800)
                (directory/'board.log').write_text(reply)
                call([sys.executable,FPGA/'fetch_results.py',tag,name],directory/'fetch.log',90)
                raw=(FPGA/'results'/(stem+'.txt')).read_text();(directory/'result.txt').write_text(raw)
                assert f'VLEN={tag.split("_V")[1]} ' in raw
                found=re.findall(r'^(u\d+_m\d+_db) (PASS|FAIL) (\d+)$',raw,re.M)
                allowed={r['variant'] for r in expected}
                for variant,result,cycles in found:
                    assert variant in allowed
                    key=(tag,group,variant)
                    assert not any((r['bitstream'],r['run'],r['variant'])==key for r in STATE['results'])
                    item=dict(bitstream=tag,run=group,variant=variant,result=result,cycles=int(cycles));STATE['results'].append(item)
                    if result=='FAIL':STATE['failures'].append(item)
                timeout=re.search(r'^FC_TIMEOUT index=(\d+) phase=(\d+)$',reply,re.M)
                trap='FC_TRAP' in reply
                if timeout or trap:
                    assert timeout,'Trap requires inspection'
                    index,phase=map(int,timeout.groups())
                    names=re.findall(r'\{"([^"]+)"', (FC/group/'unrolled/table.c').read_text())
                    record=dict(bitstream=tag,run=group,index=index,phase=phase,variant=names[index] if index<len(names) else None)
                    STATE['timeouts'].append(record);save();print('TIMEOUT',json.dumps(record),flush=True)
                    assert phase==1,'Initialization/check timeout requires inspection'
                    start=index+1
                else:
                    assert 'FC_DONE' in reply and re.search(r'^sentinel 0x0+$',raw,re.M),raw[-1000:]
                    start=52
                save();print('PROGRESS',len(STATE['results']),'/',len(rows),'timeouts',len(STATE['timeouts']),flush=True)
    STATE['phase']='finished';save()
    attempted={(r['bitstream'],r['run'],r['variant']) for r in STATE['results']+STATE['timeouts']}
    assert attempted=={(r['bitstream'],r['run'],r['variant']) for r in rows}
def main():
    lock=(FPGA/'logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    resume='--resume' in sys.argv
    if resume:STATE.update(json.loads((HERE/'status.json').read_text()))
    rows=[r for r in csv.DictReader((FC/'run_list.csv').open()) if r['bitstream'] in TAGS and r['run']=='dwu_maxfuse']
    assert len(rows)==302 and all(r['run']=='dwu_maxfuse' for r in rows)
    with (HERE/'run_list.csv').open('w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    STATE.update(pid=os.getpid(),expected=302,tags=TAGS);save()
    try:
        if resume:
            images=json.loads((HERE/'images.json').read_text())
            for image in images.values():
                assert md5(image['file'])==image['md5']
                for source,digest in image['sources'].items():assert hashlib.sha256(Path(source).read_bytes()).hexdigest()==digest
            STATE.pop('error',None);save()
        else:images=build()
        call([sys.executable,FPGA/'ensure_xilinx_servers.py'],HERE/'servers.log',90)
        if not resume:deploy(images)
        run(images,rows)
    except BaseException as exc:
        STATE.update(phase='error',error=repr(exc));save();raise
if __name__=='__main__':main()
