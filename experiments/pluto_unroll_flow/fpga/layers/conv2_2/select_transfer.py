#!/usr/bin/env python3
"""Transfer 100 measured conv1_2 configurations per family to conv2_2.

Balanced union of rankings: round-robin through the six bitstreams' rankings
using the mean of the two datasets. No claim these are conv2_2's best kernels.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/pluto_unroll_flow/fpga/layers/conv2_2'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import hashlib
import json
from pathlib import Path
import re
import shutil

HERE=_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
TAGS=('L2_V256','L2_V1024','L2_V4096','L4_V512','L4_V2048','L4_V8192')

def main():
    source=_ws.resource(_workspace_root / 'results/conv/fpga/results/latest_kernel_measurements.csv')
    rows=list(csv.DictReader(source.open()))
    for family,folder in (('flat','dse'),('nchw','nchw')):
        rank={tag:sorted((r for r in rows if r['bitstream']==tag and r['family']==family and r['layer']=='conv1_2' and r['result']=='PASS' and r['reference']=='ok'),key=lambda r:(int(r['cycles_data0'])+int(r['cycles_data1']),r['kernel'])) for tag in TAGS}
        chosen=[];reasons={}
        for position in range(max(map(len,rank.values()))):
            for tag in TAGS:
                if position>=len(rank[tag]):continue
                name=rank[tag][position]['kernel']
                reasons.setdefault(name,[]).append(dict(bitstream=tag,rank=position+1))
                if name not in chosen and len(chosen)<100:chosen.append(name)
            if len(chosen)==100:break
        assert len(chosen)==100
        entries={}
        for table in ('kernels_pluto.c','kernels.c'):
            for line in (_ws.resource(_ws.resource(ROOT/folder)/table)).read_text().splitlines():
                m=re.match(r'\s*\{"(\w+)", dse_\w+, ([^}]+)\},',line)
                if m:entries[m[1]]=dict(name=m[1],values=list(map(int,m[2].split(','))),entry=line)
        out=_ws.resource(HERE/family);out.mkdir(exist_ok=True)
        selected=[]
        for name in chosen:
            e=entries[name]
            e.update(origin='pluto' if name.startswith('p_') else 'script',conv1_selection=reasons[name])
            path=_ws.resource(_ws.resource(_ws.resource(ROOT/folder)/('kernels_pluto' if name.startswith('p_') else 'kernels'))/(name+'.c'))
            e.update(conv1_source=str(_ws.relative(path, ROOT)),conv1_source_sha256=hashlib.sha256(path.read_bytes()).hexdigest())
            selected.append(e)
        (_ws.resource(out/'selection.json')).write_text(json.dumps(dict(source_layer='conv1_2',target_layer='conv2_2',method='round-robin of six bitstream rankings, mean of two datasets',source_measurements_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),selected=selected),indent=2)+'\n')
        (_ws.resource(out/'selected.txt')).write_text(''.join(n+'\n' for n in chosen))
        print(family,len(chosen),'Pluto',sum(x['origin']=='pluto' for x in selected),'script',sum(x['origin']=='script' for x in selected),'fixed',[n for n in chosen if n.startswith('p_fix')])

if __name__=='__main__':main()
