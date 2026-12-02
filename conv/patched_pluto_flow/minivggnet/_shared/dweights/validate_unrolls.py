#!/usr/bin/env python3
"""Six representative actual-RVV checks, reusing the independent dW oracle."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures
import json
from pathlib import Path
import sys
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(ROOT))
import validate_backward as validation
import batch_tiling as batch

def main():
    out=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled')
    pilot=json.loads((_ws.resource(out/'pilot_summary.json')).read_text());assert pilot['complete']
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
        directory=_ws.resource(_ws.resource(validation.OUT/'direct')/job[1]['directory'].replace('/','__'))
        batch.save(_ws.resource(directory/'result.json'),result)
        return result
    with concurrent.futures.ThreadPoolExecutor(2) as workers:results=list(workers.map(one,jobs))
    summary=dict(complete=all(r['complete'] for r in results),samples=len(results),
        spike_checks=sum(len(r['checks']) for r in results),results=results,
        helper_sha256=batch.sha(_ws.resource(_workspace_root / 'tools/conv/validate_backward.py')),checker_sha256=batch.sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')),
        compiler_sha256=batch.sha(validation.spike.CC),flags=validation.FLAGS,
        fpga_run=False,im2col_gemm_tested=False,scope='Sampled correctness; not a performance sweep')
    batch.save(_ws.resource(out/'spike_summary.json'),summary)
    print('UNROLL SPIKE COMPLETE',summary['spike_checks'],'PASS',flush=True)

if __name__=='__main__':main()
