#!/usr/bin/env python3
"""Standalone operator FPGA sweep. Dry run by default. Reuses the current FC Board
transport/program/reset/DDR-verification protocol under the same global lock.
8 seconds per executable, no timeout retry, reprogram after five timeouts.
"""
import argparse
import csv
from datetime import datetime,timezone
import fcntl
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import uuid

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
FC=ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep'
TAG_ORDER=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def now():return datetime.now(timezone.utc).isoformat()
def measured_cycles(result):
    """Retain completed timings independently of numerical validation status."""
    if result.get('result') not in ('PASS','NUMERICAL_FAIL'):return None
    attempts=result.get('attempts',[])
    records=attempts[-1].get('records',[]) if isinstance(attempts,list) and attempts else []
    if len(records)!=1 or len(records[0])!=5:return None
    record=records[0]
    if str(record[0])!='0' or str(record[1])!='0':return None
    return int(record[2])
def save(p,data):
    p=Path(p);p.parent.mkdir(parents=True,exist_ok=True)
    tmp=p.with_suffix(p.suffix+'.tmp');tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(p)
spec=importlib.util.spec_from_file_location('fc_transport',FC/'worker.py')
fc=importlib.util.module_from_spec(spec);spec.loader.exec_module(fc)
# Reuse actual Board.attempt, but supply the gather case's real output count.
fc.outputs=lambda row:row['outputs']

def selection(ready,ids):
    assert ready['status']=='READY'
    assert ready['worker_sha256']==sha(Path(__file__))
    assert ready['fc_transport_sha256']==sha(FC/'worker.py')
    for tag,info in ready['bitstream_inventory'].items():assert sha(info['path'])==info['sha256'],tag
    tasks=ready['tasks'];assert len(tasks)==ready['runs']
    fc.TAGS=[tag for tag in TAG_ORDER if tag in ready['bitstream_inventory']]
    for task in tasks:
        assert sha(ROOT/task['row']['source'])==task['row']['rvv_sha256']
        assert task['single_kernel'] and task['spike_measurement_pass'] and task['dataset']==0
        for name,h in task['local_inputs'].items():assert sha(ROOT/name)==h,name
    if ids is not None:
        assert set(ids)<={t['task_id'] for t in tasks}
        tasks=[t for t in tasks if t['task_id'] in ids]
    return sorted(tasks,key=lambda t:(fc.TAGS.index(t['row']['bitstream']),t['task_id']))


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--ready',type=Path,default=HERE/'READY.json')
    p.add_argument('--out-dir',type=Path,default=HERE/'board_runs')
    p.add_argument('--ids',type=int,nargs='+')
    p.add_argument('--execute',action='store_true')
    a=p.parse_args();ready=json.loads(a.ready.read_text());tasks=selection(ready,a.ids)
    if not a.execute:
        print(json.dumps(dict(mode='DRY_RUN',tasks=len(tasks),bitstreams=sorted({t['row']['bitstream'] for t in tasks}),
                             timeout_seconds=8,board_access=False),indent=2));return
    out=a.out_dir.resolve();out.mkdir(parents=True,exist_ok=True)
    if (out/'STOP').exists():print('STOP file exists');return
    lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a')
    fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    state=dict(phase='starting',pid=os.getpid(),invocation_id=uuid.uuid4().hex,started_utc=now(),total=len(tasks),completed=0,ready_sha256=sha(a.ready))
    def progress():state['updated_utc']=now();save(out/'status.json',state)
    def table(results):
        with (out/'measurements.csv').open('w',newline='') as f:
            fields=['task_id','layer','bitstream','kind','lmul','factors','result','cycles','programmed_pl']
            writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader()
            for r in results:
                row=r['row'];record=r['attempts'][-1];records=record['records']
                writer.writerow(dict(task_id=r['task_id'],layer=row['layer'],bitstream=row['bitstream'],lmul=row['lmul'],
                    kind=row['kind'],factors=json.dumps(row['factors'],sort_keys=True),result=r['result'],
                    cycles=measured_cycles(r),programmed_pl=record['programmed_pl']))
    board=None;results=[]
    try:
        progress();board=fc.Board(out,ready['bitstream_inventory']);board.initialize()
        streak=0;streak_tag=None
        for task in tasks:
            if (out/'STOP').exists():state['phase']='stopped';progress();break
            ident=task['task_id'];d=out/f'g{ident:04d}';d.mkdir(exist_ok=True)
            final=d/'FINAL.json'
            if final.exists():
                old=json.loads(final.read_text())
                assert old['binary_sha256']==task['binary_sha256']
                assert old['result'] in ('PASS','NUMERICAL_FAIL','TIMEOUT','TRAP'),'Unresolved result'
                results.append(old);state['completed']+=1;continue
            state.update(phase='staging',task_id=ident,layer=task['row']['layer'],bitstream=task['row']['bitstream']);progress()
            binary,remote=board.stage(task,d)
            if streak_tag!=task['row']['bitstream']:streak=0;streak_tag=task['row']['bitstream']
            ad=d/'attempt1';ad.mkdir(exist_ok=True)
            state['phase']='executing';progress()
            record=board.attempt(task,binary,remote,ad,force_program=False)
            record['invocation_id']=state['invocation_id']
            result=dict(task_id=ident,row=task['row'],binary_sha256=task['binary_sha256'],
                        image_key=task['image_key'],result=record['result'],attempts=[record])
            result['cycles']=measured_cycles(result)
            result['numerically_validated']=result['result']=='PASS'
            save(final,result);results.append(result);save(out/'RESULTS.json',results);table(results)
            streak=streak+1 if result['result']=='TIMEOUT' else 0
            if streak==5:
                state['phase']='reprogram_after_five_timeouts';progress()
                board.call(['bash',fc.HELPERS/'board_helper.sh','program',streak_tag],d/'five_timeouts_program.log')
                board.current_tag=streak_tag;board.epoch+=1;streak=0
            state['timeout_streak']=streak
            for name in ('study.bin','study.bin.gz','package.tar.gz','payload.bin'):(d/name).unlink()
            state['completed']+=1;progress();print('OPERATOR_RUN',ident,task['row']['layer'],result['result'],flush=True)
            if result['result']=='INCOMPLETE':raise RuntimeError('Incomplete board result')
        else:state['phase']='finished';progress()
        save(out/'RESULTS.json',results);table(results)
    except BaseException as error:
        state.update(phase='error',error=repr(error));progress();raise
    finally:
        if board is not None:
            try:board.step('echo 1 > /sys/class/gpio/gpio412/value')
            except BaseException:pass
        fcntl.flock(lock,fcntl.LOCK_UN);lock.close()

if __name__=='__main__':main()
