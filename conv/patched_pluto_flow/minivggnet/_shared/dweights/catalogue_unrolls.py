#!/usr/bin/env python3
"""Catalogue actual supported dW output blocks; no speculative allocators."""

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

import csv
import json
from pathlib import Path
import produce_unrolls as production
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/unroll_options')

def main():
    generated=json.loads((_ws.resource(production.OUT/'summary.json')).read_text());assert generated['complete']
    available={(r['group'],r['name']):r for r in generated['results']};rows=[]
    for r in production.selection():
        if r['shape']['N']!=16:continue
        assert (r['group'],r['name']) in available
        rows.append(dict(layout=r['layout'],layer=r['layer'],LMUL=r['lmul'],
            **{'U'+a:r['factors'][a] for a in ('k','c','r','s')},Un=r['reduction_unroll_n'],
            accumulators=r['output_accumulators'],G_vectors=r['G_vectors'],input_buffers=r['input_buffers'],
            registers=r['registers'],forward_pipeline=r['forward_pipeline'],main_coverage=r['main_coverage'],
            high_occupancy=r['high_occupancy'],coverage_at_least_75_percent=r['coverage_at_least_75_percent'],
            implemented=True,eligible_tags=','.join(r['eligible_tags']),example_source=r['directory']+'/rvv.c'))
    OUT.mkdir(exist_ok=True)
    (_ws.resource(OUT/'summary.json')).write_text(json.dumps(dict(complete=True,kind='Implemented/generated direct-dW unrolls, shared across three batch sizes',
        combinations=len(rows),generated_sources=generated['sources'],rows=rows,
        prior_draft_superseded=True,fpga_performance_measured=False,im2col_gemm_changed=False),indent=2)+'\n')
    with (_ws.resource(OUT/'candidates.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    print('CATALOGUE',len(rows),'implemented combinations,',generated['sources'],'batch-specific sources')

if __name__=='__main__':main()
