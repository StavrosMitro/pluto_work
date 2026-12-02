#!/usr/bin/env python3
"""Generate full MiniVGGNet convolution scalar tiles and new RVV unrolls."""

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
from workspace_paths import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from kernels import cases,write_inputs
from unroll_rvv import generate,dimensions,ROOT
from blocking import enumerate_blocks,useful_lmul,name as block_name
from organize import organize_case


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def emit(job):
    directory,pilot,catalogue_only,double_buffer,vlens=job
    case=json.loads((_ws.resource(directory/'case.json')).read_text())
    matrix=json.loads((_ws.resource(directory/'flow/result.json')).read_text())
    model=json.loads((_ws.resource(directory/'flow/tilemind/model.json')).read_text())
    folder=_ws.resource(directory/'unrolls');folder.mkdir(exist_ok=True)
    rows=[]
    for variant in matrix['variants']:
        if variant['status']!='selected':continue
        if variant['vlen'] not in vlens:continue
        source=Path(variant['canonical_source'])
        if directory.name in source.parts:
            source=directory.joinpath(*source.parts[source.parts.index(directory.name)+1:])
        source=_ws.resource(source)
        if sha(source)!=variant['scalar_sha256']:raise ValueError('Scalar source changed: '+str(source))
        if not useful_lmul(case['ranges'][case['vector_axis']],variant['vlen'],variant['lmul']):continue
        dims=dimensions(source,model,case,variant['vlen'],variant['lmul'])
        blocks=enumerate_blocks(case,dims,variant['lmul'],double_buffer)
        if pilot:
            # Cover multi-axis blocks, multiple strips, and different cleanup.
            selected=[]
            for key in (lambda b:b['factors']['v'],
                        lambda b:(b['factors']['v']==2,sum(u>1 for u in b['factors'].values())),
                        lambda b:sum(u>1 for a,u in b['factors'].items() if a!='v'),
                        lambda b:sum(dims[a]%u!=0 for a,u in b['factors'].items())):
                row=max(blocks,key=key)
                if row not in selected:selected.append(row)
            blocks=selected
        for block in blocks:
            factors=block['factors'];taps={} if case['operation']=='dweights' else {'r':3,'s':3}
            name=block_name(variant['vlen'],variant['lmul'],case,factors,taps)+'_'+block['mode']
            if block['mode']=='sp' and case['vector_kind']=='reduction':
                axis=next(a for a in reversed(case['reduction_axes']) if a!=case['vector_axis'])
                name=name[:-3]+'_up'+axis+'2_sp'
            target=_ws.resource(folder/name)
            if catalogue_only:
                rows.append(dict(case=case['name'],name=name,**block,vlen=variant['vlen'],lmul=variant['lmul'],dimensions=dims));continue
            target.mkdir(exist_ok=True)
            rvv,info=generate(source,model,case,variant['vlen'],variant['lmul'],factors,block['mode'])
            host,_=generate(source,model,case,variant['vlen'],variant['lmul'],factors,block['mode'],True)
            if double_buffer and info['metrics']['early_load_sites']==0:
                raise ValueError('Double-buffered schedule has no prefetch site: '+name)
            (_ws.resource(target/'rvv.c')).write_text(rvv);(_ws.resource(target/'host.c')).write_text(host)
            info.update(case=case['name'],scalar_source=str(source),scalar_sha256=sha(source),
                        rvv_sha256=sha(_ws.resource(target/'rvv.c')),host_sha256=sha(_ws.resource(target/'host.c')),
                        directory=str(target),tiles=variant['tiles'],
                        dimensions=dims,passes=block['passes'],main_usage=block['usage'],maximal=True,
                        generator_sha256=sha(_ws.resource(_ws.resource(Path(__file__)).with_name('unroll_rvv.py'))),
                        blocking_sha256=sha(_ws.resource(_ws.resource(Path(__file__)).with_name('blocking.py'))),
                        rvv_compiled=False,spike_validated=False,board_run=False)
            (_ws.resource(target/'metadata.json')).write_text(json.dumps(info,indent=2)+'\n')
            rows.append(info)
    destination='catalogue.json' if catalogue_only else 'manifest.json'
    (_ws.resource(folder/destination)).write_text(json.dumps(dict(case=case['name'],count=len(rows),pilot=pilot,
        policy='All componentwise-maximal feasible blocks, including SIMD strips; no pass-count, 28-register or coverage filtering',
        double_buffer_required=double_buffer,vlens=list(vlens),
        all_numerically_validated=False,board_run=False,variants=rows),indent=2)+'\n')
    if not catalogue_only:
        organize_case(directory)
        rows=json.loads((_ws.resource(folder/'manifest.json')).read_text())['variants']
    return rows


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out-dir',type=Path,required=True)
    parser.add_argument('--emit-only',action='store_true',help='Use existing successful scalar flows')
    parser.add_argument('--only',nargs='*',help='Subset of case names')
    parser.add_argument('--pilot',action='store_true',help='Small coverage sample, not the full pool')
    parser.add_argument('--catalogue-only',action='store_true')
    schedules=parser.add_mutually_exclusive_group()
    schedules.add_argument('--double-buffer',dest='double_buffer',action='store_true',help='Mandatory two-buffer schedules (default)')
    schedules.add_argument('--legacy-buffering',dest='double_buffer',action='store_false',help='Reproduce historical compact/automatic schedules')
    parser.set_defaults(double_buffer=True)
    parser.add_argument('--vlens',type=int,nargs='+',default=[256,512,1024,2048,4096,8192])
    parser.add_argument('--jobs',type=int,default=1,help='Generation processes; use coroni for parallel jobs')
    args=parser.parse_args();root=_ws.resource(args.out_dir.resolve())
    if not args.emit_only:
        root.mkdir(exist_ok=False);write_inputs(root)
    summary=[]
    for case in cases():
        if args.only and case['name'] not in args.only:continue
        directory=root/case['name']
        if not args.emit_only:
            command=[sys.executable,'-B',str(_ws.resource(_workspace_root / 'tools/tilemind/flow.py')),'--input',str(_ws.resource(directory/'input.c')),
                     '--out-dir',str(_ws.resource(directory/'flow')),'--matrix']
            if case['vector_kind']=='reduction':command += ['--reduction-axis',case['vector_axis']]
            (_ws.resource(directory/'flow_command.json')).write_text(json.dumps(command,indent=2)+'\n')
            with (_ws.resource(directory/'flow.log')).open('w') as log:
                subprocess.run(command,stdout=log,stderr=subprocess.STDOUT,check=True,timeout=600)
        summary.append(directory)
    with ProcessPoolExecutor(max_workers=args.jobs) as executor:
        for directory,rows in zip(summary,executor.map(emit,[(d,args.pilot,args.catalogue_only,args.double_buffer,args.vlens) for d in summary])):
            if args.catalogue_only:print(directory.name,len(rows),'architecture parameter entries',flush=True)
            else:
                layout=json.loads((_ws.resource(directory/'unrolls/manifest.json')).read_text())
                print(directory.name,layout['physical_kernels'],'kernel folders;',len(rows),'architecture entries',flush=True)
    summary=[dict(case=d.name,manifest=str(_ws.resource(d/'unrolls/manifest.json'))) for d in summary]
    (root/('unroll_summary'+('_subset' if args.only else '')+'.json')).write_text(json.dumps(summary,indent=2)+'\n')


if __name__=='__main__':main()
