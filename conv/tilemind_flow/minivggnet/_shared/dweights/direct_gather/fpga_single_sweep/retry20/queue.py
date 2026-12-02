#!/usr/bin/env python3
"""Prioritize the 20s reruns, then resume the authorized matched comparison."""
import fcntl,json,os,subprocess,sys,time
from datetime import datetime,timezone
from pathlib import Path
HERE=Path(__file__).resolve().parent
MATCHED=HERE.parent/'matched'
def save(phase,**extra):
 data=dict(phase=phase,updated_utc=datetime.now(timezone.utc).isoformat(),**extra)
 p=HERE/'queue_status.json';tmp=p.with_suffix('.tmp');tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(p)
def state(folder):
 p=folder/'board_runs/status.json'
 return json.loads(p.read_text()) if p.exists() else {}
def run(folder):
 process=subprocess.Popen([sys.executable,'-B',str(folder/'worker.py'),'--execute'])
 last=None
 while process.poll() is None:
  current=state(folder);key=(current.get('completed'),current.get('phase'))
  if key!=last and current:
   subprocess.run([sys.executable,'-B',str(folder/'summarize.py')],check=True)
   last=key
  time.sleep(10)
 if process.returncode:raise RuntimeError(f'{folder.name} worker exited {process.returncode}')
 subprocess.run([sys.executable,'-B',str(folder/'summarize.py')],check=True)
 if state(folder).get('phase')!='finished':raise RuntimeError(f'{folder.name} did not finish')
def main():
 save('waiting_for_matched_to_stop')
 while state(MATCHED).get('phase') not in ('stopped','finished','error'):time.sleep(2)
 if state(MATCHED).get('phase')=='error':raise RuntimeError('Matched worker needs inspection')
 time.sleep(2)
 cache=HERE.parent/'binary_cache'
 index=json.loads((cache/'index.json').read_text())
 import hashlib
 for digest in set(index['remote_paths'].values()):
  assert hashlib.sha256((cache/(digest+'.gz')).read_bytes()).hexdigest()==digest
 save('rerunning_86_original_timeouts_at_20s');run(HERE)
 if state(MATCHED).get('phase')=='stopped':
  (MATCHED/'board_runs/STOP').unlink(missing_ok=True)
  save('resuming_matched_comparison');run(MATCHED)
 save('finished')
if __name__=='__main__':
 if '--detach' in sys.argv:
  with (HERE/'queue.log').open('a') as log:
   process=subprocess.Popen([sys.executable,'-B',str(Path(__file__).resolve())],stdin=subprocess.DEVNULL,stdout=log,stderr=subprocess.STDOUT,start_new_session=True)
  print('BACKGROUND_QUEUE_PID',process.pid)
  sys.exit(0)
 queue_lock=(HERE/'queue.lock').open('a')
 fcntl.flock(queue_lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 (HERE/'queue.pid').write_text(str(os.getpid())+'\n')
 try:main()
 except BaseException as e:save('error',error=repr(e));raise
