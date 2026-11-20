#!/usr/bin/env python3
"""Paired gather medians and a unified, explicit five-method report."""
import collections,json,statistics
from pathlib import Path
HERE=Path(__file__).resolve().parent;OUT=HERE/'board_runs';SHARED=HERE.parents[1]
TAGS=['L2_V1024','L4_V2048','L2_V4096','L4_V4096','L4_V512'];LAYERS=['conv1_1','conv1_2','conv2_1','conv2_2'];METHODS=['direct_gather_untiled','direct_gather_tiled']
def read_groups(path):return json.loads(path.read_text())['groups'] if path.exists() else []
def cell(g):
 if g is None:return 'n/a'
 counts=g.get('counts',{});n=counts.get('PASS',0)
 if g.get('median') is not None:return f"{g['median']/1e6:.3f}"+(f' ({n}/3)' if n<3 else '')
 if counts:return ', '.join(f'{key}:{value}' for key,value in counts.items())
 return 'pending'
def main():
 OUT.mkdir(exist_ok=True);plan=json.loads((HERE/'task_plan.json').read_text())['runs'];records=[]
 for row in plan:
  p=OUT/f'g{row["task_id"]:04d}'/'FINAL.json'
  if p.exists():
   r=json.loads(p.read_text());assert r['row']==row;records.append(r)
 groups=[]
 for tag in TAGS:
  for layer in LAYERS:
   for method in METHODS:
    rs=[r for r in records if (r['row']['bitstream'],r['row']['layer'],r['row']['implementation'])==(tag,layer,method)]
    vals=[int(r['attempts'][0]['records'][0][2]) for r in rs if r['result']=='PASS']
    groups.append(dict(bitstream=tag,layer=layer,implementation=method,counts=dict(collections.Counter(r['result'] for r in rs)),cycles=vals,median=statistics.median(vals) if vals else None,min=min(vals) if vals else None,max=max(vals) if vals else None))
 state=json.loads((OUT/'status.json').read_text()) if (OUT/'status.json').exists() else {};runner=json.loads((HERE/'runner_status.json').read_text()) if (HERE/'runner_status.json').exists() else {}
 if runner.get('phase') in ('checking_ps_linux','waiting_for_ps_linux','waiting_for_full_batch_series'):state['phase']=runner['phase']
 summary=dict(phase=state.get('phase','not_started'),completed=len(records),planned=len(plan),counts=dict(collections.Counter(r['result'] for r in records)),groups=groups,timeout_seconds=60)
 (OUT/'SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
 paired={(g['bitstream'],g['layer'],g['implementation']):g for g in groups}
 historical=read_groups(SHARED/'direct_gather/fpga_single_sweep/matched/board_runs/SUMMARY.json');old={(g['bitstream'],g['layer']):g for g in historical if g['implementation']=='packed'}
 full={(g['bitstream'],g['layer']):g for g in read_groups(SHARED/'packed_full_batch/fpga_single_sweep/board_runs/SUMMARY.json')}
 tiledpack={(g['bitstream'],g['layer']):g for g in read_groups(SHARED/'packed_tiled/fpga_single_sweep/board_runs/SUMMARY.json')}
 lines=['# Unified dWeights comparison: packed and direct gather','',f"Paired gather progress: {len(records)}/{len(plan)}; {summary['counts']}. Phase: {summary['phase']}.",'',
  '**All numeric table entries are millions of cycles, median of3 numerical PASS runs unless marked(n/3).** All totals include padding and the complete dWeights operation; all required X/dY packing is inside the packed totals. Same runtime/data/60s executable deadline. No timeout is assigned a cycle value.','',
  '| Bitstream | Layer | Packed TN1/TN2 | Packed full TN32 | Flow packed | Direct gather untiled | Direct gather tiled |','|---|---|---:|---:|---:|---:|---:|']
 for tag in TAGS:
  for layer in LAYERS:
   key=(tag,layer);u=paired[(tag,layer,'direct_gather_untiled')];t=paired[(tag,layer,'direct_gather_tiled')]
   lines.append(f'| {tag} | {layer} | {cell(old.get(key))} | {cell(full.get(key))} | {cell(tiledpack.get(key))} | {cell(u)} | {cell(t)} |')
 lines+=['','n/a means the historical/full-batch packed baseline is not defined for that layer. pending means that case has not produced a terminal run. TIMEOUT/FAIL/TRAP counts are shown explicitly. The two gather columns are fresh paired measurements with identical R/S/LMUL; previous8s sweep minima are not substituted.','',
  '## Controlled cache-tiling comparison','','| Bitstream | Layer | Shared R / S / LMUL | Untiled PASS / TO | Tiled PASS / TO | Untiled / tiled time |','|---|---|---|---:|---:|---:|']
 ratios=[]
 for tag in TAGS:
  for layer in LAYERS:
   u=paired[(tag,layer,'direct_gather_untiled')];t=paired[(tag,layer,'direct_gather_tiled')];row=next(r for r in plan if r['bitstream']==tag and r['layer']==layer)
   complete=u['counts'].get('PASS',0)==3 and t['counts'].get('PASS',0)==3
   ratio=u['median']/t['median'] if complete else None
   counts=lambda g:f"{g['counts'].get('PASS',0)} / {g['counts'].get('TIMEOUT',0)}"
   lines.append(f"| {tag} | {layer} | {row['rows']} / {row['strips']} / m{row['lmul']} | {counts(u)} | {counts(t)} | {f'{ratio:.3f}×' if ratio else 'pending/censored'} |")
   ratios.append(dict(bitstream=tag,layer=layer,complete_pair=complete,untiled_over_tiled=ratio))
 lines+=['','Ratio>1 means cache tiling was faster for these fixed microkernel factors. Ratio is emitted only for3/3 PASS on both schedules. Removing cache tiles preserves register/SIMD blocking and direct vluxei loads; no packing is introduced.','',
  '[Protocol/source proofs](../../README.md) · [Raw paired CSV](measurements.csv). Packed columns use the separately completed matched-series medians; paired gather order alternates within each architecture/layer.']
 (OUT/'COMPARISON.md').write_text('\n'.join(lines)+'\n');(OUT/'UNIFIED_RESULTS.json').write_text(json.dumps(dict(paired_gather=summary,cache_ratios=ratios,historical_packed=historical,full_batch_packed=list(full.values()),flow_packed=list(tiledpack.values())),indent=2)+'\n')
 print(json.dumps({k:summary[k] for k in ['phase','completed','planned','counts']}))
if __name__=='__main__':main()
