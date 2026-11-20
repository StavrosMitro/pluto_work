#!/usr/bin/env python3
"""Summarize terminal matched runs; never treat a timeout as a cycle result."""
import collections,csv,json,re,statistics
from pathlib import Path
HERE=Path(__file__).resolve().parent
OUT=HERE/'board_runs'
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']
def main():
 plan=json.loads((HERE/'task_plan.json').read_text())['runs'];records=[]
 for row in plan:
  p=OUT/f'g{row["task_id"]:04d}'/'FINAL.json'
  if p.exists():
   r=json.loads(p.read_text());assert r['row']==row
   log=p.parent/'attempt1/result.txt';text=log.read_text() if log.exists() else ''
   r['stages']=[s for s in ['initialize','offsets','compute','validate'] if 'STAGE '+s in text]
   done=re.search(r'DONE after (\d+)s',text)
   r['poll_done_seconds']=int(done[1]) if done else None
   records.append(r)
 groups={}
 for tag in TAGS:
  for layer in ['conv1_2','conv2_2']:
   for impl in ['packed','gather']:
    rs=[r for r in records if (r['row']['bitstream'],r['row']['layer'],r['row']['implementation'])==(tag,layer,impl)]
    vals=[int(r['attempts'][0]['records'][0][2]) for r in rs if r['result']=='PASS']
    groups[(tag,layer,impl)]={'bitstream':tag,'layer':layer,'implementation':impl,'counts':dict(collections.Counter(r['result'] for r in rs)),
       'cycles':vals,'median':statistics.median(vals) if vals else None,'min':min(vals) if vals else None,'max':max(vals) if vals else None,
       'tasks':[r['task_id'] for r in rs],'timeout_stages':[r['stages'] for r in rs if r['result']=='TIMEOUT']}
 with (OUT/'diagnostics.csv').open('w',newline='') as f:
  fields=['task_id','bitstream','layer','implementation','repeat','result','cycles','poll_done_seconds','last_stage']
  writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader()
  for r in records:
   row=r['row'];writer.writerow(dict(task_id=r['task_id'],bitstream=row['bitstream'],layer=row['layer'],implementation=row['implementation'],repeat=row['repeat'],result=r['result'],cycles=r['attempts'][0]['records'][0][2] if r['result']=='PASS' else '',poll_done_seconds=r['poll_done_seconds'],last_stage=r['stages'][-1] if r['stages'] else 'before initialize'))
 counts=dict(collections.Counter(r['result'] for r in records));state=json.loads((OUT/'status.json').read_text()) if (OUT/'status.json').exists() else {}
 summary={'completed':len(records),'planned':len(plan),'phase':state.get('phase'),'counts':counts,'timeout_seconds':60,'groups':list(groups.values())}
 OUT.mkdir(exist_ok=True);(OUT/'SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
 lines=['# Matched packed im2col versus direct gather','',f'Completed: {len(records)}/{len(plan)}; {counts}. Common executable timeout: 60 seconds.','',
  'Three independent reset/load runs per implementation, alternating order. No warmup. Cycles include padding plus complete dWeights, including packing for the packed method. Offsets setup and validation are outside timing.','',
  '| Bitstream | Layer | Packed PASS / TO | Gather PASS / TO | Packed median cycles | Gather median cycles | Gather / packed |','|---|---|---:|---:|---:|---:|---:|']
 for tag in TAGS:
  for layer in ['conv1_2','conv2_2']:
   p,g=(groups[(tag,layer,i)] for i in ['packed','gather'])
   fmt=lambda x:f"{x['counts'].get('PASS',0)} / {x['counts'].get('TIMEOUT',0)}"
   med=lambda x:f"{x['median']:,.0f}" if x['median'] is not None else '—'
   ratio=f"{g['median']/p['median']:.3f}×" if p['median'] and g['median'] else '—'
   lines.append(f"| {tag} | {layer} | {fmt(p)} | {fmt(g)} | {med(p)} | {med(g)} | {ratio} |")
 lines += ['', 'Ratio above 1 means gather took more cycles. Only PASS records contribute; a cell with fewer than three PASS runs is incomplete or censored and is not a complete three-run comparison.', '',
 '## Individual groups', '', '| Bitstream | Layer | Method | Min / median / max cycles |', '|---|---|---|---:|']
 for g in groups.values():
  vals=' / '.join(f'{g[k]:,.0f}' for k in ['min','median','max']) if g['median'] is not None else '—'
  lines.append(f"| {g['bitstream']} | {g['layer']} | {g['implementation']} | {vals} |")
 lines+=['','See [protocol and implementation limits](../README.md) and [raw CSV](measurements.csv).',
 'The gather choice is the prior fastest PASS; conv1_2 V512/V1024 use a prespecified R13/S1/m2 candidate because all prior runs timed out. This comparison does not isolate the gather instruction from differences in cache/register blocking.']
 (OUT/'COMPARISON.md').write_text('\n'.join(lines)+'\n')
 print(json.dumps({k:summary[k] for k in ['phase','completed','planned','counts']}))
if __name__=='__main__':main()
