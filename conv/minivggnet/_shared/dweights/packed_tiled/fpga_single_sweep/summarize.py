#!/usr/bin/env python3
"""Three-run medians against the completed original packed/gather comparison."""
import collections,csv,json,re,statistics
from pathlib import Path
HERE=Path(__file__).resolve().parent;OUT=HERE/'board_runs'
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']
def main():
 OUT.mkdir(exist_ok=True);plan=json.loads((HERE/'task_plan.json').read_text())['runs'];records=[]
 for row in plan:
  p=OUT/f'g{row["task_id"]:04d}'/'FINAL.json'
  if p.exists():
   r=json.loads(p.read_text());assert r['row']==row
   text=(p.parent/'attempt1/result.txt').read_text()
   profile=re.findall(r'^PROFILE dy_pack=(\d+) x_im2col=(\d+) gemm=(\d+) combine=(\d+)$',text,re.M)
   r['profile']=dict(zip(['dy_pack','x_im2col','gemm','combine'],map(int,profile[0]))) if profile else None
   if r['result']=='PASS':assert r['profile'] is not None
   records.append(r)
 groups=[]
 for tag in TAGS:
  for layer in ['conv1_1','conv1_2','conv2_1','conv2_2']:
   rs=[r for r in records if (r['row']['bitstream'],r['row']['layer'])==(tag,layer)]
   passed=[r for r in rs if r['result']=='PASS'];cycles=[int(r['attempts'][0]['records'][0][2]) for r in passed]
   groups.append(dict(bitstream=tag,layer=layer,counts=dict(collections.Counter(r['result'] for r in rs)),cycles=cycles,
    median=statistics.median(cycles) if cycles else None,min=min(cycles) if cycles else None,max=max(cycles) if cycles else None,
    phase_medians={key:statistics.median([r['profile'][key] for r in passed]) for key in ['dy_pack','x_im2col','gemm','combine']} if passed else None))
 state=json.loads((OUT/'status.json').read_text()) if (OUT/'status.json').exists() else {}
 runner=json.loads((HERE/'runner_status.json').read_text()) if (HERE/'runner_status.json').exists() else {}
 if runner.get('phase') in ('checking_ps_linux','waiting_for_ps_linux'):state['phase']=runner['phase']
 summary=dict(phase=state.get('phase','not_started'),completed=len(records),planned=len(plan),counts=dict(collections.Counter(r['result'] for r in records)),groups=groups,timeout_seconds=60)
 (OUT/'SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
 with (OUT/'phase_measurements.csv').open('w',newline='') as f:
  names=['task_id','bitstream','layer','repeat','result','total','dy_pack','x_im2col','gemm','combine'];writer=csv.DictWriter(f,fieldnames=names);writer.writeheader()
  for r in records:
   writer.writerow(dict(task_id=r['task_id'],bitstream=r['row']['bitstream'],layer=r['row']['layer'],repeat=r['row']['repeat'],result=r['result'],total=r['attempts'][0]['records'][0][2] if r['result']=='PASS' else '',**(r['profile'] or {})))
 prior=HERE.parents[1]/'direct_gather/fpga_single_sweep/matched/board_runs/SUMMARY.json'
 old=json.loads(prior.read_text())['groups'] if prior.exists() else []
 lookup={(g['bitstream'],g['layer'],g['implementation']):g for g in old}
 fmt=lambda v:f'{v:,.0f}' if v is not None else '—'
 lines=['# Cache-tiled packed dWeights comparison','',f"Completed {len(records)}/{len(plan)}. {summary['counts']}. Executable limit: 60s.",'',
  'Total includes input padding, dY packing, X im2col packing, all GEMM calls and output combination. Three reset/load runs per case; medians use numerical PASS runs only.','',
  '| Bitstream | Layer | PASS / TO | Historical packed median | Flow packed median | Direct gather median | Flow / old packed |',
  '|---|---|---:|---:|---:|---:|---:|']
 for g in groups:
  if g['layer'] not in ['conv1_2','conv2_2']:continue
  p=lookup.get((g['bitstream'],g['layer'],'packed'),{});v=lookup.get((g['bitstream'],g['layer'],'gather'),{})
  pm=p.get('median');ratio=f"{g['median']/pm:.3f}×" if g['median'] and pm else '—'
  lines.append(f"| {g['bitstream']} | {g['layer']} | {g['counts'].get('PASS',0)} / {g['counts'].get('TIMEOUT',0)} | {fmt(pm)} | {fmt(g['median'])} | {fmt(v.get('median'))} | {ratio} |")
 lines+=['','## New packed method: component medians in cycles','','| Bitstream | Layer | Total | dY packing | X im2col packing | GEMM | Combine |','|---|---|---:|---:|---:|---:|---:|']
 for g in groups:
  p=g['phase_medians'] or {}
  lines.append(f"| {g['bitstream']} | {g['layer']} | {fmt(g['median'])} | {fmt(p.get('dy_pack'))} | {fmt(p.get('x_im2col'))} | {fmt(p.get('gemm'))} | {fmt(p.get('combine'))} |")
 lines+=['','Ratio below 1 means the new flow-packed implementation took fewer total cycles. A complete comparison requires 3/3 PASS for both methods; TIMEOUT has no cycle value. Component medians need not sum to the total median, and total includes additional padding/initialization/profiling overhead.',
  '','Cache selection is scalar and common to all VLENs. This compares concrete implementations and does not isolate a single instruction. Existing matched packed/gather records are read without modification.']
 (OUT/'COMPARISON.md').write_text('\n'.join(lines)+'\n');print(json.dumps({k:summary[k] for k in ['phase','completed','planned','counts']}))
if __name__=='__main__':main()
