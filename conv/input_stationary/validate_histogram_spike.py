#!/usr/bin/env python3
"""Replay the exact original pilot ELFs with the histogram-enabled Spike."""
import concurrent.futures,hashlib,json,re,subprocess
from pilot import ROOT,limit
from process import run
out=ROOT/'input_stationary/spike/histogram_validation';out.mkdir(exist_ok=True)
binary=ROOT/'input_stationary/spike/trace_bin/spike'
pilot=json.loads((ROOT/'input_stationary/spike/pilot_summary.json').read_text())
def one(record):
    elf=__import__('pathlib').Path(record['command'][-1])
    assert hashlib.sha256(elf.read_bytes()).hexdigest()==record['elf_sha256']
    cmd=[str(binary),'-g',*record['command'][1:]]
    log=out/(elf.parent.name+f'_v{record["vlen"]}.log')
    with log.open('w') as f:r=run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
    text=log.read_text();assert 'PC Histogram size:' in text
    results={m[0]:(m[1],int(m[2]),int(m[3])) for m in re.findall(r'^RESULT (\S+) (PASS|FAIL) (\d+) (\d+)$',text,re.M)}
    assert results=={r['kernel']:(r['result'],r['instructions'],r['mismatches']) for r in record['kernels']}
    print('MATCH',elf.parent.name,record['vlen'],len(results),flush=True)
    return dict(vlen=record['vlen'],kernels=len(results),same_instructions=True,correctness='PASS',elf_sha256=record['elf_sha256'],log=str(log.relative_to(ROOT)))
with concurrent.futures.ThreadPoolExecutor(2) as pool:results=list(pool.map(one,pilot['results']))
(out/'summary.json').write_text(json.dumps(dict(passed=True,checks=sum(r['kernels'] for r in results),histogram_spike_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),results=results),indent=2)+'\n')
print('VALIDATED',sum(r['kernels'] for r in results),'exact instruction-count and numerical matches',flush=True)
