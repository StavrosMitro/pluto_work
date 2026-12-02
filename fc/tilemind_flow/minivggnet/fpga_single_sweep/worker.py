#!/usr/bin/env python3
"""Single-kernel FC FPGA worker. Default is OFFLINE dry-run; --execute enables board I/O.

One global FPGA controller lock; 8 seconds per executable, no timeout retry;
reprogram after five consecutive timeouts. No build path.
"""
import argparse
import csv
from datetime import datetime, timezone
import fcntl
import gzip
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tarfile
import uuid

ROOT=next(p for p in Path(__file__).resolve().parents if (p/'.workspace-root').exists())
HERE=Path(__file__).resolve().parent
HELPERS=ROOT/'conv/flat_compaction_exploration'
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096']


def sha(path):return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def md5(path):return hashlib.md5(Path(path).read_bytes()).hexdigest()
def now():return datetime.now(timezone.utc).isoformat()
def save(path,obj):
    path=Path(path);path.parent.mkdir(parents=True,exist_ok=True)
    temp=path.with_suffix(path.suffix+'.tmp');temp.write_text(json.dumps(obj,indent=2,ensure_ascii=False)+'\n');temp.replace(path)


def classify(text,outputs):
    records=re.findall(r'^RESULT kernel=(\d+) data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',text,re.M)
    trap=re.search(r'^trap_flag 0x([0-9a-fA-F]+)$',text,re.M)
    if trap and int(trap[1],16):status='TRAP'
    elif 'still running/hung' in text:status='TIMEOUT'
    elif 'CHECK FAIL' in text or any(int(x[4]) for x in records):status='NUMERICAL_FAIL'
    elif ('POLL_DONE' in text and re.search(r'^sentinel 0x0+$',text,re.M) and
          'CHECK PASS' in text and len(records)==1 and records[0][:2]==('0','0') and
          int(records[0][3])==outputs and records[0][4]=='0'):status='PASS'
    else:status='INCOMPLETE'
    return dict(result=status,records=records)


def outputs(row):
    if row['operation']=='update':return 4096*512
    inp,out=(4096,512) if row['layer']=='fc1' else (512,100)
    return (32 if row['operation']=='fwd' else inp)*out


def selection(ready,ids=None):
    assert ready['status']=='READY' and ready['runs']==191
    assert sha(Path(__file__))==ready['worker_sha256'],'worker changed after readiness'
    for path,h in ready['board_helper_hashes'].items():assert sha(ROOT/path)==h,'board helper changed: '+path
    assert sha(HERE/'task_plan.json')==ready['task_plan_sha256'],'task plan changed after build'
    for name,h in ready['drivers_sha256'].items():assert sha(HERE/name)==h,'driver changed after build'
    assert set(ready.get('bitstream_inventory',{}))==set(TAGS),'Missing pinned bitstream inventory'
    for tag,info in ready['bitstream_inventory'].items():
        assert sha(Path(info['path']))==info['sha256'],'Bitstream changed: '+tag
    tasks=ready['tasks']
    assert len(tasks)==191 and len({t['task_id'] for t in tasks})==191
    for t in tasks:
        r=t['row'];base=ROOT/'fc/tilemind_flow/minivggnet/history'/r['layer']
        path=(base/'update/rvv' if r['operation']=='update' else base)/r['source']
        assert sha(path)==r['rvv_sha256'],path
        if r['operation']=='update':assert sha(path.parent.parent/'common.h')==r['common_sha256']
        assert t['spike_measurement_pass'] and t['dataset']==0 and t['single_kernel']
        assert r['bitstream'] in TAGS
    if ids is not None:
        assert set(ids)<={t['task_id'] for t in tasks}
        tasks=[t for t in tasks if t['task_id'] in ids]
    return sorted(tasks,key=lambda t:(TAGS.index(t['row']['bitstream']),t['task_id']))


class Board:
    def __init__(self,out,inventory=None):
        self.out=out;self.current_tag=None;self.epoch=0;self.bitstreams={}
        for tag in TAGS:
            paths=sorted((ROOT/'artifacts/conv/fpga/bitstreams').glob('cheshire_top_xilinx_'+tag+'_LLC2M_FPUS_*.bit'))
            assert paths,'Missing bitstream '+tag
            self.bitstreams[tag]=dict(path=str(paths[-1]),sha256=sha(paths[-1]))
            if inventory is not None:
                assert all(self.bitstreams[tag][k]==inventory[tag][k] for k in ('path','sha256')),'Selected bitstream differs from readiness inventory'
        sys.path.insert(0,str(ROOT/'tools/fpga'))
        from probe_flat import board_step
        self.board_step=board_step

    def step(self,command,timeout=30):
        token='FC_DONE_'+uuid.uuid4().hex
        marker="printf '\\n%s%s\\n' '"+token[:len(token)//2]+"' '"+token[len(token)//2:]+"'"
        return self.board_step('echo; '+command+'; '+marker,token,timeout)

    def call(self,command,log,timeout=180):
        with Path(log).open('w') as f:
            subprocess.run(list(map(str,command)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)

    def initialize(self):
        self.call([sys.executable,HELPERS/'ensure_xilinx_servers.py'],self.out/'servers.log',90)
        self.call(['bash',HELPERS/'board_helper.sh','console'],self.out/'console.log',30)
        text=self.step('stty -echo; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; test -d /sys/class/gpio/gpio412 || echo 412 > /sys/class/gpio/export; echo out > /sys/class/gpio/gpio412/direction; echo 1 > /sys/class/gpio/gpio412/value; cat /proc/iomem')
        for a,b in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',text,re.M):
            assert not(int(a,16)<0x4f000000 and int(b,16)>=0x4e000000),'Transfer area belongs to Linux RAM'
        helper=ROOT/'experiments/fpga/memread'
        if md5(helper) not in self.step('md5sum /tmp/conv_memread 2>/dev/null'):
            self.step(': > /tmp/conv_memread');data=helper.read_bytes()
            for i in range(0,len(data),40):
                self.step("printf '"+''.join('\\\\%03o'%b for b in data[i:i+40])+"' >> /tmp/conv_memread")
            assert md5(helper) in self.step('md5sum /tmp/conv_memread')
            self.step('chmod 700 /tmp/conv_memread')

    def stage(self,task,d):
        compressed=d/'study.bin.gz'
        self.call(['rsync','-az','coroni:'+task['compressed_binary'],compressed],d/'fetch.log')
        assert sha(compressed)==task['gzip_sha256']
        binary=d/'study.bin'
        with gzip.open(compressed,'rb') as f,binary.open('wb') as out:shutil.copyfileobj(f,out)
        assert sha(binary)==task['binary_sha256']
        self.step('echo 1 > /sys/class/gpio/gpio412/value')
        package=d/'package.tar.gz'
        with tarfile.open(package,'w:gz') as tar:tar.add(binary,arcname='study.bin')
        data=package.read_bytes();assert len(data)<12<<20
        payload=d/'payload.bin';payload.write_bytes(data+bytes(-len(data)%4))
        tcl=d/'transfer.tcl'
        tcl.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {name =~ "PSU"}\n'+
                       'mwr -force -bin -file {'+str(payload)+'} 0x4E000000 '+str(payload.stat().st_size//4)+'\ndisconnect\n')
        self.call(['/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb','-no-ini',tcl],d/'transfer.log')
        response=self.step('/tmp/conv_memread 0x4E000000 '+str(len(data))+' > /tmp/fc_single.tar.gz; md5sum /tmp/fc_single.tar.gz',60)
        assert md5(package) in response,'Compressed transfer mismatch'
        remote='/mnt/sd/conv/fc_single_current'
        response=self.step('mkdir -p '+remote+'; tar -xzf /tmp/fc_single.tar.gz -C '+remote+'; echo EXTRACT=$?; sync',90)
        assert '\nEXTRACT=0\n' in response
        assert md5(binary) in self.step('md5sum '+remote+'/study.bin')
        return binary,remote

    def attempt(self,task,binary,remote,d,force_program):
        tag=task['row']['bitstream']
        programmed=force_program or self.current_tag!=tag
        if programmed:
            candidates=sorted((ROOT/'artifacts/conv/fpga/bitstreams').glob('cheshire_top_xilinx_'+tag+'_LLC2M_FPUS_*.bit'))
            assert str(candidates[-1])==self.bitstreams[tag]['path']
            assert sha(candidates[-1])==self.bitstreams[tag]['sha256']
            self.call(['bash',HELPERS/'board_helper.sh','program',tag],d/'program.log')
            shutil.copyfile(ROOT/'results/pluto_unroll_flow/conv/fpga/logs'/('program_'+tag+'.log'),d/'program_vivado.log')
            self.current_tag=tag;self.epoch+=1
        response=self.step('sh /mnt/sd/conv/k4_app_prep_aligned.sh '+remote+'/study.bin > /tmp/fc_single_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/fc_single_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90)
        (d/'prep.log').write_text(response)
        assert 'LOAD_EXIT=0 ' in response and 'K4_APP_PREP_DONE' in response and '\nRESET=1\n' in response
        reads=['/tmp/conv_memread 0x%X %d'%(0x40000000+off,min(16<<20,binary.stat().st_size-off)) for off in range(0,binary.stat().st_size,16<<20)]
        response=self.step('( '+'; '.join(reads)+' ) | md5sum',90)
        (d/'ddr_verification.log').write_text(response)
        assert md5(binary) in response,'Loaded DDR binary mismatch'
        self.step('devmem 0x50000050 32 0')
        text=self.step('sh /mnt/sd/k4_app_poll.sh 8; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump',80)
        (d/'result.txt').write_text(text)
        assert 'POLL_DONE' in text,'Polling completion unconfirmed'
        result=classify(text,outputs(task['row']))
        result.update(timestamp_utc=now(),timeout_seconds=8,programmed_pl=programmed,pl_epoch=self.epoch,
                      bitstream=self.bitstreams[tag],reset_load=True,ddr_binary_verified=True,
                      result_sha256=sha(d/'result.txt'))
        save(d/'status.json',result)
        return result


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--ready',type=Path,default=HERE/'READY.json')
    ap.add_argument('--out-dir',type=Path,default=HERE/'board_runs')
    ap.add_argument('--ids',nargs='+',type=int)
    ap.add_argument('--execute',action='store_true',help='Actually program/load/run FPGA; omitted means read-only dry-run')
    args=ap.parse_args();ready=json.loads(args.ready.read_text());tasks=selection(ready,args.ids)
    if not args.execute:
        print(json.dumps(dict(mode='OFFLINE_DRY_RUN',tasks=len(tasks),unique_images=len({t['image_key'] for t in tasks}),
              bitstreams=sorted({t['row']['bitstream'] for t in tasks}),timeout_seconds=8,
              timeout_retry='none; reprogram after five consecutive timeouts',board_access=False),indent=2));return
    args.out_dir=args.out_dir.resolve();args.out_dir.mkdir(parents=True,exist_ok=True)
    state=dict(phase='starting',pid=os.getpid(),started_utc=now(),total=len(tasks),completed=0,
               ready_sha256=sha(args.ready),attempts=[],fpga_execution_requested=True)
    def progress():state['updated_utc']=now();save(args.out_dir/'status.json',state)
    if (args.out_dir/'STOP').exists():state['phase']='stopped';progress();return
    lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a')
    fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    board=None
    try:
        board=Board(args.out_dir,ready.get('bitstream_inventory'));progress();board.initialize()
        results=[]; timeout_streak=0; streak_tag=None
        for task in tasks:
            if (args.out_dir/'STOP').exists():state['phase']='stopped';progress();break
            ident=task['task_id'];d=args.out_dir/('fc%04d'%ident);d.mkdir(exist_ok=True)
            final=d/'FINAL.json'
            if final.exists():
                old=json.loads(final.read_text());assert old['binary_sha256']==task['binary_sha256']
                assert old['result'] in ('PASS','NUMERICAL_FAIL','TIMEOUT','TRAP'), 'Unresolved incomplete execution; inspect before resuming'
                results.append(old);state['completed']+=1;continue
            state.update(phase='staging',current_task_id=ident,bitstream=task['row']['bitstream']);progress()
            binary,remote=board.stage(task,d)
            if streak_tag!=task['row']['bitstream']:timeout_streak=0;streak_tag=task['row']['bitstream']
            ad=d/'attempt1';ad.mkdir(exist_ok=True)
            state['phase']='executing';progress()
            record=board.attempt(task,binary,remote,ad,force_program=False)
            attempts=[record];state['attempts'].append(dict(task_id=ident,attempt=1,**record));progress()
            timeout_streak=timeout_streak+1 if record['result']=='TIMEOUT' else 0
            result=dict(task_id=ident,row=task['row'],binary_sha256=task['binary_sha256'],image_key=task['image_key'],
                        result=attempts[-1]['result'],attempts=attempts,recovered_after_timeout=len(attempts)==2 and attempts[-1]['result']=='PASS')
            save(final,result);results.append(result);save(args.out_dir/'RESULTS.json',results)
            if timeout_streak==5:
                state['phase']='reprogram_after_five_timeouts';state['timeout_streak']=5;progress()
                board.call(['bash',HELPERS/'board_helper.sh','program',streak_tag],d/'five_timeouts_program.log')
                board.current_tag=streak_tag;board.epoch+=1;timeout_streak=0
            state['timeout_streak']=timeout_streak
            for filename in ('study.bin','study.bin.gz','package.tar.gz','payload.bin'):(d/filename).unlink()
            state['completed']+=1;progress();print('FC_RUN',ident,result['result'],flush=True)
            if result['result']=='INCOMPLETE':raise RuntimeError('Incomplete result; inspect before continuing')
        else:state['phase']='finished';progress()
        fields=['task_id','layer','operation','policy','bitstream','result','cycles','attempts','recovered_after_timeout']
        with (args.out_dir/'measurements.csv').open('w') as f:
            w=csv.DictWriter(f,fieldnames=fields);w.writeheader()
            for r in results:
                records=r['attempts'][-1]['records']
                w.writerow(dict(task_id=r['task_id'],layer=r['row']['layer'],operation=r['row']['operation'],policy=r['row'].get('policy',''),
                    bitstream=r['row']['bitstream'],result=r['result'],cycles=int(records[0][2]) if r['result']=='PASS' else '',
                    attempts=len(r['attempts']),recovered_after_timeout=r['recovered_after_timeout']))
    except BaseException as e:
        state.update(phase='error',error=repr(e));progress();raise
    finally:
        if board is not None:
            try:board.step('echo 1 > /sys/class/gpio/gpio412/value')
            except BaseException:pass
        fcntl.flock(lock,fcntl.LOCK_UN);lock.close()


if __name__=='__main__':main()
