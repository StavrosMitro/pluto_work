#!/usr/bin/env python3
"""Independent scalar checksums after dead-loop removal on large real Pluto outputs."""
from concurrent.futures import ThreadPoolExecutor
from collections import defaultdict
import hashlib,json,subprocess
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run
from budget import strip_empty_loops

def main():
    grid=json.loads((ROOT/'input_stationary/pluto_grid.json').read_text());groups=defaultdict(list)
    for row in grid:
        if row['pluto_rc']==0:groups[row['variant'],row['group']].append(row)
    jobs=[]
    for rr in groups.values():
        for row in sorted(rr,key=lambda r:r['out_bytes'],reverse=True):
            path=ROOTS[row['variant']]/'grid'/row['name']/'out.c';source=path.read_text();clean,n=strip_empty_loops(source)
            if n and len(clean)<300000:
                jobs.append((row,path,clean,n));break
    def check(job):
        row,path,clean,n=job;d=ROOT/'input_stationary/prestrip_checks'/row['variant']/row['group'];d.mkdir(parents=True,exist_ok=True)
        src=d/'clean.c';src.write_text(clean);cmd=['gcc','-O0','-w',str(src),'-o',str(d/'check')]
        with (d/'build.log').open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=120)
        result=run([str(d/'check')],capture_output=True,text=True,preexec_fn=limit,timeout=60);(d/'result.log').write_text(result.stdout+result.stderr)
        assert result.returncode==0 and result.stdout.strip()==f'checksum {LAYERS[row["layer"]][2]}.0',str(d)
        (d/'check').unlink();return dict(variant=row['variant'],group=row['group'],pluto_source=str(path.relative_to(ROOT)),original_sha256=row['out_sha256'],cleaned_sha256=hashlib.sha256(clean.encode()).hexdigest(),original_bytes=row['out_bytes'],cleaned_bytes=len(clean.encode()),empty_loop_regions_removed=n,result='PASS',checksum=result.stdout.strip(),command=cmd)
    with ThreadPoolExecutor(2) as pool:results=list(pool.map(check,jobs))
    (ROOT/'input_stationary/prestrip_validation.json').write_text(json.dumps(results,indent=2)+'\n')
    print('SCALAR_PRESTRIP_PASS',len(results),flush=True)
if __name__=='__main__':main()
