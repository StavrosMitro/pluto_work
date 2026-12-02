"""Verify captured evidence and predict NP2 zero-stride cases; no board access."""
import hashlib
import json
from pathlib import Path

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
rows=json.loads((ROOT/'board_runs/status.json').read_text())['attempts']
predictions=[];checked_segments=0;checked_shifts=0
for row in rows:
    binary=ROOT/row['binary']
    archived=ROOT/'archive/20261112_np2_failure'/row['binary']
    if row['method']=='split' and archived.is_file():binary=archived
    assert hashlib.sha256(binary.read_bytes()).hexdigest()==row['binary_sha256']
    if row['method']!='split':continue
    case=json.loads((ROOT/Path(row['source']).parent/'metadata.json').read_text())
    h=case['h'];span=h*(h+2);vlen=int(row['bitstream'].split('_V')[1]);lanes=int(row['bitstream'][1])
    maximum=vlen*case['lmul']//32
    events=[]
    for origin in range(0,span,maximum):
        vl=min(maximum,span-origin);off=0
        while off<vl:
            col=(origin+off)%(h+2);length=min(h+2-col,vl-off)
            if col>=h:off+=length;continue
            length=min(length,h-col);checked_segments+=1
            assert 0<length and off+length<=vl<=maximum
            if off and bin(off).count('1')>1 and off%(8*lanes)==0:
                events.append(dict(strip_origin=origin,offset=off,store_length=length))
            # Independent position oracle for the proposed power-of-two lowering.
            pending=off;positions=list(range(vl))
            while pending:
                step=pending & -pending;pending-=step;avl=length+pending
                assert step and step&(step-1)==0
                assert step+avl<=len(positions)
                positions=positions[step:step+avl];checked_shifts+=1
            assert positions[:length]==list(range(off,off+length))
            off+=length
    predictions.append(dict(run=row['run'],bitstream=row['bitstream'],operation=row['operation'],
        layer=row['layer'],kernel=row['kernel'],observed=row['result'],
        np2_zero_stride_events=events,predicted_hang=bool(events)))
observed={r['run'] for r in predictions if 'TIMEOUT' in r['observed'].upper()}
predicted={r['run'] for r in predictions if r['predicted_hang']}
assert observed==predicted,(observed,predicted)
for e in json.loads((ROOT/'board_runs/failure_report_evidence.json').read_text()):
    assert hashlib.sha256((ROOT/'board_runs'/e['raw']).read_bytes()).hexdigest()==e['sha256']
result=dict(binary_and_console_hashes_verified=True,observed_timeout_runs=sorted(observed),
    predicted_timeout_runs=sorted(predicted),exact_cohort_match=True,
    schedule_assumption='Ara vsetvl returns min(AVL,VLMAX), as implemented in the inspected RTL',
    hardware_causality='Cohort match is not a board PC trace; RTL probe evidence recorded separately',
    p2_position_oracle_segments=checked_segments,p2_position_oracle_shifts=checked_shifts,predictions=predictions)
(HERE/'board_analysis.json').write_text(json.dumps(result,indent=2)+'\n')
print('Verified hashes; predicted exact timeout set',sorted(predicted))
print('P2 lowering position/bounds oracle:',checked_segments,'segments,',checked_shifts,'shifts')
