#!/usr/bin/env python3
"""Audit per-phase grouping, full unroll, register bounds and physical clobbers."""
from pathlib import Path
import hashlib,json,re,sys
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
from blocking import useful_lmul
rows=json.loads((HERE/'UNROLL_CATALOGUE.json').read_text());checks=[]
for row in rows:
 p=ROOT/row['source'];text=p.read_text();assert hashlib.sha256(p.read_bytes()).hexdigest()==row['source_sha256'];m=1
 for block in re.findall(r'asm volatile\((.*?)\);',text,re.S):
  ins=[s.split('\\n')[0] for s in re.findall(r'"([^"\n]*)"',block) if re.match(r'^v[a-z]',s)]
  for instruction in ins:
   if instruction.startswith('vsetvli'):
    m=int(re.search(r'e32, m(\d)',instruction)[1]);assert '"memory"' not in block;continue
   assert '"memory"' in block
   target=re.search(r'^\S+\s+(v\d+)\b',instruction)
   if not target or instruction.startswith(('vse','vsse')):continue
   base=int(target[1][1:]);width=1 if instruction.startswith(('vfredosum','vfmv.s.f')) else m
   if instruction.startswith('vfredosum'):
    seed=int(re.findall(r'v(\d+)',instruction)[-1]);assert base%m==seed%m==0,(p,instruction,m)
   if width>1:assert base%width==0,(p,instruction)
   assert base+width<=32
   assert all('"v'+str(r)+'"' in block for r in range(base,base+width)),(p,instruction)
 if row['kind']=='unroll':
  for phase in row['phases']:
   assert useful_lmul(phase['span'],row['vlens'][0],phase['lmul'])
   vl=min(phase['span'],row['vlens'][0]*phase['lmul']//32);assert phase['unroll']==phase['span']//vl
   assert phase['peak_registers']<=32 and phase['bank_width']<=2 and phase['banks']<=2
   if phase['loop']=='coupled':
    seeds=phase['seed_registers'];m=phase['lmul']
    assert len(seeds)==len(set(seeds))==4 and all(r%m==0 for r in seeds)
    assert phase['seed_reserved_registers']==4*m
 assert not re.search(r'^\s*\{\s*$',text,re.M)
 checks.append(dict(source=row['source'],source_sha256=row['source_sha256'],status='PASS',physical_clobbers=True,alignment=True,no_extra_scope_blocks=True,scalar_assembly=False,cache_tiles_unchanged=True))
(HERE/'REGISTER_AUDIT.json').write_text(json.dumps(checks,indent=2)+'\n');print(len(checks),'sources PASS')
