from pathlib import Path
import hashlib,json,subprocess,datetime
B=Path(__file__).resolve().parent; ROOT=B.parent; Q=B/'measured_cleanup_20261114'; Q.mkdir(exist_ok=True)
remote='/home/smitropoulos/pluto_work_runs/archive/measured_flat_20261114_b'
def digest(p):
 h=hashlib.sha256()
 with p.open('rb') as f:
  for data in iter(lambda:f.read(1048576),b''):h.update(data)
 return h.hexdigest()
rows=[]
for d in sorted((B/'single_sweep').glob('g*')):
 try:
  st=json.loads((d/'board_run/status.json').read_text()); src=json.loads((d/'source_rows.json').read_text())
  if st.get('phase')!='finished' or len(src)!=1 or not st.get('binary_sha256'):continue
  for p in (d/'build').glob('fwd/*/group/separate/check.fpga.bin'):
   h=digest(p)
   if h!=st['binary_sha256']:raise RuntimeError('binary mismatch '+str(p))
   rows.append({'path':str(p.relative_to(ROOT)),'bytes':p.stat().st_size,'sha256':h})
 except FileNotFoundError:continue
(Q/'manifest.json').write_text(json.dumps(rows,indent=2));(Q/'files.txt').write_text(''.join(r['path']+'\n' for r in rows))
subprocess.run(['ssh','-o','BatchMode=yes','coroni','mkdir','-p',remote],check=True)
subprocess.run(['rsync','-az','--files-from='+str(Q/'files.txt'),str(ROOT)+'/', 'coroni:'+remote+'/'],check=True)
subprocess.run(['rsync','-az',str(Q/'manifest.json'),'coroni:'+remote+'/manifest.json'],check=True)
verify='''import pathlib,json,hashlib
root=pathlib.Path(%r); rows=json.loads((root/'manifest.json').read_text()); bad=[]
for r in rows:
 p=root/r['path']; h=hashlib.sha256()
 if not p.is_file():bad.append(r['path']);continue
 with p.open('rb') as f:
  for b in iter(lambda:f.read(1048576),b''):h.update(b)
 if h.hexdigest()!=r['sha256']:bad.append(r['path'])
print(json.dumps({'total':len(rows),'bad':bad}))
''' % remote
v=json.loads(subprocess.run(['ssh','-o','BatchMode=yes','coroni','python3','-'],input=verify,text=True,capture_output=True,check=True).stdout);(Q/'verification.json').write_text(json.dumps(v,indent=2));assert not v['bad'] and v['total']==len(rows)
deleted=[]
for r in rows:
 p=ROOT/r['path']
 if p.exists() and digest(p)==r['sha256']:p.unlink();deleted.append(r)
result={'archived':len(rows),'deleted':len(deleted),'bytes_deleted':sum(r['bytes'] for r in deleted),'remote':remote,'timestamp':datetime.datetime.now().astimezone().isoformat()};(Q/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result),flush=True)
