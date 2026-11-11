#!/usr/bin/env python3
"""Generate full MiniVGGNet convolution scalar tiles and new RVV unrolls."""
import argparse
import hashlib
import json
import subprocess
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

from kernels import cases,write_inputs
from unroll_rvv import generate,dimensions,ROOT
from blocking import enumerate_blocks,useful_lmul,name as block_name
from organize import organize_case


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def emit(job):
    directory,pilot,catalogue_only=job
    case=json.loads((directory/'case.json').read_text())
    matrix=json.loads((directory/'flow/result.json').read_text())
    model=json.loads((directory/'flow/tilemind/model.json').read_text())
    folder=directory/'unrolls';folder.mkdir(exist_ok=True)
    rows=[]
    for variant in matrix['variants']:
        if variant['status']!='selected':continue
        source=Path(variant['canonical_source'])
        if directory.name in source.parts:
            source=directory.joinpath(*source.parts[source.parts.index(directory.name)+1:])
        if sha(source)!=variant['scalar_sha256']:raise ValueError('Scalar source changed: '+str(source))
        if not useful_lmul(case['ranges'][case['vector_axis']],variant['vlen'],variant['lmul']):continue
        dims=dimensions(source,model,case,variant['vlen'],variant['lmul'])
        blocks=enumerate_blocks(case,dims,variant['lmul'])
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
            target=folder/name
            if catalogue_only:
                rows.append(dict(case=case['name'],name=name,**block,vlen=variant['vlen'],lmul=variant['lmul'],dimensions=dims));continue
            target.mkdir(exist_ok=True)
            rvv,info=generate(source,model,case,variant['vlen'],variant['lmul'],factors,block['mode'])
            host,_=generate(source,model,case,variant['vlen'],variant['lmul'],factors,block['mode'],True)
            (target/'rvv.c').write_text(rvv);(target/'host.c').write_text(host)
            info.update(case=case['name'],scalar_source=str(source),scalar_sha256=sha(source),
                        rvv_sha256=sha(target/'rvv.c'),host_sha256=sha(target/'host.c'),
                        directory=str(target),tiles=variant['tiles'],
                        dimensions=dims,passes=block['passes'],main_usage=block['usage'],maximal=True,
                        generator_sha256=sha(Path(__file__).with_name('unroll_rvv.py')),
                        blocking_sha256=sha(Path(__file__).with_name('blocking.py')),
                        rvv_compiled=False,spike_validated=False,board_run=False)
            (target/'metadata.json').write_text(json.dumps(info,indent=2)+'\n')
            rows.append(info)
    destination='catalogue.json' if catalogue_only else 'manifest.json'
    (folder/destination).write_text(json.dumps(dict(case=case['name'],count=len(rows),pilot=pilot,
        policy='All componentwise-maximal feasible blocks, including SIMD strips; no pass-count, 28-register or coverage filtering',
        all_numerically_validated=False,board_run=False,variants=rows),indent=2)+'\n')
    if not catalogue_only:
        organize_case(directory)
        rows=json.loads((folder/'manifest.json').read_text())['variants']
    return rows


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out-dir',type=Path,required=True)
    parser.add_argument('--emit-only',action='store_true',help='Use existing successful scalar flows')
    parser.add_argument('--only',nargs='*',help='Subset of case names')
    parser.add_argument('--pilot',action='store_true',help='Small coverage sample, not the full pool')
    parser.add_argument('--catalogue-only',action='store_true')
    parser.add_argument('--jobs',type=int,default=1,help='Generation processes; use coroni for parallel jobs')
    args=parser.parse_args();root=args.out_dir.resolve()
    if not args.emit_only:
        root.mkdir(exist_ok=False);write_inputs(root)
    summary=[]
    for case in cases():
        if args.only and case['name'] not in args.only:continue
        directory=root/case['name']
        if not args.emit_only:
            command=[sys.executable,'-B',str(ROOT/'tss/tilemind/flow.py'),'--input',str(directory/'input.c'),
                     '--out-dir',str(directory/'flow'),'--matrix']
            if case['vector_kind']=='reduction':command += ['--reduction-axis',case['vector_axis']]
            (directory/'flow_command.json').write_text(json.dumps(command,indent=2)+'\n')
            with (directory/'flow.log').open('w') as log:
                subprocess.run(command,stdout=log,stderr=subprocess.STDOUT,check=True,timeout=600)
        summary.append(directory)
    with ProcessPoolExecutor(max_workers=args.jobs) as executor:
        for directory,rows in zip(summary,executor.map(emit,[(d,args.pilot,args.catalogue_only) for d in summary])):
            if args.catalogue_only:print(directory.name,len(rows),'architecture parameter entries',flush=True)
            else:
                layout=json.loads((directory/'unrolls/manifest.json').read_text())
                print(directory.name,layout['physical_kernels'],'kernel folders;',len(rows),'architecture entries',flush=True)
    summary=[dict(case=d.name,manifest=str(d/'unrolls/manifest.json')) for d in summary]
    (root/('unroll_summary'+('_subset' if args.only else '')+'.json')).write_text(json.dumps(summary,indent=2)+'\n')


if __name__=='__main__':main()
