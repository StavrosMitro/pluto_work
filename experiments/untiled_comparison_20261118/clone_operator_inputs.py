from pathlib import Path
import json,shutil,hashlib
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent;SWEEP=ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
jobs=json.loads((HERE/'jobs_operators.json').read_text())
for row in jobs:
 old=SWEEP/'inputs'/row['clone_from'];new=SWEEP/'inputs'/row['image_key'];new.mkdir(parents=True,exist_ok=True)
 for name,h in row['input_hashes'].items():
  src=HERE/'remote_inputs'/row['image_key']/name if name=='kernel.c' else old/name
  assert sha(src)==h,(src,h)
  shutil.copyfile(src,new/name)
(SWEEP/'inputs/jobs_untiled_ops.json').write_text(json.dumps(jobs,indent=2)+'\n')
print('Verified clones',len(jobs),flush=True)
