#!/usr/bin/env python3
"""Exact dynamic memory-instruction counts and active-vector payload bytes.

Use --pilot to validate the instrumentation against the original pilot and the
accepted semantic vector counts. Default prepares the top-six selection; --run
executes it only after the full Spike correctness sweep has completed.
"""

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

import argparse, bisect, collections, concurrent.futures, csv, hashlib, json, re; from workspace_paths import os, subprocess
from pathlib import Path
import spike
from pilot import ROOT,limit
from process import run
OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/memory')
OBJDUMP=_ws.resource(spike.CC.with_name('llvm-objdump'));NM=_ws.resource(spike.CC.with_name('llvm-nm'))
BINARY=_ws.resource(_workspace_root / 'artifacts/conv/input_stationary/spike/trace_bin/spike_vl')
scalar_loads={'lb':1,'lbu':1,'lh':2,'lhu':2,'lw':4,'lwu':4,'ld':8,'flh':2,'flw':4,'fld':8}
scalar_stores={'sb':1,'sh':2,'sw':4,'sd':8,'fsh':2,'fsw':4,'fsd':8}
vectors={'vle32.v':'load','vlse32.v':'load','vse32.v':'store','vsse32.v':'store'}

def static_map(elf,rows):
    names={'dse_'+r['kernel']:r['kernel'] for r in rows};ranges=[]
    for line in subprocess.check_output([str(NM),'-S',str(elf)],text=True).splitlines():
        f=line.split()
        if len(f)==4 and f[3] in names:ranges.append((int(f[0],16),int(f[0],16)+int(f[1],16),names[f[3]]))
    ranges.sort();assert len(ranges)==len(rows);starts=[r[0] for r in ranges]
    instructions={}
    text=subprocess.check_output([str(OBJDUMP),'--mattr=+v','--no-show-raw-insn','-d',str(elf)],text=True)
    for line in text.splitlines():
        m=re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$',line)
        if not m:continue
        pc=int(m[1],16);i=bisect.bisect_right(starts,pc)-1
        if i<0 or pc>=ranges[i][1]:continue
        kernel=ranges[i][2];op=m[2].removeprefix('c.');operands=m[3]
        if op.endswith('sp') and op[:-2] in (scalar_loads|scalar_stores):op=op[:-2]
        # Calls would need a separate callee scope for complete memory costs.
        assert op not in ('call','jal','jalr','tail'),('kernel helper call',kernel,line)
        kind='other';width=0
        if op in scalar_loads:kind='scalar_load';width=scalar_loads[op]
        elif op in scalar_stores:kind='scalar_store';width=scalar_stores[op]
        elif op in vectors:
            assert 'v0.t' not in operands,('masked vector access',line)
            kind='vector_'+vectors[op];width=4
        elif op.startswith(('vl','vs')) and op.endswith('.v'):raise AssertionError('unsupported vector memory instruction '+line)
        instructions[pc]=dict(kernel=kernel,opcode=op,kind=kind,width=width)
    return instructions

def profile(record,check_model=False):
    rows=record['kernels'];elf=_ws.resource(Path(record['command'][-1]));assert spike.digest(elf.read_bytes())==record['elf_sha256']
    instructions=static_map(elf,rows);vlen=record['vlen']
    name=elf.parent.name+f'_v{vlen}';out=_ws.resource(OUT/('pilot' if check_model else 'shortlist'));out.mkdir(parents=True,exist_ok=True)
    config=_ws.resource(out/(name+'.pcs'));config.write_text(''.join(f'{pc:x}\n' for pc,m in instructions.items() if m['kind'].startswith('vector_')))
    cmd=[str(BINARY),'-g',*record['command'][1:]];env=dict(os.environ,CONV_SPIKE_VL_TRACE=str(config))
    log=_ws.resource(out/(name+'.log'));saved=_ws.resource(out/(name+'.json'))
    key=spike.digest(elf.read_bytes()+BINARY.read_bytes()+config.read_bytes()+json.dumps(cmd).encode())
    if saved.exists():
        old=json.loads(saved.read_text())
        if old['key']==key and old['complete']:return old['kernels']
    with log.open('w') as f:run(cmd,env=env,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=600)
    text=log.read_text();assert 'PC Histogram size:' in text and 'failures reference ok' in text
    observed={m[0]:(m[1],int(m[2]),int(m[3])) for m in re.findall(r'^RESULT (\S+) (PASS|FAIL) (\d+) (\d+)$',text,re.M)}
    assert observed=={r['kernel']:(r['result'],r['instructions'],r['mismatches']) for r in rows}
    hist={int(pc,16):int(n) for pc,n in re.findall(r'^([0-9a-f]+) (\d+)$',text,re.M)}
    vl={int(pc,16):(int(n),int(e)) for pc,n,e in re.findall(r'^CONV_VECTOR_MEMORY ([0-9a-f]+) (\d+) (\d+)$',text,re.M)}
    totals={r['kernel']:collections.Counter() for r in rows}
    for pc,m in instructions.items():
        count=hist.get(pc,0);t=totals[m['kernel']];t['kernel_instructions']+=count
        if m['kind']=='other':continue
        t[m['kind']+'_instructions']+=count
        if m['kind'].startswith('vector_'):
            assert pc in vl and vl[pc][0]==count,('histogram / VL counter disagreement',pc)
            elements=vl[pc][1];t[m['kind']+'_elements']+=elements
            t[m['kind']+'_bytes']+=elements*m['width']
        else:t[m['kind']+'_bytes']+=count*m['width']
    model={}
    if check_model:
        host=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/host_validation.json')).read_text())
        model={(r['variant'],r['kernel'],r['vlen']):r['semantic_traffic'] for r in host['kernels']}
    results=[]
    for row in rows:
        t=totals[row['kernel']];assert t['kernel_instructions']>0
        wrapper=row['instructions']-t['kernel_instructions'];assert 0<=wrapper<=32,('unexpected unprofiled callee/wrapper',row['kernel'],wrapper)
        if check_model:
            # Both4096 and8192 exceed every pilot AVL, so their active VLs agree.
            if vlen==4096:assert row['max_avl']<=128
            h=model[row['variant'],row['kernel'],8192 if vlen==4096 else vlen]
            v=row['variant']
            reads=h['input_elements']+h['output_read_elements'] if v=='nchw' else h['weight_elements']+h['bias_elements']+h['output_read_elements'] if v=='nchwc_output' else h['input_elements']+h['weight_elements']
            writes=0 if v=='nchwc_input' else h['output_write_elements']
            assert (t['vector_load_elements'],t['vector_store_elements'])==(reads,writes),(row['kernel'],t,h)
        result={k:row[k] for k in ('variant','group','layer','kernel','lmul','mode','source_sha256')}
        result.update(vlen=vlen,result='PASS',datasets=1,wrapper_instructions=wrapper,**dict(t))
        for category in ('scalar_load','scalar_store','vector_load','vector_store'):
            for unit in ('instructions','bytes'):result.setdefault(category+'_'+unit,0)
        for category in ('vector_load','vector_store'):result.setdefault(category+'_elements',0)
        for kind in ('load','store'):
            result[kind+'_instructions']=t['scalar_'+kind+'_instructions']+t['vector_'+kind+'_instructions']
            result[kind+'_bytes']=t['scalar_'+kind+'_bytes']+t['vector_'+kind+'_bytes']
        results.append(result)
    saved.write_text(json.dumps(dict(key=key,complete=True,command=cmd,elf_sha256=record['elf_sha256'],log=str(_ws.relative(log, ROOT)),kernels=results,vector_bytes='sum of actual active VL at each unmasked e32 memory instruction times4; payload, not cache-line/AXI traffic',reference_comparison='exact PASS',matches_original_instret=True,semantic_vector_counts_match=check_model),indent=2)+'\n')
    print('MEMORY',name,len(results),'PASS',flush=True);return results

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--pilot',action='store_true');ap.add_argument('--run',action='store_true');args=ap.parse_args()
    OUT.mkdir(exist_ok=True)
    if args.pilot:
        records=json.loads((_ws.resource(spike.OUT/'pilot_summary.json')).read_text())['results']
    else:
        status=json.loads((_ws.resource(spike.OUT/'status.json')).read_text());assert status['complete'],'Finish the primary sweep first'
        inventory={(r['variant'],r['group'],r['kernel']):r for r in json.loads((_ws.resource(spike.OUT/'inventory.json')).read_text())}
        selected={}
        # The requested six best per category; retain stationarity labels.
        for r in csv.DictReader((_ws.resource(spike.OUT/'top6.csv')).open()):selected[r['variant'],r['group'],r['kernel'],int(r['vlen'])]=r
        # Keep the best proven IS too, in case every top-six entry converged to OS.
        for r in csv.DictReader((_ws.resource(spike.OUT/'top6_by_stationarity.csv')).open()):
            if r['rank']=='1' and r['stationarity']=='contains input reuse across output loops':selected[r['variant'],r['group'],r['kernel'],int(r['vlen'])]=r
        (_ws.resource(OUT/'selection.json')).write_text(json.dumps(list(selected.values()),indent=2)+'\n')
        if not args.run:print('PREPARED',len(selected),'kernel/VLEN memory profiles; --run executes them');return
        assert json.loads((_ws.resource(OUT/'pilot_summary.json')).read_text())['passed'],'Validate memory instrumentation first'
        groups=collections.defaultdict(list)
        for (v,g,k,vl),measurement in selected.items():groups[v,g,vl].append(inventory[v,g,k])
        rt=spike.runtime();records=[]
        for (_,_,vl),rows in groups.items():
            # The main-runner cache supplies the same reference and instret checks.
            r=spike.execute(rows,rt,vl,600);assert r['complete'];records.append(r)
    results=[]
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        for rr in pool.map(lambda r:profile(r,args.pilot),records):results+=rr
    summary=dict(passed=True,checks=len(results),datasets=1,metric='dynamic memory instructions and architectural payload bytes; not cache/AXI traffic',kernels=results,trace_spike_sha256=spike.digest(BINARY.read_bytes()))
    (_ws.resource(OUT/('pilot_summary.json' if args.pilot else 'summary.json'))).write_text(json.dumps(summary,indent=2)+'\n')
    keys=list(dict.fromkeys(k for r in results for k in r))
    with (_ws.resource(OUT/('pilot_measurements.csv' if args.pilot else 'measurements.csv'))).open('w',newline='') as f:
        w=csv.DictWriter(f,keys);w.writeheader();w.writerows(results)
    print('COMPLETE',len(results),'memory profiles',flush=True)
if __name__=='__main__':main()
