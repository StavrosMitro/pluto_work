#!/usr/bin/env python3
"""Summarize actual terminal FPGA records; never treat failures as timings."""
from collections import Counter,defaultdict
import json
from pathlib import Path

HERE=Path(__file__).resolve().parent
def main():
    out=HERE/'board_runs';records=[]
    for p in sorted(out.glob('g*/FINAL.json')):records.append(json.loads(p.read_text()))
    state=json.loads((out/'status.json').read_text()) if (out/'status.json').exists() else {}
    planned=len(json.loads((HERE/'task_plan.json').read_text())['runs'])
    counts=Counter(r['result'] for r in records);groups=defaultdict(list)
    for r in records:groups[(r['row']['layer'],r['row']['bitstream'])].append(r)
    rows=[]
    for (layer,tag),items in sorted(groups.items()):
        passed=[r for r in items if r['result']=='PASS']
        best=min(passed,key=lambda r:int(r['attempts'][-1]['records'][0][2])) if passed else None
        rows.append(dict(layer=layer,bitstream=tag,counts=dict(Counter(r['result'] for r in items)),
                         best_pass=(dict(task_id=best['task_id'],cycles=int(best['attempts'][-1]['records'][0][2]),
                                         name=best['row']['name'],lmul=best['row']['lmul'],rows=best['row']['rows'],
                                         strips=best['row']['strips']) if best else None)))
    summary=dict(phase=state.get('phase','not_started'),completed=len(records),planned=planned,counts=dict(counts),groups=rows,
                 timing_scope='padding dense X + generated gather dWeights, one batch32 call, dataset0',
                 timeout_seconds=20,repeat_policy='one attempt per task; no performance repeat study',fpga_executed=bool(records))
    out.mkdir(parents=True,exist_ok=True)
    (out/'SUMMARY.json').write_text(json.dumps(summary,indent=2)+'\n')
    lines=['# FPGA gather dWeights — original timeouts rerun with 20s','',f'Phase: {summary["phase"]}. Completed: {len(records)}/{planned}.',
           '',f'Counts: {dict(counts)}.','',
           'Total includes padding + one gather dWeights batch32 call. Geometry offsets setup is outside total.',
           'Each task has one attempt, no retry; reprogram after five consecutive timeouts.',
           'Times below are only numerical PASS runs. They are single-run minima among candidates, not repeated statistical estimates.',
           '', '| Layer | Bitstream | PASS | Numerical FAIL | Timeout | Trap | Best PASS cycles | Kernel |',
           '|---|---|---:|---:|---:|---:|---:|---|']
    for r in rows:
        c=r['counts'];b=r['best_pass'];name=b['name'] if b else '—';cycles=b['cycles'] if b else '—'
        lines.append(f'| {r["layer"]} | {r["bitstream"]} | {c.get("PASS",0)} | {c.get("NUMERICAL_FAIL",0)} | {c.get("TIMEOUT",0)} | {c.get("TRAP",0)} | {cycles} | {name} |')
    (out/'RESULTS.md').write_text('\n'.join(lines)+'\n')
    print(json.dumps({k:summary[k] for k in ('phase','completed','planned','counts')}))

if __name__=='__main__':main()
