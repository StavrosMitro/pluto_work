from pathlib import Path
import json,collections,hashlib
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
TAGS=('L2_V1024','L4_V2048','L2_V4096','L4_V4096')
rows=[]
def add(row,cycles,status,evidence,family,source=None):
 tag=row.get('bitstream');case=row.get('case') or row.get('layer')
 if tag not in TAGS or not cycles:return
 source=source or row.get('source')
 if not source:return
 p=ROOT/source
 if not p.exists():return
 if row.get('rvv_sha256') and hashlib.sha256(p.read_bytes()).hexdigest()!=row['rvv_sha256']:return
 rows.append(dict(family=family,case=case,operation=row.get('operation'),architecture=tag,cycles=int(cycles),status=status,source=source,evidence=str(evidence.relative_to(ROOT)),row=row))
for family,name in [('pool_forward','maxpool_forward_20261117'),('pool_backward','maxpool_backward_20261118'),('bn','bn_seed_alignment_20261118')]:
 p=ROOT/'experiments/tilemind_flow/operators'/name/'MEASUREMENTS.json';data=json.loads(p.read_text())
 for x in data['measurements']:
  if x['result']!='PASS' and family!='bn':continue
  if x.get('cycles') is None:
   final=json.loads((ROOT/x['final']).read_text());cycles=final['attempts'][-1]['records'][0][2];row=final['row']
  else:cycles=x['cycles'];row=dict(x,bitstream=x['architecture'],layer=x['case'])
  add(row,cycles,x['result'],p,family)
for p in (ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/board_runs').glob('fc*/FINAL.json'):
 x=json.loads(p.read_text());r=x['row']
 if x['result']!='PASS' or r.get('operation') not in ('fwd','dweights'):continue
 r=dict(r,case=r['layer']+'_'+r['operation']);records=x['attempts'][-1]['records']
 if records:add(r,records[0][2],x['result'],p,'fc',f'fc/tilemind_flow/minivggnet/history/{r["layer"]}/{r["source"]}')
for p in (ROOT/'conv/flat_compaction_exploration/next_stages').glob('id*/FINAL.json'):
 x=json.loads(p.read_text());r=x['row']
 if x['result']!='PASS' or not x.get('values'):continue
 add(r,x['values'][0][2],x['result'],p,'conv',('experiments/tilemind_flow/tilemind/minivgg_double_buffer_20261112/' if r['case'].startswith(('conv1_1_','conv2_1_')) else 'conv/tilemind_prepared_20261113_baseline_sources/')+r['source'])
# Older singles and first-position group results retain immutable source_rows.
for base in ['single_sweep','group_sweep','single_v2048','four_v2048']:
 for p in (ROOT/'conv/flat_compaction_exploration'/base).glob('*/board_run/status.json'):
  x=json.loads(p.read_text());sources=p.parent.parent/'source_rows.json'
  if not sources.exists():continue
  ss=json.loads(sources.read_text())
  for rec in x.get('values',[]):
   idx=int(rec[0]);
   if len(ss)>1 and idx!=0:continue
   if idx>=len(ss) or int(rec[4])!=0:continue
   r=ss[idx];add(r,rec[2],'PASS',p,'conv',('experiments/tilemind_flow/tilemind/minivgg_double_buffer_20261112/' if r['case'].startswith(('conv1_1_','conv2_1_')) else 'conv/tilemind_prepared_20261113_baseline_sources/')+r['source'])
# Current dW implementation variants; keep implementations separate for a fair pair.
for p in (ROOT/'conv/patched_pluto_flow/minivggnet/_shared/dweights').glob('*/fpga_single_sweep/board_runs/g*/FINAL.json'):
 x=json.loads(p.read_text());r=x['row'];recs=x['attempts'][-1].get('records',[])
 if x['result']=='PASS' and recs:
  r=dict(r,case=r['layer']+'_nchw_dweights_'+r.get('implementation','direct'))
  add(r,recs[0][2],'PASS',p,'conv_dw')
best={}
for x in rows:
 key=(x['family'],x['case'],x['architecture'])
 if key not in best or x['cycles']<best[key]['cycles']:best[key]=x
out=sorted(best.values(),key=lambda x:(x['family'],x['case'],TAGS.index(x['architecture'])))
for i,x in enumerate(out):x['comparison_id']=i
(HERE/'SELECTION.json').write_text(json.dumps(out,indent=2)+'\n')
print('Candidates',len(rows),'selected',len(out));print(collections.Counter(x['family'] for x in out))
print('Cases by family:')
for family in sorted({x['family'] for x in out}):print(family,sorted({x['case'] for x in out if x['family']==family}))
