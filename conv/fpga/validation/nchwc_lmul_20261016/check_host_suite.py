from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
import json,re,subprocess,sys
root=Path(__file__).resolve().parents[3]
out=Path(__file__).resolve().parent
jobs=[(p.name,v) for p in sorted((root/'nchwc/kernels').glob('*_B*')) for v in (256,8192)]
results=[]
def check(job):
    group,vlen=job
    command=[sys.executable,str(root/'fpga/check_nchwc_host.py'),group,'--vlen',str(vlen)]
    if vlen==256: command.append('--all-lmul')
    result=subprocess.run(command,cwd=root,capture_output=True,text=True,timeout=270)
    log=out/f'{group}_v{vlen}.log'
    log.write_text(result.stdout+result.stderr)
    summary=re.search(r'== (\d+) kernels, (\d+) PASS, (\d+) FAIL, (\d+) SKIP, reference (\w+) ==',result.stdout)
    expected=(68,68,0,0,'ok') if vlen==256 else (68,30,0,38,'ok')
    actual=tuple(map(int,summary.groups()[:4]))+(summary[5],) if summary else None
    return dict(group=group,vlen=vlen,all_lmul=vlen==256,exit=result.returncode,summary=actual,ok=result.returncode==0 and actual==expected,log=str(log.relative_to(root)))
with ThreadPoolExecutor(max_workers=2) as pool:
    for future in as_completed([pool.submit(check,j) for j in jobs]):
        result=future.result()
        results.append(result)
        (out/'host_results.json').write_text(json.dumps(results,indent=2)+'\n')
        print(json.dumps(result),flush=True)
assert len(results)==14 and all(r['ok'] for r in results)
print('HOST_SUITE_PASS 14 groups/VLENs; 686 kernel checks, each on two datasets',flush=True)
