from pathlib import Path
import json,hashlib,sys,os
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent;SWEEP=ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117'
jobs=json.loads((HERE/'jobs_operators.json').read_text());chosen={}
for job in jobs:
 for name,h in job['input_hashes'].items():chosen.setdefault(h,SWEEP/'inputs'/job['image_key']/name)
if '--link' not in sys.argv:
 (HERE/'fetch_inputs.txt').write_text(''.join(str(p.relative_to(ROOT))+'\n' for p in chosen.values()));print('Unique files',len(chosen))
else:
 for job in jobs:
  for name,h in job['input_hashes'].items():
   src=chosen[h];assert hashlib.sha256(src.read_bytes()).hexdigest()==h
   dst=SWEEP/'inputs'/job['image_key']/name;dst.parent.mkdir(parents=True,exist_ok=True)
   if not dst.exists():os.link(src,dst)
 print('All pinned inputs restored')
