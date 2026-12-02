#!/usr/bin/env python3
"""Archive only generated operator binaries; preserve queued inputs and runtime support."""
from pathlib import Path
from datetime import datetime,timezone
import hashlib,json,os,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
REMOTE='/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_seed_alignment'
def digest(p):
 h=hashlib.sha256()
 with p.open('rb') as f:
  for b in iter(lambda:f.read(8<<20),b''):h.update(b)
 return h.hexdigest()
def plan():
 protected=set();ready_files=[]
 # Preserve every extant declared runtime input, including the two current queues.
 for p in (ROOT/'experiments/tilemind_flow/operators').rglob('READY*.json'):
  try:d=json.loads(p.read_text())
  except (ValueError,OSError):continue
  for task in d.get('tasks',[]):
   for name in task.get('local_inputs',{}):
    q=(ROOT/name).resolve()
    if q.is_file():protected.add(q)
  ready_files.append(str(p.relative_to(ROOT)))
 rows=[];cache={};kept=[]
 for base in [ROOT/'experiments/tilemind_flow/operators',ROOT/'operators/tilemind_flow/minivggnet']:
  for p in base.rglob('*'):
   if not p.is_file() or p.is_symlink():continue
   rel=p.relative_to(ROOT)
   if HERE in p.parents:continue
   ext=any(p.name.endswith(x) for x in ('.elf','.o','.bin','.bin.gz','.so','.a','.tar.gz','.tgz'))
   if not ext:
    try:
     with p.open('rb') as f:ext=f.read(4)==b'\x7fELF'
    except OSError:continue
   if not ext:continue
   if p.resolve() in protected or any(part.startswith('runtime_') or part=='softfloat_lp64' for part in rel.parts):
    kept.append(str(rel));continue
   stat=p.stat();key=(stat.st_dev,stat.st_ino)
   if key not in cache:cache[key]=digest(p)
   rows.append(dict(path=str(rel),size=stat.st_size,sha256=cache[key],device=stat.st_dev,inode=stat.st_ino,nlink=stat.st_nlink))
 selected={}
 for r in rows:selected.setdefault((r['device'],r['inode']),[]).append(r)
 reclaim=sum(group[0]['size'] for group in selected.values() if len(group)==group[0]['nlink'])
 manifest=dict(created_utc=datetime.now(timezone.utc).isoformat(),root=str(ROOT),remote_host='coroni',remote_directory=REMOTE,files=rows,selected_paths=len(rows),logical_bytes=sum(r['size'] for r in rows),estimated_reclaimable_bytes=reclaim,preserved_binaries=kept,readiness_sources=ready_files)
 (HERE/'MANIFEST.json').write_text(json.dumps(manifest,indent=2)+'\n')
 (HERE/'files.txt').write_text('\n'.join(r['path'] for r in rows)+'\n')
 print(json.dumps({k:manifest[k] for k in ['selected_paths','logical_bytes','estimated_reclaimable_bytes','remote_directory']},indent=2));print('Preserved',len(kept),'queued-input/runtime paths')
def delete():
 manifest=json.loads((HERE/'MANIFEST.json').read_text());receipt=json.loads((HERE/'REMOTE_VERIFIED.json').read_text())
 assert receipt['manifest_sha256']==digest(HERE/'MANIFEST.json') and receipt['verified']==len(manifest['files']) and receipt['failed']==[]
 assert receipt['remote_directory']==REMOTE
 cache={};removed=0
 for row in manifest['files']:
  p=ROOT/row['path'];assert p.is_relative_to(ROOT)
  if not p.exists():continue
  s=p.stat();assert s.st_size==row['size'];key=(s.st_dev,s.st_ino)
  if key not in cache:cache[key]=digest(p)
  assert cache[key]==row['sha256'],p
  p.unlink();removed+=1
 report=dict(removed_paths=removed,remote_directory=REMOTE,verified_paths=receipt['verified'],estimated_reclaimed_bytes=manifest['estimated_reclaimable_bytes'],completed_utc=datetime.now(timezone.utc).isoformat())
 (HERE/'CLEANUP_RESULT.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
if __name__=='__main__':
 if sys.argv[1:] == ['--delete-verified']:delete()
 else:plan()
