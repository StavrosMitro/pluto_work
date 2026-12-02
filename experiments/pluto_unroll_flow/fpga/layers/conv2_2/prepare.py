#!/usr/bin/env python3
"""Regenerate the transferred Flat/NCHW recipes for C=K=64, P=Q=16.

Fresh Pluto runs, with the original schedule flags and tile choices. Never
patch old generated loop bounds. Two workers, 2 GiB each. No FPGA access.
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

from concurrent.futures import ThreadPoolExecutor,as_completed
import csv
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import resource
import shlex
import shutil
from workspace_paths import subprocess
import sys

HERE=_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')

def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def materialize(family):
    original=_ws.resource(ROOT/('dse' if family=='flat' else 'nchw'));out=_ws.resource(HERE/family)
    for name in ('dse.h','main.c','rvv_emit.py','gen_kernels.py','pluto2rvv.py'):
        text=(_ws.resource(original/name)).read_text()
        if name=='dse.h':
            for macro,value in (('C',64),('K',64),('P',16),('Q',16)):
                text=text.replace(f'#define {macro} 32',f'#define {macro} {value}')
        if name=='main.c':
            text=text.replace('#define PLUTO_CHECKSUM (-6895)','#define PLUTO_CHECKSUM (-1477)').replace('C = K = 32','C = K = 64').replace('P = Q = 32','P = Q = 16')
            if '#ifndef NUM_DATA' not in text:
                text=text.replace('#define NUM_DATA 2','#ifndef NUM_DATA\n#ifdef FPGA\n#define NUM_DATA 1\n#else\n#define NUM_DATA 2\n#endif\n#endif')
                text=text.replace('cycles[NUM_DATA][MAX_KERNELS]','cycles[2][MAX_KERNELS]').replace('mismatches[NUM_DATA][MAX_KERNELS]','mismatches[2][MAX_KERNELS]')
                text=text.replace('mismatches[0][i] != 0 || mismatches[1][i] != 0','mismatches[0][i] != 0 || (NUM_DATA > 1 && mismatches[1][i] != 0)')
                text=text.replace('(int)cycles[1][i]','(NUM_DATA > 1 ? (int)cycles[1][i] : -1)')
                if family=='flat':text=text.replace('m8=%lu stream=%d\\n','m8=%lu stream=%d DATASETS=%d\\n').replace('v1, v2, v4, v8, S);','v1, v2, v4, v8, S, NUM_DATA);')
                else:text=text.replace('m8=%lu row=%d\\n','m8=%lu row=%d DATASETS=%d\\n').replace('vlmax[1], vlmax[2], vlmax[4], vlmax[8], Q);','vlmax[1], vlmax[2], vlmax[4], vlmax[8], Q, NUM_DATA);')
        if name=='gen_kernels.py':
            text=text.replace('K_EXTENT = 32','K_EXTENT = 64').replace('C_EXTENT = 32','C_EXTENT = 64').replace('P_EXTENT = 32','P_EXTENT = 16')
        if name=='pluto2rvv.py':
            text=text.replace('STREAM = 1088','STREAM = 288').replace('ROW = 32','ROW = 16')
            if family=='nchw':text=text.replace('    return (used - inner) <= outv','    from exact_sum import covers\n    return not (used - inner) and covers(group)')
            text=text.replace('    if whole and strip == "dynamic":\n        raise Unsupported("the vector loop is the whole row (no tile loop of oi to turn into strips)")\n','')
        (_ws.resource(out/name)).write_text(text)
    selected=json.loads((_ws.resource(out/'selection.json')).read_text())['selected']
    parents={re.sub(r'_m[1248]_(ld|sl)$','',r['name'])[2:] for r in selected if r['origin']=='pluto'}
    oldrows={r['name']:r for r in csv.DictReader((_ws.resource(original/'pluto/results.tsv')).open(),delimiter='\t')}
    jobs=[]
    for parent in sorted(parents):
        d=_ws.resource(_ws.resource(out/'pluto')/parent);d.mkdir(parents=True,exist_ok=True)
        previous=_ws.resource(_ws.resource(original/'pluto')/parent)
        shutil.copyfile(_ws.resource(previous/'tile.sizes'),_ws.resource(d/'tile.sizes'))
        raw=(_ws.resource(previous/'command.txt')).read_text().strip().split(' > ')[0]
        command=shlex.split(raw.replace('~/pluto/polycc',str(_ws.resource(Path.home()/'pluto/polycc'))))
        (_ws.resource(d/'command.txt')).write_text(shlex.join(command)+'\n')
        jobs.append(dict(family=family,parent=parent,directory=str(d),command=command,original_row=oldrows[parent]))
    return jobs

def run(job):
    d=_ws.resource(Path(job['directory']))
    source=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/reference/conv_nchw_stream.c') if job['family']=='flat' else _ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHW/conv_nchw.c')
    pp=['gcc','-E','-P','-DB=1','-DC=64','-DK=64','-DP=16','-DQ=16',str(source),'-o',str(_ws.resource(d/'input.c'))]
    previous_input=(_ws.resource(d/'input.c')).read_bytes() if (_ws.resource(d/'input.c')).exists() else None
    subprocess.run(pp,check=True)
    unchanged=previous_input==(_ws.resource(d/'input.c')).read_bytes() and (_ws.resource(d/'out.c')).exists()
    if unchanged and (_ws.resource(d/'metadata.json')).exists():
        prior=json.load(open(_ws.resource(d/'metadata.json')))
        if prior.get('checksum_ok') and prior.get('out_sha256')==hashlib.sha256((_ws.resource(d/'out.c')).read_bytes()).hexdigest():
            print('PLUTO_REUSED',job['family'],job['parent'],flush=True)
            return prior
    if not unchanged:
        with (_ws.resource(d/'out.log')).open('w') as log:
            r=subprocess.run(job['command'],cwd=d,stdout=log,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=180)
        if r.returncode:raise RuntimeError('Pluto failed: '+str(d))
    previous_log=(_ws.resource(d/'scalar_build.log')).read_text() if (_ws.resource(d/'scalar_build.log')).exists() else ''
    resource_failed='memory' in previous_log.lower()
    compiler='gcc'
    built=subprocess.CompletedProcess([],1)
    if not resource_failed:
        with (_ws.resource(d/'scalar_build.log')).open('w') as log:
            built=subprocess.run(['gcc','-w','-O0','out.c','-o','scalar_check'],cwd=d,stdout=log,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=120)
    if built.returncode and job['family']=='nchw':
        # Use the existing exact AST simplifier to remove unreachable expanded
        # bodies. The raw original and memory-failure logs remain untouched.
        subprocess.run([sys.executable,str(_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2/simplify_scalar.py')),str(d)],check=True,preexec_fn=limit,timeout=120,capture_output=True)
        compiler='gcc, exact simplified Pluto AST'
        with (_ws.resource(d/'scalar_build_simplified.log')).open('w') as log:
            built=subprocess.run(['gcc','-w','-O0','out_simplified.c','-o','scalar_check'],cwd=d,stdout=log,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=120)
    if built.returncode:raise RuntimeError('Scalar build failed: '+str(d))
    test=subprocess.run([str(_ws.resource(d/'scalar_check'))],capture_output=True,text=True,preexec_fn=limit,timeout=60)
    (_ws.resource(d/'scalar_result.log')).write_text(test.stdout+test.stderr)
    if test.returncode or test.stdout.strip()!='checksum -1477.0':raise RuntimeError('Scalar reference mismatch: '+str(d))
    (_ws.resource(d/'scalar_check')).unlink()
    job.update(checksum_ok=True,preprocess=pp,scalar_compiler=compiler,out_sha256=hashlib.sha256((_ws.resource(d/'out.c')).read_bytes()).hexdigest())
    (_ws.resource(d/'metadata.json')).write_text(json.dumps(job,indent=2)+'\n')
    print('PLUTO_PASS',job['family'],job['parent'],flush=True)
    return job

def generate(family):
    # Separate interpreter import paths per family keep their emitters distinct.
    out=_ws.resource(HERE/family);sys.path.insert(0,str(out))
    import gen_kernels as gen
    import pluto2rvv as pluto
    selected=json.loads((_ws.resource(out/'selection.json')).read_text())['selected']
    kernel_dir=_ws.resource(out/'kernels');kernel_dir.mkdir(exist_ok=True)
    rows={r['name']:r for r in csv.DictReader((_ws.resource(_ws.resource(ROOT/('dse' if family=='flat' else 'nchw'))/'pluto/results.tsv')).open(),delimiter='\t')}
    generated=[]
    for entry in selected:
        name=entry['name'];path=_ws.resource(kernel_dir/(name+'.c'));values=entry['values']
        if entry['origin']=='script':
            cfg=tuple(values[:5])+('slides' if values[5] else 'loads',) if family=='flat' else tuple(values[:4])+('slides' if values[6] else 'loads',)
            reason=gen.check(cfg)
            if reason:raise RuntimeError(name+': '+reason)
            guard='#if K != 64 || C != 64'+(' || P != 16' if family=='nchw' else '')
            source=['// Regenerated for conv2_2 from the selected conv1_2 recipe.','#include "../dse.h"',guard,'#error "wrong convolution shape"','#endif',gen.Kernel(cfg).emit()]
            path.write_text('\n'.join(source)+'\n')
        else:
            parent=re.sub(r'_m[1248]_(ld|sl)$','',name)[2:]
            d=_ws.resource(_ws.resource(out/'pluto')/parent)
            mode='slides' if name.endswith('_sl') else 'loads'
            if family=='flat':
                tree,decl,command,tiles=pluto.load_pluto(parent)
                pluto.write_kernel(str(path),parent,'dse_'+name,tree,decl,command,tiles,values[0],mode,rows[parent])
            else:
                tree,decl,tile=pluto.load_pluto(str(d),'dynamic')
                head=['Regenerated for conv2_2, C=K=64 P=Q=16.',f'Original conv1_2 recipe: {name}',json.dumps(json.load(open(_ws.resource(d/'metadata.json')))['command'])]
                pluto.write_kernel(str(path),'dse_'+name,tree,decl,head,values[0],mode,'dynamic')
        generated.append(dict(entry,source_sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
    for origin,table,count in (('pluto','kernels_pluto.c','dse_num_pluto_kernels'),('script','kernels.c','dse_num_gen_kernels')):
        subset=[r for r in generated if r['origin']==origin]
        array='dse_pluto_kernels' if origin=='pluto' else 'dse_gen_kernels'
        lines=['#include "dse.h"']+[f'void dse_{r["name"]}(void);' for r in subset]+[f'const dse_kernel_t {array}[]={{']+[r['entry'] for r in subset]+['};',f'const int {count}={len(subset)};']
        (_ws.resource(out/table)).write_text('\n'.join(lines)+'\n')
    (_ws.resource(out/'manifest.json')).write_text(json.dumps(dict(family=family,layer='conv2_2',shape=dict(C=64,K=64,P=16,Q=16),kernels=generated),indent=2)+'\n')
    print('GENERATED',family,len(generated),flush=True)

if __name__=='__main__':
    if len(sys.argv)>1:generate(sys.argv[1])
    else:
        jobs=materialize('flat')+materialize('nchw')
        print('JOBS',len(jobs),flush=True)
        with ThreadPoolExecutor(2) as pool:
            for f in as_completed([pool.submit(run,j) for j in jobs]):f.result()
        for family in ('flat','nchw'):subprocess.run([sys.executable,__file__,family],check=True)
