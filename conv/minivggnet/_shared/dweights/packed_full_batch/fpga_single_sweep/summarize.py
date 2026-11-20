#!/usr/bin/env python3
import collections,csv,json,re,statistics
from pathlib import Path
HERE=Path(__file__).resolve().parent;OUT=HERE/'board_runs'
TAGS=['L2_V1024','L4_V2048','L2_V4096','L4_V4096','L4_V512']
def main():
 OUT.mkdir(exist_ok=True);plan=json.loads((HERE/'task_plan.json').read_text())['runs'];records=[]
 for row in plan:
  p=OUT/f'g{row["task_id"]:04d}'/'FINAL.json'
  if p.exists():
   r=json.loads(p.read_text());assert r['row']==row;records.append(r)
   if r['result']=='PASS':assert r['attempts'][0]['full_batch_profile']['panels']==1
 groups=[]
 for tag in TAGS:
  for layer in ['conv1_2','conv2_2']:
   rs=[r for r in records if (r['row']['bitstream'],r['row']['layer'])==(tag,layer)];passed=[r for r in rs if r['result']=='PASS'];vals=[int(r['attempts'][0]['records'][0][2]) for r in passed]
   groups.append(dict(bitstream=tag,layer=layer,counts=dict(collections.Counter(r['result'] for r in rs)),cycles=vals,median=statistics.median(vals) if vals else None,
    phase_medians={key:statistics.median([r['attempts'][0]['full_batch_profile'][key] for r in passed]) for key in ['pack','gemm','combine']} if passed else None))
 state=json.loads((OUT/'status.json').read_text()) if (OUT/'status.json').exists() else {}
 runner=json.loads((HERE/'runner_status.json').read_text()) if (HERE/'runner_status.json').exists() else {}
 if runner.get('phase') in ('checking_ps_linux','waiting_for_ps_linux'):state['phase']=runner['phase']
 summary=dict(phase=state.get('phase','not_started'),completed=len(records),planned=len(plan),counts=dict(collections.Counter(r['result'] for r in records)),groups=groups,timeout_seconds=60)
 (OUT/'SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
 with (OUT/'phase_measurements.csv').open('w',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=['task_id','layer','bitstream','repeat','result','total','pack','gemm','combine','panels']);writer.writeheader()
  for r in records:
   row=r['row'];writer.writerow(dict(task_id=r['task_id'],layer=row['layer'],bitstream=row['bitstream'],repeat=row['repeat'],result=r['result'],total=r['attempts'][0]['records'][0][2] if r['result']=='PASS' else '',**r['attempts'][0].get('full_batch_profile',{})))
 oldpath=HERE.parents[1]/'direct_gather/fpga_single_sweep/matched/board_runs/SUMMARY.json';tiledpath=HERE.parents[1]/'packed_tiled/fpga_single_sweep/board_runs/SUMMARY.json'
 old=json.loads(oldpath.read_text())['groups'];tiled=json.loads(tiledpath.read_text())['groups'];lookup={(g['bitstream'],g['layer'],g['implementation']):g for g in old};tlookup={(g['bitstream'],g['layer']):g for g in tiled}
 fmt=lambda v:f'{v:,.0f}' if v is not None else '—'
 lines=['# Historical packed GEMM: full batch versus batch blocking','',f"Completed {len(records)}/{len(plan)}. {summary['counts']}. Deadline60s.",'',
  'All totals include padding, packing X and dY, GEMM and combine. Full batch uses TN32 / exactly one top-level panel. Three reset/load attempts per case; numerical PASS medians only. The copied16-row register microkernel is unchanged.','',
  '| Bitstream | Layer | Full batch PASS / TO | Historical TN1/TN2 | Full batch TN32 | Flow tiled packed | Direct gather | Full / historical |',
  '|---|---|---:|---:|---:|---:|---:|---:|']
 for g in groups:
  oldg=lookup.get((g['bitstream'],g['layer'],'packed'),{});ga=lookup.get((g['bitstream'],g['layer'],'gather'),{});ti=tlookup.get((g['bitstream'],g['layer']),{})
  om=oldg.get('median');ratio=f"{g['median']/om:.3f}×" if g['median'] and om else '—'
  lines.append(f"| {g['bitstream']} | {g['layer']} | {g['counts'].get('PASS',0)} / {g['counts'].get('TIMEOUT',0)} | {fmt(om)} | {fmt(g['median'])} | {fmt(ti.get('median'))} | {fmt(ga.get('median'))} | {ratio} |")
 lines+=['','## Full-batch component medians (cycles)','','| Bitstream | Layer | Total | X+dY packing | GEMM | Combine |','|---|---|---:|---:|---:|---:|']
 for g in groups:
  p=g['phase_medians'] or {};lines.append(f"| {g['bitstream']} | {g['layer']} | {fmt(g['median'])} | {fmt(p.get('pack'))} | {fmt(p.get('gemm'))} | {fmt(p.get('combine'))} |")
 lines+=['','Require3/3 PASS for a full repeated comparison. TIMEOUT is not a numeric timing. Executable deadline includes untimed BSS initialization; full-batch scratch is much larger. Stage logs must be inspected before assigning a timeout cause.','',
  'The only hardware-source changes from the historical baseline are DW_TN32 and entry renaming. See [provenance and memory](../../README.md).']
 (OUT/'COMPARISON.md').write_text('\n'.join(lines)+'\n');print(json.dumps({k:summary[k] for k in ['phase','completed','planned','counts']}))
if __name__=='__main__':main()
