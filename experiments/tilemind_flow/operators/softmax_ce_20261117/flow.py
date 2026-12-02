#!/usr/bin/env python3
"""Use the literal train.c function. Never synthesize a replacement algorithm."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
DEST=ROOT/'operators/tilemind_flow/minivggnet/softmax/fwd/NC'
SOURCE=Path.home()/'vggnet/kernel/train.c'
PYTHON=Path.home()/'.venvs/tilemind/bin/python'
def sha(data):return hashlib.sha256(data).hexdigest()
def save(path,value):path.write_text(json.dumps(value,indent=2)+'\n')
def extract(text):
 start=text.index('static float cross_entropy_loss(')
 first=text.index('{',start);depth=0
 for i in range(first,len(text)):
  if text[i]=='{':depth+=1
  elif text[i]=='}':
   depth-=1
   if depth==0:return text[start:i+1]+'\n',text[:start].count('\n')+1
 raise ValueError('Unclosed cross_entropy_loss function')
def prepare():
 raw=SOURCE.read_bytes();function,line=extract(raw.decode());code='#include <math.h>\n\n'+function
 (DEST/'scalar').mkdir(parents=True,exist_ok=True);(DEST/'pluto').mkdir(parents=True,exist_ok=True)
 snapshot=HERE/'source';snapshot.mkdir(exist_ok=True);(snapshot/'train.c').write_bytes(raw)
 for p in [DEST/'scalar/scalar.c',DEST/'scalar/reference.c',HERE/'reference.c']:p.write_text(code)
 row=dict(identity='softmax_cross_entropy_from_train',function='cross_entropy_loss',
  directory=str(DEST.relative_to(ROOT)),source=str(SOURCE),source_line=line,
  train_sha256=sha(raw),function_sha256=sha(function.encode()),scalar_sha256=sha(code.encode()),
  source_modified=False,algorithm_changes=False,tiling_status='NOT_RUN',rvv_status='NOT_IMPLEMENTED')
 save(DEST/'pluto/provenance.json',row);save(HERE/'cases.json',[row])
 print('Copied literal cross_entropy_loss from',str(SOURCE)+':'+str(line))
def run(stage):
 row=json.loads((DEST/'pluto/provenance.json').read_text())
 assert sha((DEST/'scalar/scalar.c').read_bytes())==row['scalar_sha256'],'Scalar source changed; inspect before running flow'
 work=HERE/'flow';work.mkdir(exist_ok=True)
 if stage=='probe':
  # Only mark the original batch loop for analysis. The scalar.c is unchanged.
  original=(DEST/'scalar/scalar.c').read_text()
  marked=original.replace('    for (int p = 0;', '    #pragma scop\n    for (int p = 0;',1)
  marked=marked.replace('    return ce_loss / BATCH_SIZE;', '    #pragma endscop\n    return ce_loss / BATCH_SIZE;',1)
  assert marked.replace('    #pragma scop\n','').replace('    #pragma endscop\n','')==original
  (work/'input.c').write_text(marked)
  command=[str(PYTHON),'-B',str(ROOT/'tools/tilemind/probe.py'),'--input',str(work/'input.c'),'--function','cross_entropy_loss','--out-dir',str(work/'probe'),'--timeout','120']
 else:
  if not (work/'probe/probe.json').exists():raise SystemExit('No successful probe of the literal function; tiling has not run.')
  command=[str(PYTHON),'-B',str(ROOT/'tools/tilemind/flow.py'),'--probe-dir',str(work/'probe'),'--out-dir',str(work/'tiling'),'--cache-bytes','2097152','--vlen','512','--lmul','1','--vector-policy','minimum','--timeout','120']
 r=subprocess.run(command,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=600)
 (work/(stage+'.log')).write_text(r.stdout)
 save(work/(stage+'_status.json'),dict(status='PASS' if r.returncode==0 else 'FAILED',exit_code=r.returncode,command=command,output=r.stdout,scalar_sha256=row['scalar_sha256']))
 print(r.stdout,end='');raise SystemExit(r.returncode)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('stage',choices=['prepare','probe','tile']);a=p.parse_args()
 if a.stage=='prepare':prepare()
 else:run(a.stage)
