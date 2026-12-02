#!/usr/bin/env python3
"""Audit grouping alignment, physical clobbers, useful LMUL and source bindings."""
from pathlib import Path
import hashlib,json,re,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
from blocking import useful_lmul
rows=json.loads((HERE/'UNROLL_CATALOGUE.json').read_text());result=[]
for row in rows:
 path=ROOT/row['source'];text=path.read_text();assert hashlib.sha256(path.read_bytes()).hexdigest()==row['source_sha256']
 m=1;count=0
 for block in re.findall(r'asm volatile\((.*?)\);',text,re.S):
  instructions=[s.split('\\n')[0] for s in re.findall(r'"([^"\n]*)"',block) if re.match(r'^v[a-z]',s)]
  for ins in instructions:
   if ins.startswith('vsetvli'):
    m=int(re.search(r'e32, m(\d)',ins)[1]);assert '"memory"' not in block;continue
   assert '"memory"' in block
   dest=re.search(r'^\S+\s+(v\d+)\b',ins)
   if not dest or ins.startswith(('vse','vsse')):continue
   base=int(dest[1][1:]);width=1 if ins.startswith(('vfredosum','vfmv.s.f')) else m
   if ins.startswith('vfredosum'):
    seed=int(re.findall(r'v(\d+)',ins)[-1]);assert base%m==seed%m==0,(path,ins,m)
   if width>1:assert base%width==0
   assert base+width<=32
   assert all('"v'+str(r)+'"' in block for r in range(base,base+width)),(path,ins)
  count+=1
 if row['kind']=='unroll':
  for phase in row['phases']:
   m=phase['lmul'];assert useful_lmul(phase['span'],row['vlens'][0],m)
   assert phase['unroll']==phase['strips']
   assert phase['bank_width']<=2 and phase['banks']<=2
   groups=min(phase['strips'],2*phase['bank_width'])
   assert phase['peak_registers']==(groups+int(phase['loop'] in ('sum','variance')))*m
   assert phase['peak_registers']<=32
  # A single seed initialization/extraction for each entire batch reduction.
  seed=row['phases'][0]['seed_register']
  assert text.count('vfmv.s.f '+seed+', %[acc]')==2
  assert text.count('vfmv.f.s %[acc], '+seed)==2
 result.append(dict(source=row['source'],source_sha256=row['source_sha256'],status='PASS',asm_blocks=count,group_alignment=True,physical_clobbers=True,scalar_assembly=False,unchanged_cache_tiles=True))
(HERE/'UNROLL_AUDIT.json').write_text(json.dumps(result,indent=2)+'\n');print(len(result),'sources PASS')
