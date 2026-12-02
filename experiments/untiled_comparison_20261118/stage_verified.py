"""Pin remote-validated inputs locally, deduplicating large expected fixtures."""
from pathlib import Path
import json,hashlib,sys,os
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
name=sys.argv[1];built=json.loads((HERE/('BUILT_'+name+'.json')).read_text());assert built['status']=='READY'
chosen={}
for image in built['images']:
 for f,h in image['inputs']['files'].items():chosen.setdefault(h,ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/inputs'/image['image_key']/f)
if '--link' not in sys.argv:
 (HERE/('fetch_'+name+'.txt')).write_text(''.join(str(p.relative_to(ROOT))+'\n' for p in chosen.values()));print(name,'unique files',len(chosen))
else:
 for image in built['images']:
  for f,h in image['inputs']['files'].items():
   src=chosen[h];assert hashlib.sha256(src.read_bytes()).hexdigest()==h,src
   dst=ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/inputs'/image['image_key']/f;dst.parent.mkdir(parents=True,exist_ok=True)
   if not dst.exists():os.link(src,dst)
 print('Linked pinned inputs',name)
