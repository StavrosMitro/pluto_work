"""Alias legacy singleton axes with typed views; no memory copies or RVV edits."""
from pathlib import Path
import re,json,hashlib
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
plans=json.loads((HERE/'LEGACY_FIXED_PLAN.json').read_text());changed=[]
for row in plans:
 if row['row'].get('kernel_batch')!=1 or 'nhwc_fwd' not in row['case']:continue
 d=ROOT/row['directory'];p=d/'legacy.h';text=p.read_text()
 if 'legacy_storage_base_' in text:changed.append(row);continue
 def view(m):
  name,dims=m.groups();return ('/* Same storage; restore legacy singleton axes explicitly. */\n'
   'static float * const legacy_storage_base_'+name+' = (float*)'+name+';\n'
   '#undef '+name+'\n#define '+name+' (*(float (*)'+dims+')legacy_storage_base_'+name+')')
 fixed,n=re.subn(r'extern float (I|W|bias|O)((?:\[[^\]]+\])+);',view,text);assert n==4
 (d/'legacy_before_views.h.txt').write_text(text);p.write_text(fixed)
 assert hashlib.sha256((d/'kernel.c').read_bytes()).hexdigest()==row['untiled_sha256']
 changed.append(row)
(HERE/'LEGACY_VIEWS_PLAN.json').write_text(json.dumps(changed,indent=2)+'\n');print('Typed-view header fixes',len(changed),'unchanged RVV source hashes')
