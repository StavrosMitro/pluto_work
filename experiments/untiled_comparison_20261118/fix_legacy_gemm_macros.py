"""Isolate driver dimension macros from the unchanged Ara GEMM parameter names."""
from pathlib import Path
import json,hashlib
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
rows=json.loads((HERE/'LEGACY_FIXED_PLAN.json').read_text());fixed=[]
for row in rows:
 if not row['row'].get('extra_sources'):continue
 d=ROOT/row['directory'];p=d/'source.c';s=p.read_text()
 if 'push_macro("N")' not in s:
  old='#include "gemm32.c"';assert old in s
  s=s.replace(old,'#pragma push_macro("N")\n#pragma push_macro("P")\n#undef N\n#undef P\n#include "gemm32.c"\n#pragma pop_macro("P")\n#pragma pop_macro("N")')
  (d/'source_before_gemm_macro_fix.c.txt').write_text(p.read_text());p.write_text(s)
 assert hashlib.sha256((d/'kernel.c').read_bytes()).hexdigest()==row['untiled_sha256']
 fixed.append(row)
(HERE/'LEGACY_GEMM_PLAN.json').write_text(json.dumps(fixed,indent=2)+'\n');print('GEMM macro isolation:',len(fixed),'tasks; unchanged kernel/GEMM RVV code')
