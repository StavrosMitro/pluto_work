#!/usr/bin/env python3
"""Wait for the existing BN forward sweep; launch the pinned full BN sweep."""
from pathlib import Path
from datetime import datetime,timezone
import fcntl,json,os,subprocess,sys,time
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];PREVIOUS=HERE.parent/'batchnorm_training_20261118/board_runs/status.json';STATUS=HERE/'QUEUE_STATUS.json'
def save(data):
 data.update(pid=os.getpid(),updated_utc=datetime.now(timezone.utc).isoformat());tmp=STATUS.with_suffix('.tmp');tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(STATUS)
def main():
 guard=(HERE/'QUEUE.lock').open('a');fcntl.flock(guard,fcntl.LOCK_EX|fcntl.LOCK_NB)
 ready=HERE/'READY.json';r=json.loads(ready.read_text());assert r['runs']==57 and 'L4_V512' not in r['bitstream_inventory']
 while True:
  p=json.loads(PREVIOUS.read_text())
  if p['phase']=='finished':break
  save(dict(phase='waiting_for_training_forward',previous_phase=p['phase'],previous_completed=p['completed'],previous_total=p['total'],previous_error=p.get('error'),runs=57))
  time.sleep(20)
 while True:
  lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a')
  try:fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
  except BlockingIOError:
   lock.close();save(dict(phase='waiting_for_controller',runs=57));time.sleep(20);continue
  fcntl.flock(lock,fcntl.LOCK_UN);lock.close();break
 command=[sys.executable,'-u','-B',str(HERE.parent/'fpga_register_sweep_20261117/worker.py'),'--execute','--ready',str(ready),'--out-dir',str(HERE/'board_runs')]
 save(dict(phase='executing',runs=57,command=command));proc=subprocess.run(command,cwd=ROOT);save(dict(phase='finished' if proc.returncode==0 else 'error',returncode=proc.returncode,runs=57))
 if proc.returncode:raise SystemExit(proc.returncode)
if __name__=='__main__':main()
