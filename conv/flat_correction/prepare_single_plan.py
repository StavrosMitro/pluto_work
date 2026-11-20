import json,pathlib,re
B=pathlib.Path(__file__).resolve().parent;Q=B/'single_sweep';Q.mkdir(exist_ok=True)
old=B/'group_sweep';groups=json.loads((old/'plan.json').read_text());tasks=[];kept=[]
for gi,rows in enumerate(groups):
 folder=old/f'g{gi:04d}';status=folder/'board_run/status.json'
 done=json.loads(status.read_text()) if status.exists() else {}
 values={int(v[0]):v for v in done.get('values',[])}
 for pos,row in enumerate(rows):
  entry=dict(row,previous_group=gi,previous_position=pos,previous_result=done.get('result','NOT_RUN'))
  if pos==0 and 0 in values and values[0][4]=='0':kept.append(entry)
  else:tasks.append(entry)
(Q/'plan.json').write_text(json.dumps({'policy':'One kernel per executable; preserve verified first positions; rerun all later positions; same PL within bitstream, timeout triggers fresh PL and one retry','keep':kept,'run':tasks},indent=2))
print('Keep first-position PASS:',len(kept),'single runs:',len(tasks),'flat forward:',sum(r['case'].endswith('_flat_fwd') for r in tasks))
