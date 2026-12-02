#!/usr/bin/env python3
"""Check unchanged common kernels with ONE binary per kernel on supported VLENs.

Uses the independent, previously checked input/reference buffers on coroni.
Selects one existing checked common kernel for each LMUL. No board access.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import hashlib
import json
from workspace_paths import os
import re
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path
import validate as v
from organize import VLENS


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--ara-root',type=Path,required=True)
    p.add_argument('--runtime-dir',type=Path,required=True)
    p.add_argument('--jobs',type=int,default=30)
    p.add_argument('--vlens',type=int,nargs='+',default=[256,512,1024,2048,4096],
                   help='Installed Spike supports at most4096; 8192 requires another simulator build')
    p.add_argument('--collect-only',action='store_true',help='Collect current binary/log evidence without rerunning tests')
    args=p.parse_args();root=_ws.resource(args.out_dir.resolve());ara=_ws.resource(args.ara_root.expanduser().resolve())
    runtime=_ws.resource(args.runtime_dir.resolve());cc=_ws.resource(ara/'install/riscv-llvm/bin/clang');spike=_ws.resource(ara/'install/riscv-isa-sim/bin/spike')
    flags=[flag.replace(str(v.ARA),str(ara)) for flag in v.FLAGS]
    os.environ['PATH']=str(spike.parent)+os.pathsep+os.environ.get('PATH','')
    v.MEMORY_MIB=2048
    selected={}
    for directory in sorted(_ws.iterdir(root)):
        manifest=_ws.resource(directory/'unrolls/manifest.json')
        if not manifest.exists():continue
        for row in json.loads(manifest.read_text())['variants']:
            if row.get('vlen_agnostic') and row.get('spike_validated') and row['lmul'] not in selected:
                selected[row['lmul']]=(directory,row)
    assert set(selected)=={1,2,4,8},selected.keys()
    builds=[]
    for directory,row in selected.values():
        source=_ws.resource(_ws.resource(_ws.resource(directory/'unrolls')/_ws.resource(Path(row['directory'])).name)/'rvv.c')
        old=_ws.resource(_ws.resource(_ws.resource(directory/'validation')/row['original_variant'])/'spike_check.c')
        target=_ws.resource(_ws.resource(_ws.resource(directory/'validation')/'portability')/source.parent.name);target.mkdir(parents=True,exist_ok=True)
        code=old.read_text()
        code=re.sub(r'#include "[^"\n]+/rvv.c"',lambda m:'#include "'+str(source)+'"',code)
        code,count=re.subn(r'if\(bytes!=\d+\)return 2;', 'if(bytes<32)return 2;',code)
        assert count==1
        (_ws.resource(target/'check.c')).write_text(code)
        objects=[runtime/(name+'.o.spike') for name in ('crt.S','syscalls.c','util.c','printf.c','serial.c')]
        cmd=[cc,*flags,_ws.resource(target/'check.c'),*objects,'-static','-nostartfiles','-nostdlib',
             '-T'+str(_ws.resource(runtime/'test.ld')),'-Wl,--gc-sections','-Wl,--threads=1','-lm','-o',_ws.resource(target/'check.spike')]
        builds.append((target,cmd,row,source))
    if not args.collect_only:
        with ThreadPoolExecutor(max_workers=min(args.jobs,len(builds))) as executor:
            futures=[executor.submit(v.run,cmd,_ws.resource(target/'build.log')) for target,cmd,_,_ in builds]
            for f in as_completed(futures):f.result()
    def check(item,bits):
        target,_,row,source=item
        assert v.sha(source)==row['rvv_sha256']
        if not args.collect_only:
            v.run([spike,'-m128','--isa=rv64gcv_zfh','--varch=vlen:'+str(bits)+',elen:64',_ws.resource(target/'check.spike')],
                  _ws.resource(target/('v'+str(bits)+'.log')),600)
        else:assert (_ws.resource(target/('v'+str(bits)+'.log'))).stat().st_mtime_ns>=(_ws.resource(target/'check.spike')).stat().st_mtime_ns
        result=(_ws.resource(target/('v'+str(bits)+'.log'))).read_text().strip();assert 'bad=0' in result,result
        return dict(case=row['case'],kernel=source.parent.name,lmul=row['lmul'],vlen=bits,
                    rvv_sha256=row['rvv_sha256'],binary_sha256=v.sha(_ws.resource(target/'check.spike')),result=result)
    results=[]
    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        futures=[executor.submit(check,item,bits) for item in builds for bits in args.vlens]
        for f in as_completed(futures):
            result=f.result();results.append(result);print(json.dumps(result),flush=True)
    report=dict(common_kernels=len(builds),binaries=len(builds),spike_checks=len(results),
                tested_vlens=args.vlens,untested_vlens=sorted(set(VLENS)-set(args.vlens)),
                simulator_limit='Installed local/coroni Spike reject VLEN8192; maximum4096',
                all_common_kernels_tested=False,board_run=False,checks=results)
    (_ws.resource(root/'portability_checks.json')).write_text(json.dumps(report,indent=2)+'\n')


if __name__=='__main__':main()
