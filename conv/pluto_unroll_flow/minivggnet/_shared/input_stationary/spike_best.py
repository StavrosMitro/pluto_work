#!/usr/bin/env python3
"""Profile only the best cases from the already completed two-VLEN test."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import collections,concurrent.futures,csv,json
import spike,spike_memory
from spike_report import write_csv

OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/best_cases')

def main():
    OUT.mkdir(exist_ok=True)
    inventory={(r['variant'],r['group'],r['kernel']):r for r in json.loads((_ws.resource(spike.OUT/'inventory.json')).read_text())}
    selected={}
    for filename in ('top6.csv','top6_by_stationarity.csv'):
        for r in csv.DictReader((_ws.resource(spike.OUT/filename)).open()):
            if r['rank']!='1':continue
            if filename=='top6_by_stationarity.csv' and r['stationarity']!='contains input reuse across output loops':continue
            selected[r['variant'],r['group'],r['kernel'],int(r['vlen'])]=r
    assert {key[-1] for key in selected}=={256,4096}
    (_ws.resource(OUT/'selection.json')).write_text(json.dumps(list(selected.values()),indent=2)+'\n')
    assert json.loads((_ws.resource(spike_memory.OUT/'pilot_summary.json')).read_text())['passed']
    grouped=collections.defaultdict(list)
    for (variant,group,kernel,vlen) in selected:grouped[variant,group,vlen].append(inventory[variant,group,kernel])
    rt=spike.runtime()
    def measure(item):
        (_,_,vl),rows=item
        record=spike.execute(rows,rt,vl,180)
        assert record['complete'] and all(r['result']=='PASS' for r in record['kernels'])
        profiles=spike_memory.profile(record)
        for r in profiles:
            original=selected[r['variant'],r['group'],r['kernel'],vl]
            r.update(primary_instructions=int(original['instructions']),stationarity=original['stationarity'])
            for key,value in inventory[r['variant'],r['group'],r['kernel']].items():
                if key.startswith('actual_unroll_') or key in ('ufactor','schedule','profile','block','source'):r[key]=value
        return profiles
    print('SELECTED',len(selected),'kernel/VLEN profiles; best overall plus best proven input reuse, existing VLEN256/4096 only',flush=True)
    results=[]
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        for profiles in pool.map(measure,grouped.items()):
            results+=profiles
            (_ws.resource(OUT/'progress.json')).write_text(json.dumps(dict(checks=len(results),expected=len(selected)))+'\n')
    results.sort(key=lambda r:(r['variant'],r['layer'],r['vlen'],r['kernel']))
    assert len(results)==len(selected)
    summary=dict(complete=True,checks=len(results),datasets=1,vlens=[256,4096],kernels=results,scope='best cases only; original source pool unchanged',trace_spike_sha256=spike.digest(spike_memory.BINARY.read_bytes()))
    (_ws.resource(OUT/'summary.json')).write_text(json.dumps(summary,indent=2)+'\n')
    write_csv(_ws.resource(OUT/'measurements.csv'),results)
    print('COMPLETE',len(results),'best-case memory profiles',flush=True)

if __name__=='__main__':main()
