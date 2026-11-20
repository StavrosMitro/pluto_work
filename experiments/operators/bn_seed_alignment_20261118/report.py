#!/usr/bin/env python3
"""Publish verified real FPGA cycles; optionally watch the sweep to completion."""
import argparse
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import time

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']


def save(path,data):
    temporary=path.with_suffix(path.suffix+'.tmp')
    temporary.write_text(json.dumps(data,indent=2)+'\n');temporary.replace(path)


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--watch',action='store_true')
    args=parser.parse_args()
    catalogue={r['source']:r for r in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text())}
    plan=json.loads((HERE/'UNROLL_PLAN.json').read_text());expected=plan['runs']
    cache={};sources=set()
    while True:
        policy=json.loads((HERE/'EXECUTION_POLICY.json').read_text()) if (HERE/'EXECUTION_POLICY.json').exists() else {}
        excluded=set(policy.get('excluded_bitstreams',[]))
        expected=sum(1 for entry in catalogue.values() for tag in TAGS
                     if tag not in excluded and int(tag.split('_V')[1]) in entry['vlens'])
        rows=[];states={}
        for folder in ('board_runs',):
            base=HERE/folder
            if (base/'status.json').exists():states[folder]=json.loads((base/'status.json').read_text())
            for final in sorted(base.glob('g*/FINAL.json')):
                if str(final) not in cache:
                    result=json.loads(final.read_text());row=result['row'];entry=catalogue[row['source']]
                    if row['bitstream'] in excluded:continue
                    assert entry['source_sha256']==row['rvv_sha256']
                    assert int(row['bitstream'].split('_V')[1]) in entry['vlens']
                    assert row['lmul']==entry['lmul'] and row['outputs']==(2*32*entry['C']*entry['S']+(7 if entry['mode']=='forward' else 5)*entry['C'])
                    if entry['source'] not in sources:
                        assert hashlib.sha256((ROOT/entry['source']).read_bytes()).hexdigest()==entry['source_sha256']
                        sources.add(entry['source'])
                    attempt=result['attempts'][-1]
                    assert attempt['reset_load'] and attempt['ddr_binary_verified']
                    raw=final.parent/'attempt1/result.txt'
                    assert hashlib.sha256(raw.read_bytes()).hexdigest()==attempt['result_sha256']
                    cache[str(final)]=dict(case=row['layer'],architecture=row['bitstream'],
                        kind=row['kind'],lmul=row['lmul'],factors=row['factors'],
                        result=result['result'],cycles=int(attempt['records'][0][2]) if result['result'] in ('PASS','NUMERICAL_FAIL') and attempt['records'] else None,
                        source=row['source'],source_sha256=row['rvv_sha256'],
                        binary_sha256=result['binary_sha256'],timestamp_utc=attempt['timestamp_utc'],
                        raw_log=str(raw.relative_to(ROOT)),final=str(final.relative_to(ROOT)))
                if cache[str(final)]['architecture'] not in excluded:rows.append(cache[str(final)])
        counts=dict(Counter(r['result'] for r in rows))
        status='COMPLETE' if len(rows)==expected else ('QUEUED' if not states else 'RUNNING')
        queue=json.loads((HERE/'QUEUE_STATUS.json').read_text()) if (HERE/'QUEUE_STATUS.json').exists() else {}
        if queue.get('phase')=='error':status='NEEDS_ATTENTION'
        if any(s['phase'] in ('error','stopped') for s in states.values()):status='NEEDS_ATTENTION'
        groups={}
        for row in rows:
            group=groups.setdefault((row['case'],row['architecture']),dict(simple=None,best=None))
            if row['result']!='PASS':continue
            if row['kind']=='simple':group['simple']=row
            if group['best'] is None or row['cycles']<group['best']['cycles']:group['best']=row
        best=[]
        for (case,tag),group in sorted(groups.items(),key=lambda pair:(pair[0][0],TAGS.index(pair[0][1]))):
            chosen=group['best'];simple=group['simple']
            if chosen is None:continue
            best.append(dict(case=case,architecture=tag,simple_cycles=simple['cycles'] if simple else None,
                             best_cycles=chosen['cycles'],speedup=simple['cycles']/chosen['cycles'] if simple else None,
                             lmul=chosen['lmul'],factors=chosen['factors'],source=chosen['source']))
        summary=dict(status=status,updated_utc=datetime.now(timezone.utc).isoformat(),
                     completed=len(rows),total=expected,counts=counts,batch=32,
                     scope='One complete batch32 BN5 forward or BN full backward call, including all observable buffers and inverse scratch',
                     dataset='Finite periodic NCHW input in dataset0; identical for every variant',
                     warmup=False,initialization_inside_timer=False,validation_inside_timer=False,
                     cache='LLC-only 2 MiB budget; unchanged tiles',workers=states,queue=queue,best=best,measurements=rows)
        save(HERE/'MEASUREMENTS.json',summary)
        lines=['# Full MiniVGGNet BN: aligned-seed FPGA runs','',
               f'Status: **{status}**, {len(rows)}/{expected} runs. Outcomes: `{counts}`.','',
               'Full MiniVGGNet, batch32. Complete forward/backward outputs and scratch; one call per binary, periodic finite input, no warmup.',
               'Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.',
               'Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.',
               'Paired ping-pong input banks, up to two chunks per bank. Spatial backward retains four ordered seeds; NC batch reductions use only useful m1. Scalar channel/feature work remains C. L4_V512 excluded.','',
               'Numerical interpretation: all 92 bit-exact failures are provisionally suspected to be rounding differences. Confirmed per-element for BN5 backward simple on L4_V4096 only (inverse: 1 ULP; d_input: at most 2 ULP). Other cases remain unverified. See [evidence and scope](NUMERICAL_INTERPRETATION.md).', '',
               '## Best measured so far' if status!='COMPLETE' else '## Best measured', '',
               '| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |',
               '|---|---|---:|---:|---:|---:|---|---|']
        for row in best:
            link='../../../'+row['source']
            lines.append('| '+row['case']+' | '+row['architecture']+' | '+str(row['simple_cycles'] or '—')+
                         ' | '+str(row['best_cycles'])+' | '+(f'{row["speedup"]:.3f}×' if row['speedup'] else '—')+
                         ' | '+str(row['lmul'])+' | `'+str(row['factors'])+'` | [C]('+link+') |')
        lines+=['','## Recorded cycles, including numerical mismatches','',
                'Cycles are retained for PASS and NUMERICAL_FAIL. Numerical outcomes remain unchanged.', '',
                '| Case | Architecture | Kind | LMUL | Result | Cycles |',
                '|---|---|---|---:|---|---:|']
        for row in rows:
            lines.append('| '+row['case']+' | '+row['architecture']+' | '+row['kind']+' | '+str(row['lmul'])+' | '+row['result']+' | '+str(row['cycles'] if row['cycles'] is not None else '—')+' |')
        lines+=['','[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](ALIGNMENT_TESTS.md)',
                '[Raw results](board_runs/)','',
                'A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.']
        target=HERE/'FPGA_RESULTS.md';temporary=target.with_suffix('.md.tmp')
        temporary.write_text('\n'.join(lines)+'\n');temporary.replace(target)
        print(status,len(rows),'/',expected,counts,flush=True)
        if not args.watch or status not in ('RUNNING','QUEUED'):break
        time.sleep(20)


if __name__=='__main__':main()
