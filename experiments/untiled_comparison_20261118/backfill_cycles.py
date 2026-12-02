"""Recover recorded timings from immutable FINAL records; no FPGA reruns."""
from pathlib import Path
import ast,csv,hashlib,json
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
worker=ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/worker.py'
node=next(n for n in ast.parse(worker.read_text()).body if isinstance(n,ast.FunctionDef) and n.name=='measured_cycles')
ns={};exec(compile(ast.fix_missing_locations(ast.Module(body=[node],type_ignores=[])),str(worker),'exec'),ns);cycles_for=ns['measured_cycles']
folders=[HERE/n for n in ['operators_board','dense_board','update_board','legacy_board']]
folders += [ROOT/'experiments/tilemind_flow/operators'/name/'board_runs' for name in ['bn_seed_alignment_20261118','batchnorm_training_20261118','batchnorm_full_20261118']]
folders += [ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/board_runs']
results=[]
for folder in folders:
 table=folder/'measurements.csv'
 if not table.exists():continue
 entries={};hashes={}
 for p in folder.glob('*/FINAL.json'):
  raw=p.read_bytes();r=json.loads(raw);hashes[str(p)]=hashlib.sha256(raw).hexdigest();entries[int(r['task_id'])]=r
 with table.open(newline='') as f:reader=csv.DictReader(f);fields=reader.fieldnames;rows=list(reader)
 if not fields or 'cycles' not in fields or 'task_id' not in fields:continue
 changed=0;numerical=0;completed=0
 for row in rows:
  result=entries.get(int(row['task_id']))
  if result is None:continue
  cycles=cycles_for(result)
  if cycles is None:continue
  completed+=1;numerical+=result['result']=='NUMERICAL_FAIL'
  if row['cycles']!=str(cycles):row['cycles']=str(cycles);changed+=1
 if changed:
  tmp=table.with_suffix('.csv.tmp')
  with tmp.open('w',newline='') as f:w=csv.DictWriter(f,fields);w.writeheader();w.writerows(rows)
  tmp.replace(table)
 assert all(hashlib.sha256(Path(p).read_bytes()).hexdigest()==h for p,h in hashes.items())
 results.append(dict(directory=str(folder.relative_to(ROOT)),rows=len(rows),cycles_available=completed,numerical_fail_cycles=numerical,updated=changed,final_records_unchanged=True))
(HERE/'CYCLE_BACKFILL.json').write_text(json.dumps(results,indent=2)+'\n')
for r in results:print(r['directory'],'updated',r['updated'],'NUMERICAL_FAIL with cycles',r['numerical_fail_cycles'])
