#!/usr/bin/env python3
"""Download and SHA-verify all compressed images before FPGA execution."""
import hashlib,json,shutil,subprocess
from pathlib import Path
HERE=Path(__file__).resolve().parent
CACHE=HERE/'binary_cache'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 CACHE.mkdir(exist_ok=True);remote={}
 for family in ['retry20','matched']:
  ready=json.loads((HERE/family/'READY.json').read_text())
  for t in ready['tasks']:
   path=t['compressed_binary'];assert path.startswith('/home/smitropoulos/pluto_work_runs/gather_dweights_20261115/')
   if path in remote:assert remote[path]==t['gzip_sha256']
   remote[path]=t['gzip_sha256']
 unique={}
 for path,h in remote.items():
  p=CACHE/(h+'.gz')
  if p.exists():assert sha(p)==h
  else:unique.setdefault(h,path)
 files=CACHE/'fetch_files.txt';files.write_text(''.join(p.lstrip('/')+'\n' for p in unique.values()))
 incoming=CACHE/'incoming';incoming.mkdir(exist_ok=True)
 if unique:
  subprocess.run(['rsync','-az','--timeout=30','--files-from='+str(files),'coroni:/',str(incoming)+'/'],check=True)
  for h,path in unique.items():
   src=incoming/path.lstrip('/');assert sha(src)==h,path
   dest=CACHE/(h+'.gz');src.replace(dest)
 for path,h in remote.items():assert sha(CACHE/(h+'.gz'))==h,path
 data={'status':'READY','remote_paths':remote,'unique_gzip_images':len(set(remote.values())),'bytes':sum((CACHE/(h+'.gz')).stat().st_size for h in set(remote.values()))}
 p=CACHE/'index.json';tmp=p.with_suffix('.tmp');tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(p)
 print(json.dumps({k:v for k,v in data.items() if k!='remote_paths'}),flush=True)
if __name__=='__main__':main()
