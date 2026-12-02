"""Publish measured same-blocking tiled/untiled comparisons, preserving outcomes."""
from pathlib import Path
import json,csv,statistics,collections,argparse,time
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[1]
def read(p,default):return json.loads(p.read_text()) if p.exists() else default
def refresh():
 records=[]
 shared={}
 for folder in ('operators_board','dense_board','update_board','legacy_board'):
  for p in (HERE/folder).glob('g*/FINAL.json'):
   r=read(p,{});v=r['attempts'][-1].get('records',[])
   shared[(r['row']['layer'],r['row']['bitstream'],r['row']['rvv_sha256'])]=dict(result=r['result'],cycles=int(v[0][2]) if v else None,final=str(p.relative_to(ROOT)),source_sha256=r['row']['rvv_sha256'],binary_sha256=r['binary_sha256'])
 for planfile,folder in [('OPERATOR_PLAN.json','operators_board'),('DENSE_PLAN.json','dense_board'),('UPDATE_PLAN.json','update_board'),('LEGACY_PLAN.json','legacy_board')]:
  plans=read(HERE/planfile,[]);actual=dict(shared)
  for p in (HERE/folder).glob('g*/FINAL.json'):
   r=read(p,{});v=r['attempts'][-1].get('records',[])
   actual[(r['row']['layer'],r['row']['bitstream'],r['row']['rvv_sha256'])]=dict(result=r['result'],cycles=int(v[0][2]) if v else None,final=str(p.relative_to(ROOT)),source_sha256=r['row']['rvv_sha256'],binary_sha256=r['binary_sha256'])
  for x in plans:
   key=(x['case'],x['architecture'],x['untiled_sha256']);a=actual.get(key)
   if x.get('already_untiled') and planfile=='OPERATOR_PLAN.json':a=dict(result='ALREADY_UNTILED',cycles=x['cycles'],final=x['evidence'],source_sha256=x['untiled_sha256'])
   baseline=x.get('cycles');baseline_status=x.get('status','UNKNOWN')
   # New update/fused and legacy controls are paired within the current suite.
   if planfile=='UPDATE_PLAN.json':
    label=x['case'].rsplit('_',1)[0];control=next((y for y in plans if y['architecture']==x['architecture'] and y['case']==label+'_tiled'),None)
    if x.get('cache_tiling'):continue
    c=actual.get((control['case'],control['architecture'],control['untiled_sha256'])) if control else None
    baseline=c['cycles'] if c else None;baseline_status=c['result'] if c else 'PENDING'
   if planfile=='LEGACY_PLAN.json':
    if x['variant']=='tiled_control':continue
    control=next((y for y in plans if y['architecture']==x['architecture'] and y['logical_case']==x['logical_case'] and y['variant']=='tiled_control'),None)
    c=actual.get((control['case'],control['architecture'],control['untiled_sha256'])) if control else None
    baseline=c['cycles'] if c else None;baseline_status=c['result'] if c else ('ALREADY_UNTILED' if x['already_untiled'] else 'PENDING')
   cycles=a['cycles'] if a else None
   ratio=cycles/baseline if cycles is not None and baseline else None
   qualified=bool(a and a['result']=='PASS' and baseline_status=='PASS')
   records.append(dict(family=x['family'],case=x.get('logical_case',x['case']),architecture=x['architecture'],lmul=x['row']['lmul'],factors=x['row'].get('factors',{}),tiled_cycles=baseline,untiled_cycles=cycles,tiling_speedup=ratio,tiled_result=baseline_status,untiled_result=a['result'] if a else 'PENDING',validated_pair=qualified,already_untiled=x.get('already_untiled',False),source=x['untiled_source'],raw_result=a.get('final') if a else None,comparison_id=x['comparison_id']))
 # Existing matched gather pairs: use per-variant medians of three real repetitions.
 base=ROOT/'conv/tilemind_flow/minivggnet/_shared/dweights/gather_comparison';proof=read(base/'shared_microkernel_proof.json',[]);measurements=read(base/'fpga_single_sweep/board_runs/RESULTS.json',[])
 for pr in proof:
  tag=pr['bitstream']
  if tag=='L4_V512':continue
  values={}
  for kind in ('direct_gather_tiled','direct_gather_untiled'):
   selected=[r for r in measurements if r['row']['layer']==pr['layer'] and r['row']['bitstream']==tag and r['row']['implementation']==kind and r['result']=='PASS']
   values[kind]=statistics.median(int(r['attempts'][-1]['records'][0][2]) for r in selected) if selected else None
  t,u=values['direct_gather_tiled'],values['direct_gather_untiled']
  records.append(dict(family='existing_matched_gather',case=pr['layer']+'_nchw_dweights_gather',architecture=tag,lmul=pr['lmul'],factors=dict(rows=pr['rows'],strips=pr['strips']),tiled_cycles=t,untiled_cycles=u,tiling_speedup=u/t if t and u else None,tiled_result='PASS' if t else 'MISSING',untiled_result='PASS' if u else 'MISSING',validated_pair=bool(t and u),already_untiled=False,source=pr['untiled_source'],raw_result=str((base/'fpga_single_sweep/board_runs/RESULTS.json').relative_to(ROOT)),comparison_id=None))
 fields=list(records[0]) if records else []
 with (HERE/'comparisons.csv').open('w') as f:
  w=csv.DictWriter(f,fields);w.writeheader();w.writerows(records)
 (HERE/'COMPARISONS.json').write_text(json.dumps(records,indent=2)+'\n')
 lines=['# Ίδιο register blocking: tiled έναντι untiled','', 'Ορισμός: **tiling speedup = untiled cycles / tiled cycles**. Πάνω από 1× ευνοεί το tiling. Full MiniVGGNet, batch32. L4_V512 excluded. Standalone layers, με εξαίρεση τα ρητά ζητημένα fused dWeights+update.', '', 'Τα νέα runs είναι μονές μετρήσεις· οι ήδη μετρημένες gather συγκρίσεις χρησιμοποιούν τη διάμεσο τριών επαναλήψεων. Οι BN και update bit-exact αποκλίσεις διατηρούνται ως τέτοιες, με υπόθεση στρογγυλοποίησης όπου δεν έχει αποδειχθεί ανά στοιχείο. Οι αντίστοιχοι χρόνοι είναι προσωρινοί και δεν αποτελούν verified PASS speedups.', '', 'Ίδια LMUL, factors, vector packets και buffering. Αλλάζουν μόνο cache domains/partial-sum boundaries και τα αναγκαία cleanup bounds. Το καλύτερο tiled unroll δεν εγγυάται το καλύτερο untiled unroll. `ALREADY_UNTILED` σημαίνει επαναχρησιμοποίηση υπάρχουσας μέτρησης ίδιου κώδικα, όχι νέο run.', '', '| Case | Bitstream | Tiled cycles | Untiled cycles | Untiled/tiled | Untiled outcome | Verified pair |','|---|---|---:|---:|---:|---|---|']
 for r in records:
  lines.append('| '+r['case']+' | '+r['architecture']+' | '+str(r['tiled_cycles'] if r['tiled_cycles'] is not None else '—')+' | '+str(r['untiled_cycles'] if r['untiled_cycles'] is not None else '—')+' | '+(f'{r["tiling_speedup"]:.4f}×' if r['tiling_speedup'] is not None else '—')+' | '+r['untiled_result']+' | '+('yes' if r['validated_pair'] else 'no')+' |')
 lines+=['','[CSV ανά layer/architecture](comparisons.csv) · [Πλήρη records και raw-result paths](COMPARISONS.json) · [Αρχική επιλογή](SELECTION.json)']
 (HERE/'RESULTS.md').write_text('\n'.join(lines)+'\n')
 print('Recorded',len(records),'new measured',sum(r['untiled_cycles'] is not None and r['family']!='existing_matched_gather' and not r['already_untiled'] for r in records),flush=True)
 return records
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--watch',action='store_true');a=p.parse_args()
 while True:
  refresh()
  if not a.watch:break
  q=read(HERE/'QUEUE_STATUS.json',{})
  if q.get('phase') in ('finished','error','stopped'):break
  time.sleep(20)
