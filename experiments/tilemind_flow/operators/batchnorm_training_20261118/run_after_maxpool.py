#!/usr/bin/env python3
"""Run the pinned BN sweep only after the existing maxpool sweep completes.

The filename deliberately avoids shadowing Python's standard queue module.
"""
from pathlib import Path
from datetime import datetime,timezone
import fcntl,json,os,subprocess,sys,time
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
PREVIOUS=HERE.parent/'maxpool_backward_20261118/board_runs/status.json'
STATUS=HERE/'QUEUE_STATUS.json'
def save(data):
 data.update(pid=os.getpid(),updated_utc=datetime.now(timezone.utc).isoformat())
 p=STATUS.with_suffix('.tmp');p.write_text(json.dumps(data,indent=2)+'\n');p.replace(STATUS)
def main():
 guard=(HERE/'QUEUE.lock').open('a');fcntl.flock(guard,fcntl.LOCK_EX|fcntl.LOCK_NB)
 ready=HERE/'READY.json';data=json.loads(ready.read_text());assert data['runs']==35
 assert 'L4_V512' not in data['bitstream_inventory']
 while True:
  previous=json.loads(PREVIOUS.read_text());phase=previous['phase']
  if phase=='finished':break
  save(dict(phase='waiting_for_maxpool',previous_phase=phase,previous_completed=previous['completed'],previous_total=previous['total'],runs=35))
  time.sleep(20)
 # Wait without touching the board if another authorized controller has acquired it.
 while True:
  lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a')
  try:fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
  except BlockingIOError:
   lock.close();save(dict(phase='waiting_for_controller',runs=35));time.sleep(20);continue
  fcntl.flock(lock,fcntl.LOCK_UN);lock.close();break
 command=[sys.executable,'-u','-B',str(HERE.parent/'fpga_register_sweep_20261117/worker.py'),'--execute','--ready',str(ready),'--out-dir',str(HERE/'board_runs')]
 save(dict(phase='executing',runs=35,command=command))
 result=subprocess.run(command,cwd=ROOT)
 save(dict(phase='finished' if result.returncode==0 else 'error',returncode=result.returncode,runs=35))
 if result.returncode:raise SystemExit(result.returncode)
if __name__=='__main__':main()
