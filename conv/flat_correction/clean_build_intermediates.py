"""Remove disposable intermediates from finished runs; hardlink identical references."""
from pathlib import Path
import json,hashlib,os
B=Path(__file__).resolve().parent
q=B/'single_sweep';status=json.loads((q/'status.json').read_text());active=f"g{status.get('group',-1):04d}"
removed=0;freed=0;linked=0;seen={}
for root in [q,B/'group_sweep']:
 for d in sorted(root.glob('g*')):
  if root==q and d.name==active:continue
  st=d/'board_run/status.json'
  if not st.exists() or json.loads(st.read_text()).get('phase')!='finished':continue
  for p in (d/'build').rglob('*'):
   if not p.is_file():continue
   if p.suffix in ('.o','.elf') or p.name=='reference':
    freed+=p.stat().st_size;p.unlink();removed+=1
   elif p.name=='expected.bin':
    h=hashlib.sha256(p.read_bytes()).hexdigest()
    if h in seen:
     src=seen[h]
     if src.stat().st_ino!=p.stat().st_ino:
      n=p.stat().st_size;tmp=p.with_name('expected.dedup.tmp');os.link(src,tmp);os.replace(tmp,p);freed+=n;linked+=1
    else:seen[h]=p
  for folder in [d/'board_run',d/'before_reprogram']:
   for name in ['payload.bin','package.tar.gz']:
    p=folder/name
    if p.exists():freed+=p.stat().st_size;p.unlink();removed+=1
print(json.dumps({'removed_intermediates':removed,'identical_references_hardlinked':linked,'bytes_reclaimed_approx':freed,'active_run_preserved':active}))
