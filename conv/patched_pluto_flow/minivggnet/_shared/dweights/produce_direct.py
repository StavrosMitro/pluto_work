#!/usr/bin/env python3
"""Generate dW RVV: prefer one input load plus two slides for three s taps."""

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
import hashlib
import json
from pathlib import Path
import re
import sys
import rvv_lower
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(ROOT));import batch_tiling as batch
ARA=_ws.resource(Path.home()/'ara')
CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_batch_only')
FLAGS=['-march=rv64imafc_zve64f','-mabi=lp64','-O3','-std=gnu99',
       '-fno-vectorize','-fno-slp-vectorize','-fno-fast-math','-ffp-contract=off',
       '-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0',
       '-mno-implicit-float','-mcmodel=medany',
       '--sysroot='+str(_ws.resource(ARA/'install/riscv-llvm/riscv64-unknown-elf')),
       '-resource-dir='+str(_ws.resource(ARA/'install/riscv-llvm-fp16only-rt/resource-dir'))]
SAMPLES={('nchw','conv1_2',16,1,3,'sl'),('nchw','conv2_2',32,2,3,'sl'),
         ('flat','conv1_2',64,4,3,'sl'),('flat','conv2_2',16,8,1,'ld'),
         ('nhwc','conv1_2',32,2,1,'ld'),('nhwc','conv2_2',64,1,1,'ld')}

def one(job):
    meta,m,u,mode=job;layout=meta['layout'];shape=meta['shape']
    group=f"{layout}_{meta['layer']}_n{shape['N']}";name=f'm{m}_s{u}_{mode}'
    directory=_ws.resource(_ws.resource(OUT/group)/name);directory.mkdir(parents=True,exist_ok=True)
    source=_ws.resource(ROOT/meta['output'])
    sampled=(layout,meta['layer'],shape['N'],m,u,mode) in SAMPLES
    key=hashlib.sha256(json.dumps([meta['key'],m,u,mode,batch.sha(_ws.resource(Path(rvv_lower.__file__))),batch.sha(_ws.resource(Path(rvv_lower.format_rvv.__file__)))],sort_keys=True).encode()).hexdigest()
    result_path=_ws.resource(directory/'result.json')
    if result_path.exists():
        old=json.loads(result_path.read_text())
        if old.get('key')==key and old.get('complete') and (not sampled or old.get('host_check')==old.get('object_audit')=='PASS') and all(batch.sha(_ws.resource(directory/p))==h for p,h in old['artifacts'].items()):return old
    text,info=rvv_lower.generate(source,meta,m,u,mode)
    if result_path.exists():
        old=json.loads(result_path.read_text())
        if old.get('complete') and old.get('lowering')==info and old.get('artifacts',{}).get('rvv.c')==hashlib.sha256(text.encode()).hexdigest() and all(batch.sha(_ws.resource(directory/p))==h for p,h in old['artifacts'].items()):
            host_same=True
            if sampled:
                host,_=rvv_lower.generate(source,meta,m,u,mode,True)
                host_same=hashlib.sha256(host.encode()).hexdigest()==old['artifacts'].get('host.c')
            if host_same:
                old['key']=key;old['reuse_reason']='Exact unchanged RVV and host bodies after lowerer edit'
                batch.save(result_path,old);return old
    (_ws.resource(directory/'rvv.c')).write_text(text)
    result=dict(key=key,group=group,name=name,layout=layout,layer=meta['layer'],shape=shape,
                directory=str(_ws.relative(directory, ROOT)),source=str(_ws.relative(source, ROOT)),
                lowering=info,sampled=sampled,host_check='not_sampled',object_audit='not_sampled',
                complete=False,fpga_run=False)
    if sampled:
        host,same=rvv_lower.generate(source,meta,m,u,mode,True);assert same==info
        (_ws.resource(directory/'host.c')).write_text(host)
        defs=[f'-D{k}={v}' for k,v in dict(**shape,LAYOUT={'nchw':0,'nhwc':1,'flat':2}[layout]).items()]
        command=['clang','-O2','-march=native','-std=gnu99','-fno-fast-math','-ffp-contract=off',
                 '-fsanitize=undefined,bounds','-DDW_HOST_VLMAX=7',*defs,
                 '-I'+str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')),'host.c',str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')),'-lm','-o','host.check']
        batch.operation(command,directory,'host.build.log')
        log=batch.operation([str(_ws.resource(directory/'host.check'))],directory,'host.log',300)
        assert 'RESULT PASS' in log;result['host_check']='PASS'
        command=[str(CC),*FLAGS,'-c','rvv.c','-o','rvv.o']
        result['compile_command']=command
        batch.operation(command,directory,'compile.log')
        dis=batch.operation([str(_ws.resource(CC.with_name('llvm-objdump'))),'--no-show-raw-insn','--mattr=+v,+f','-d','rvv.o'],directory,'disassembly.txt')
        assert not re.search(r'\s(?:fld|fsd|f\w+\.d)\s',dis),'unexpected double instruction'
        assert not re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s',dis),'vector spill'
        assert ('vfredusum.vs' in dis)==info['horizontal_reduction']
        if mode=='sl':assert 'vfslide1down.vf' in dis
        result['object_audit']='PASS'
    result['complete']=True
    result['artifacts']={p.name:batch.sha(p) for p in _ws.iterdir(directory) if p.is_file() and p.name!='result.json'}
    batch.save(result_path,result)
    print(group,name,'host',result['host_check'],'object',result['object_audit'],flush=True)
    return result

def main():
    OUT.mkdir(exist_ok=True)
    scalar=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/summary.json')).read_text());assert scalar['complete']
    tags=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue/pool.json')).read_text())['tags'];jobs=[]
    for meta in scalar['results']:
        layout=meta['layout'];shape=meta['shape'];extent=shape['C'] if layout=='nhwc' else shape['Q'] if layout=='nchw' else shape['P']*(shape['Q']+2)
        for m in (1,2,4,8):
            if m>1 and not any(v//32*(m//2)<extent for v in tags.values()):continue
            # Select by layout/LMUL, not by exact old output tuple: otherwise
            # a larger ld register block would evade the slides preference.
            configs=[(3,'sl')] if layout!='nhwc' and (3+3)*m<=32 else [(1,'ld')]
            for u,mode in configs:jobs.append((meta,m,u,mode))
    with concurrent.futures.ThreadPoolExecutor(2) as workers:results=list(workers.map(one,jobs))
    summary=dict(complete=all(r['complete'] for r in results),sources=len(results),
                 host_checks=sum(r['host_check']=='PASS' for r in results),
                 compiled_audits=sum(r['object_audit']=='PASS' for r in results),
                 results=results,fpga_run=False,full_unroll_sweep=False,
                 scope='Prefer s3 with one vector input load + two slides; ld only for NHWC channel SIMD or current m8 register fallback',
                 access_policy='slides_preferred_2plus1',
                 generator_sha256=batch.sha(_ws.resource(Path(__file__))),lowerer_sha256=batch.sha(_ws.resource(Path(rvv_lower.__file__))),formatter_sha256=batch.sha(_ws.resource(Path(rvv_lower.format_rvv.__file__))))
    batch.save(_ws.resource(OUT/'summary.json'),summary)
    (_ws.resource(OUT/'README.md')).write_text('# Direct dWeights RVV, batch-only cache tiling\n\n'+
        f"{len(results)} sources; {summary['host_checks']} sampled host checks and {summary['compiled_audits']} object audits PASS.\n\n"+
        'NCHW/Flat use lane-private vector accumulators and a final horizontal sum per batch tile. '
        'NCHW/NHWC configure their full power-of-two vector axis once per function and retain the returned-VL loop step. '
        'Flat retains dynamic tu strips and restores the initialized lane span before horizontal sums. '
        'Spatial variants use s3 and one input vector plus two scalar fills/slides per spatial chunk; no competing s1/s3 ld variants. '
        'Flat m8 retains ld because three accumulators plus operand groups do not fit the current generator budget. '
        'NHWC retains channel accumulators over n,h,w, without horizontal reduction. '
        'Original outer Pluto tile/output loops are retained by AST lowering. '
        'NHWC ld denotes channel-vector loads, without this spatial sliding opportunity. '
        'This initial set is not an exhaustive dW output/register-unroll sweep. No FPGA runs.\n')
    print('DIRECT COMPLETE',len(results),'host',summary['host_checks'],'objects',summary['compiled_audits'],flush=True)

if __name__=='__main__':main()
