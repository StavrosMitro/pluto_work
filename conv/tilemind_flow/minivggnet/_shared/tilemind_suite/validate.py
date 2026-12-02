#!/usr/bin/env python3
"""Reproducible local checks of generated MiniVGG code; never accesses a board.

Native checks compare every output to independent convolution/adjoint formulas.
Spike uses those verified buffers, including the exact production RVV source.
Compilation checks every variant; simulation is representative, not exhaustive.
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
from workspace_paths import subprocess
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path

from kernels import harness
from organize import aliases,test_id,write_metadata

ARA = _ws.resource(Path('/home/stavros/ara'))
MEMORY_MIB = 768
RUNTIME_DIR = None
CC = _ws.resource(ARA/'install/riscv-llvm/bin/clang')
SPIKE = _ws.resource(ARA/'install/riscv-isa-sim/bin/spike')
APPS = _ws.resource(ARA/'apps')
RT = _ws.resource(APPS/'riscv-tests/benchmarks/common')
FLAGS = ['-march=rv64gcv_zfh_zvfh','-mabi=lp64d','-mno-relax','-fuse-ld=lld',
         '--sysroot='+str(_ws.resource(ARA/'install/riscv-llvm/riscv64-unknown-elf')),
         '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
         '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',
         '-O3','-ffast-math','-fno-common','-fno-builtin-printf','-DPREALLOCATE=1',
         '-DSPIKE=1','-ffunction-sections','-fdata-sections','-std=gnu99',
         '-Wno-unused-command-line-argument']
for folder in [_ws.resource(APPS/'common'),RT,_ws.resource(APPS/'riscv-tests/env')]:
    FLAGS += ['-I',str(folder)]


def run(command, log, timeout=300):
    # prlimit avoids running Python between fork/exec in concurrent workers.
    with log.open('w') as handle:
        subprocess.run(['prlimit','--as='+str(MEMORY_MIB*1024**2),'--',*[str(x) for x in command]],
                       stdout=handle,stderr=subprocess.STDOUT,check=True,timeout=timeout)


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def representative(rows):
    # High U exercises main+cleanup output loops. FLAT m8 exercises SIMD tails.
    flat='flat' in rows[0]['case']
    preferred=[r for r in rows if r['vlen']==(1024 if flat else 256)
               and r['lmul']==(8 if flat else 1)]
    return max(preferred or rows,key=lambda r:(r.get('strip_unroll',1),sum(u>1 for u in r.get('factors',{}).values()),r['registers_reserved']))


def samples(rows,count):
    selected=[representative(rows)]
    if any(r.get('seed_reuses_dead_input') for r in rows):
        largest=max(rows,key=lambda r:(r['lmul'],r['strip_unroll'],r['vlen']))
        if largest not in selected:selected.append(largest)
    def tail(r):
        lo,hi=map(int,r['simd_bounds']);vl=r['vlen']*r['lmul']//32
        return (hi-lo+1)%vl!=0
    keys=[lambda r:(r['strip_unroll']==2,sum(u>1 for u in r['factors'].values())),
          lambda r:(tail(r) and r['strip_unroll']>1,r['strip_unroll'],sum(u>1 for u in r['factors'].values())),
          lambda r:(r['lmul'],sum(u>1 for u in r['factors'].values())),
          lambda r:sum(d%r['factors'][a]!=0 for a,d in r['dimensions'].items())]
    for key in keys:
        row=max(rows,key=key)
        if row not in selected:selected.append(row)
    return selected[:count]


def definitions(case):
    return '\n'.join('float '+name+''.join(f'[{n}]' for n in shape)+';'
                     for name,shape in case['arrays'].items())+'\n'


def native(directory, case, row):
    variant=_ws.resource(Path(row['directory']))
    target=_ws.resource(_ws.resource(directory/'validation')/test_id(row));target.mkdir(parents=True,exist_ok=True)
    program=_ws.resource(target/'native_program.c')
    program.write_text(definitions(case)+f'#include "{variant}/host.c"\n')
    check=harness(case,program,poison=True)
    # Dump only after all outputs match the independent mathematical reference.
    dumps=[]
    for name in case['arrays']:
        output=_ws.resource(target/(name+'.bin'))
        dumps.append(f'{{ FILE *f=fopen("{output}","wb"); if(!f)return 2; '
                     f'if(fwrite({name},1,sizeof({name}),f)!=sizeof({name}))return 3; fclose(f); }}')
    check=check.replace('return bad!=0;', 'if(bad)return 1;\n'+'\n'.join(dumps)+'\nreturn 0;')
    (_ws.resource(target/'native_check.c')).write_text(check)
    run(['gcc','-O2','-march=native',_ws.resource(target/'native_check.c'),'-lm','-o',_ws.resource(target/'native_check')],_ws.resource(target/'native_build.log'))
    run([_ws.resource(target/'native_check')],_ws.resource(target/'native.log'),600)
    return dict(variant=test_id(row),host_sha256=sha(_ws.resource(variant/'host.c')),
                result=(_ws.resource(target/'native.log')).read_text().strip(),all_outputs=True)


def scalar(directory,case,row):
    target=_ws.resource(directory/'validation');source=_ws.resource(Path(row['scalar_source']))
    (_ws.resource(target/'scalar_check.c')).write_text(harness(case,source))
    run(['gcc','-O2','-march=native',_ws.resource(target/'scalar_check.c'),'-lm','-o',_ws.resource(target/'scalar_check')],_ws.resource(target/'scalar_build.log'))
    run([_ws.resource(target/'scalar_check')],_ws.resource(target/'scalar.log'),600)
    return dict(source=str(source),scalar_sha256=sha(source),
                result=(_ws.resource(target/'scalar.log')).read_text().strip(),all_outputs=True)


def spike(directory,case,row):
    variant=_ws.resource(Path(row['directory']));target=_ws.resource(_ws.resource(directory/'validation')/test_id(row))
    code=['#include <stdio.h>','#include <stddef.h>']
    for name,shape in case['arrays'].items():
        if name=='O':
            code.append('float O'+''.join(f'[{n}]' for n in shape)+';')
        else:
            code.append(f'asm(".pushsection .data\\n.balign 64\\n.global {name}\\n{name}:\\n.incbin \\\"{target}/{name}.bin\\\"\\n.popsection");')
    code += [f'asm(".pushsection .data\\n.balign 64\\n.global expected\\nexpected:\\n.incbin \\\"{target}/O.bin\\\"\\n.popsection");',
             'extern float expected[];',f'#include "{variant}/rvv.c"',
             'int main(void) { size_t bytes; asm volatile("csrr %0, vlenb":"=r"(bytes));',
             f'if(bytes!={row["vlen"]//8})return 2;', 'kernel();',
             'long bad=0; for(size_t q=0;q<sizeof(O)/sizeof(float);q++) if(((float*)O)[q]!=expected[q])bad++;',
             'printf("RVV outputs=%ld bad=%ld\\n",(long)(sizeof(O)/sizeof(float)),bad); return bad!=0; }']
    (_ws.resource(target/'spike_check.c')).write_text('\n'.join(code)+'\n')
    runtime=[_ws.resource(RT/'crt.S.o.spike'),_ws.resource(RT/'syscalls.c.o.spike')]
    runtime += [_ws.resource(APPS/f'common/{name}.c.o.spike') for name in ('util','printf','serial')]
    linker=_ws.resource(RT/'test.ld')
    if RUNTIME_DIR:
        runtime=[RUNTIME_DIR/p.name for p in runtime];linker=_ws.resource(RUNTIME_DIR/'test.ld')
    run([CC,*FLAGS,_ws.resource(target/'spike_check.c'),*runtime,'-static','-nostartfiles','-nostdlib',
         '-T'+str(linker),'-Wl,--gc-sections','-lm','-o',_ws.resource(target/'check.spike')],_ws.resource(target/'spike_build.log'))
    run([SPIKE,'-m128','--isa=rv64gcv_zfh',f'--varch=vlen:{row["vlen"]},elen:64',_ws.resource(target/'check.spike')],_ws.resource(target/'spike.log'),600)
    return dict(variant=test_id(row),rvv_sha256=sha(_ws.resource(variant/'rvv.c')),
                result=(_ws.resource(target/'spike.log')).read_text().strip(),all_outputs=True)


def compile_all(directory,rows,jobs=1):
    target=_ws.resource(directory/'validation');target.mkdir(exist_ok=True)
    # Identical C needs one compilation; retain provenance for every variant.
    prior=_ws.resource(target/'compiled.json');context_file=_ws.resource(target/'compile_context.json')
    stat=CC.stat()
    context=dict(compiler=str(CC),compiler_size=stat.st_size,compiler_mtime_ns=stat.st_mtime_ns,flags=FLAGS)
    cache_ok=context_file.exists() and json.loads(context_file.read_text())==context
    done={r['rvv_sha256']:r['object'] for r in json.loads(prior.read_text())
          if _ws.resource(Path(r['object'])).exists()} if prior.exists() and cache_ok else {}
    results=[];used=set();commands=[]
    for row in rows:
        path=_ws.resource(Path(row['directory']));key=sha(_ws.resource(path/'rvv.c'))
        if key!=row['rvv_sha256']:raise ValueError('RVV source changed: '+str(path))
        if key not in done:
            # Keep objects shared by unchanged variants intact after edits.
            obj=_ws.resource(target/('rvv_'+key+'.o'))
            commands.append(([CC,*FLAGS,'-c',_ws.resource(path/'rvv.c'),'-o',obj],_ws.resource(target/(path.name+'.compile.log'))))
            done[key]=str(obj)
        used.add(key)
        results.append(dict(variant=path.name,rvv_sha256=key,object=done[key]))
    with ThreadPoolExecutor(max_workers=jobs) as executor:
        futures=[executor.submit(run,command,log) for command,log in commands]
        for future in futures:future.result()
    (_ws.resource(target/'compiled.json')).write_text(json.dumps(results,indent=2)+'\n')
    context_file.write_text(json.dumps(context,indent=2)+'\n')
    return dict(variants=len(rows),unique_sources=len(used),all_compiled=True,jobs=jobs,
                memory_mib_per_process=MEMORY_MIB,context=context)


def refresh(rows,report,manifest):
    """Status belongs to the exact checked source hash, never the whole family."""
    compiled=_ws.resource(manifest.parent.parent/'validation/compiled.json')
    checked={r['variant']:r['rvv_sha256'] for r in json.loads(compiled.read_text())} if compiled.exists() else {}
    for row in rows:
        path=_ws.resource(Path(row['directory']))
        row['rvv_compiled']=any(checked.get(name)==row['rvv_sha256'] for name in aliases(row))
        for key,field,hashkey in [('native','native_validated','host_sha256'),('spike','spike_validated','rvv_sha256')]:
            results=[report.get(key,{})]+[v.get(key,{}) for v in report.get('checks',{}).values()]
            row[field]=any(result.get('variant') in aliases(row) and result.get(hashkey)==row[hashkey] for result in results)
    write_metadata(rows)
    contents=json.loads(manifest.read_text())
    contents.update(case=rows[0]['case'],count=len(rows),variants=rows)
    manifest.write_text(json.dumps(contents,indent=2)+'\n')


def check_sample(directory,case,row,args,previous):
    checks=dict(previous)
    for flag,key,action in [(args.native,'native',native),(args.spike,'spike',spike)]:
        if flag:
            checks[key]=action(directory,case,row)
            print(directory.name,key,checks[key],flush=True)
    return test_id(row),checks


def validate_case(directory,args):
    case=json.loads((_ws.resource(directory/'case.json')).read_text())
    manifest=_ws.resource(directory/'unrolls/manifest.json')
    rows=json.loads(manifest.read_text())['variants']
    # Resolve copied artifacts relative to their current case directory.
    for entry in rows:
        entry['directory']=str(_ws.resource(_ws.resource(directory/'unrolls')/_ws.resource(Path(entry['directory'])).name))
        for key in ('scalar_source',):
            old=_ws.resource(Path(entry[key]));parts=old.parts
            if directory.name in parts:
                entry[key]=str(_ws.resource(directory.joinpath(*parts[parts.index(directory.name)+1:])))
    row=representative(rows);target=_ws.resource(directory/'validation');target.mkdir(exist_ok=True)
    scalar_only=args.scalar and not (args.native or args.compile or args.spike)
    report_path=_ws.resource(target/('scalar_result.json' if scalar_only else 'result.json'))
    report=json.loads(report_path.read_text()) if report_path.exists() else dict(case=case['name'])
    for flag,key,action in [(args.scalar,'scalar',lambda:scalar(directory,case,row)),
                            (args.compile,'compile',lambda:compile_all(directory,rows,args.jobs))]:
        if flag:
            report[key]=action()
            report_path.write_text(json.dumps(report,indent=2)+'\n')
            print(directory.name,key,report[key],flush=True)
    selected=samples(rows,args.samples) if args.native or args.spike else []
    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        futures=[executor.submit(check_sample,directory,case,row,args,
                    report.get('checks',{}).get(test_id(row),{})) for row in selected]
        for future in as_completed(futures):
            name,checks=future.result()
            report.setdefault('checks',{})[name]=checks
            report_path.write_text(json.dumps(report,indent=2)+'\n')
    if not scalar_only:refresh(rows,report,manifest)


def main():
    global ARA,CC,SPIKE,APPS,RT,FLAGS,MEMORY_MIB,RUNTIME_DIR
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out-dir',type=Path,required=True)
    parser.add_argument('--only',nargs='*')
    parser.add_argument('--native',action='store_true')
    parser.add_argument('--scalar',action='store_true')
    parser.add_argument('--compile',action='store_true')
    parser.add_argument('--spike',action='store_true')
    parser.add_argument('--ara-root',type=Path,default=ARA)
    parser.add_argument('--jobs',type=int,default=1,help='Total child-process budget across all cases')
    parser.add_argument('--case-jobs',type=int,default=1,help='Cases checked concurrently within --jobs')
    parser.add_argument('--memory-mib',type=int,default=768,help='Address-space limit per child process')
    parser.add_argument('--samples',type=int,default=1,help='Representative vector/blocking/tail coverage, up to 5 per case')
    parser.add_argument('--runtime-dir',type=Path,help='Optional private copy of the existing Ara Spike runtime objects/test.ld')
    args=parser.parse_args();root=_ws.resource(args.out_dir.resolve())
    if args.jobs<1 or args.case_jobs<1 or args.memory_mib<128:parser.error('Invalid worker or memory limit')
    MEMORY_MIB=args.memory_mib
    RUNTIME_DIR=_ws.resource(args.runtime_dir.expanduser().resolve()) if args.runtime_dir else None
    new_ara=_ws.resource(args.ara_root.expanduser().resolve())
    FLAGS=[flag.replace(str(ARA),str(new_ara)) for flag in FLAGS]
    ARA=new_ara;CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang');SPIKE=_ws.resource(ARA/'install/riscv-isa-sim/bin/spike')
    os.environ['PATH']=str(SPIKE.parent)+os.pathsep+os.environ.get('PATH','')
    APPS=_ws.resource(ARA/'apps');RT=_ws.resource(APPS/'riscv-tests/benchmarks/common')
    directories=[d for d in sorted(_ws.iterdir(root)) if (_ws.resource(d/'case.json')).exists()
                 and (not args.only or d.name in args.only)]
    if not directories:parser.error('No matching cases')
    case_jobs=min(args.case_jobs,args.jobs,len(directories))
    # The jobs limit is global: each active case receives a fixed share.
    args.jobs=max(1,args.jobs//case_jobs)
    with ThreadPoolExecutor(max_workers=case_jobs) as executor:
        futures=[executor.submit(validate_case,d,args) for d in directories]
        for future in as_completed(futures):future.result()


if __name__=='__main__':main()
