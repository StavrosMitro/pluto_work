from pathlib import Path
import json,hashlib,subprocess,datetime
B=Path(__file__).resolve().parent;ROOT=B.parent;Q=B/'completed_archive_20261114';Q.mkdir(exist_ok=True)
s=json.loads((B/'single_sweep/status.json').read_text());active=B/'single_sweep'/f"g{s.get('group',-1):04d}"
selected=set()
# Completed binaries only. Preserve current group including any timeout retry.
for d in (B/'single_sweep').glob('g*'):
 if d==active:continue
 st=d/'board_run/status.json'
 if st.exists() and json.loads(st.read_text()).get('phase')=='finished':selected.update((d/'build').rglob('*.bin'))
# Superseded experiment compilation intermediates and assembly listings.
for root in [B,ROOT/'tilemind_board_20261112']:
 for p in root.rglob('*'):
  if not p.is_file() or active in p.parents:continue
  if B/'single_sweep' in p.parents:
   group=next((x for x in p.parents if x.parent==B/'single_sweep'),None)
   if not group:continue
   st=group/'board_run/status.json'
   if not st.exists() or json.loads(st.read_text()).get('phase')!='finished':continue
  if p.suffix in ['.elf','.o'] or ('disasm' in p.name or 'disassembly' in p.name) and p.suffix=='.txt':selected.add(p)
rows=[]
for p in sorted(selected):
 if not p.is_file():continue
 h=hashlib.sha256()
 with p.open('rb') as f:
  for b in iter(lambda:f.read(1048576),b''):h.update(b)
 rows.append(dict(path=str(p.relative_to(ROOT)),bytes=p.stat().st_size,sha256=h.hexdigest()))
(Q/'manifest.json').write_text(json.dumps(rows,indent=2));(Q/'files.txt').write_text('\n'.join(r['path'] for r in rows)+'\n'+str((Q/'manifest.json').relative_to(ROOT))+'\n')
remote='/home/smitropoulos/pluto_work_runs/archive/completed_single_and_intermediates_20261114'
subprocess.run(['ssh','-o','BatchMode=yes','coroni','mkdir','-p',remote],check=True)
subprocess.run(['rsync','-az','--files-from='+str(Q/'files.txt'),str(ROOT)+'/', 'coroni:'+remote+'/'],check=True)
verify='''import pathlib,json,hashlib
root=pathlib.Path(REMOTE);rows=json.loads((root/'flat_correction/completed_archive_20261114/manifest.json').read_text());bad=[]
for r in rows:
 p=root/r['path'];h=hashlib.sha256()
 if not p.exists():bad.append(r['path']);continue
 with p.open('rb') as f:
  for b in iter(lambda:f.read(1048576),b''):h.update(b)
 if h.hexdigest()!=r['sha256']:bad.append(r['path'])
print(json.dumps({'total':len(rows),'bad':bad}))
'''.replace('REMOTE',repr(remote))
r=subprocess.run(['ssh','-o','BatchMode=yes','coroni','python3','-'],input=verify,text=True,capture_output=True,check=True);v=json.loads(r.stdout);(Q/'verification.json').write_text(json.dumps(v,indent=2));assert not v['bad']
deleted=[]
for r in rows:
 p=ROOT/r['path']
 if not p.exists():continue
 h=hashlib.sha256(p.read_bytes()).hexdigest()
 if h==r['sha256']:p.unlink();deleted.append(r)
summary={'archived':len(rows),'deleted':len(deleted),'bytes_deleted':sum(r['bytes'] for r in deleted),'remote':remote,'active_preserved':str(active)}
(Q/'result.json').write_text(json.dumps(summary,indent=2))
(Q/'TRANSFERRED_TO_CORONI.md').write_text('# Completed binaries and compilation files archived\n\nRemote: `coroni:'+remote+'`\n\nAll '+str(len(rows))+' files verified by SHA256. '+str(len(deleted))+' unchanged local files deleted. Active run, source, logs and provenance retained. Includes completed single-kernel raw binaries, superseded ELF/object files and disassembly listings. Files may also have been removed by normal cleanup while transfer was running.\n\nSee manifest.json, verification.json and result.json.\n')
subprocess.run(['rsync','-az',str(Q/'TRANSFERRED_TO_CORONI.md'),str(Q/'result.json'),str(Q/'verification.json'),'coroni:'+remote+'/flat_correction/completed_archive_20261114/'],check=True)
print(json.dumps(summary),flush=True)
