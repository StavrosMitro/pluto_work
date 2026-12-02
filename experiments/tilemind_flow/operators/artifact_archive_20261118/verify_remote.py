#!/usr/bin/env python3
from pathlib import Path
from datetime import datetime,timezone
import hashlib,json
ROOT=Path(__file__).resolve().parent
manifest=ROOT/'MANIFEST.json';raw=manifest.read_bytes();data=json.loads(raw);cache={};failed=[];verified=0
for row in data['files']:
 p=ROOT/row['path']
 try:
  s=p.stat();assert s.st_size==row['size'];key=(s.st_dev,s.st_ino)
  if key not in cache:
   h=hashlib.sha256()
   with p.open('rb') as f:
    for b in iter(lambda:f.read(8<<20),b''):h.update(b)
   cache[key]=h.hexdigest()
  assert cache[key]==row['sha256'];verified+=1
 except (OSError,AssertionError) as e:failed.append(dict(path=row['path'],error=repr(e)))
receipt=dict(manifest_sha256=hashlib.sha256(raw).hexdigest(),remote_directory=str(ROOT),verified=verified,failed=failed,unique_files_hashed=len(cache),verified_utc=datetime.now(timezone.utc).isoformat())
(ROOT/'REMOTE_VERIFIED.json').write_text(json.dumps(receipt,indent=2)+'\n');print(json.dumps(receipt,indent=2));assert not failed
