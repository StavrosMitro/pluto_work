#!/usr/bin/env python3
"""Plain persistent runner. Uses one global board lock through worker.py."""
import fcntl,json,os,subprocess,sys,time
from datetime import datetime,timezone
from pathlib import Path
HERE=Path(__file__).resolve().parent
def save(phase,**extra):
 p=HERE/'runner_status.json';tmp=p.with_suffix('.tmp');tmp.write_text(json.dumps(dict(phase=phase,pid=os.getpid(),updated_utc=datetime.now(timezone.utc).isoformat(),**extra),indent=2)+'\n');tmp.replace(p)
def main():
 while True:
  if (HERE/'board_runs/STOP').exists():save('stopped');return
  save('checking_ps_linux')
  with (HERE/'uart_check.log').open('w') as log:
   probe=subprocess.run([sys.executable,'-B',str(HERE/'reconnect_console.py')],stdout=log,stderr=subprocess.STDOUT)
  if probe.returncode==0:break
  save('waiting_for_ps_linux')
  time.sleep(15)
 save('running')
 process=subprocess.Popen([sys.executable,'-B',str(HERE/'worker.py'),'--execute']);last=None
 while process.poll() is None:
  p=HERE/'board_runs/status.json';s=json.loads(p.read_text()) if p.exists() else {}
  key=(s.get('phase'),s.get('completed'))
  if key!=last:
   subprocess.run([sys.executable,'-B',str(HERE/'summarize.py')],check=True);last=key
  time.sleep(10)
 subprocess.run([sys.executable,'-B',str(HERE/'summarize.py')],check=True)
 if process.returncode:raise RuntimeError('worker exited '+str(process.returncode))
 state=json.loads((HERE/'board_runs/status.json').read_text());save(state['phase'])
if __name__=='__main__':
 if '--detach' in sys.argv:
  with (HERE/'runner.log').open('a') as log:
   p=subprocess.Popen([sys.executable,'-B',str(Path(__file__).resolve())],stdin=subprocess.DEVNULL,stdout=log,stderr=subprocess.STDOUT,start_new_session=True)
  print('PACKED_BACKGROUND_PID',p.pid);sys.exit(0)
 lock=(HERE/'runner.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 try:main()
 except BaseException as e:save('error',error=repr(e));raise
