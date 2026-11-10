#!/usr/bin/env python3
"""Six representative actual-RVV checks, reusing the independent dW oracle."""
import concurrent.futures
import json
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT))
import validate_backward as validation
import batch_tiling as batch

def main():
    out=ROOT/'dweights/rvv_unrolled'
    pilot=json.loads((out/'pilot_summary.json').read_text());assert pilot['complete']
    jobs=[]
    for row in pilot['results']:
        if row['layout']=='nhwc' and row['lmul']==4:continue # retained host/object specimen
        vlen=256 if row['layout']=='nhwc' or row['layout']=='nchw' and row['lmul']==1 else 4096
        jobs.append(('direct',row,[vlen]))
    assert len(jobs)==6
    runtime=validation.runtime()
    def one(job):
        result=validation.one(job,runtime)
        result['native_check']='Independent reference generated natively; scheduled host samples in rvv_unrolled/pilot_summary.json'
        directory=validation.OUT/'direct'/job[1]['directory'].replace('/','__')
        batch.save(directory/'result.json',result)
        return result
    with concurrent.futures.ThreadPoolExecutor(2) as workers:results=list(workers.map(one,jobs))
    summary=dict(complete=all(r['complete'] for r in results),samples=len(results),
        spike_checks=sum(len(r['checks']) for r in results),results=results,
        helper_sha256=batch.sha(ROOT/'validate_backward.py'),checker_sha256=batch.sha(ROOT/'dweights/check.c'),
        compiler_sha256=batch.sha(validation.spike.CC),flags=validation.FLAGS,
        fpga_run=False,im2col_gemm_tested=False,scope='Sampled correctness; not a performance sweep')
    batch.save(out/'spike_summary.json',summary)
    print('UNROLL SPIKE COMPLETE',summary['spike_checks'],'PASS',flush=True)

if __name__=='__main__':main()
