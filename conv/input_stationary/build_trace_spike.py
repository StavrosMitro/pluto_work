#!/usr/bin/env python3
"""Build an isolated tracing-capable Spike without changing ~/ara."""
import json,os,subprocess,time,shutil
from pathlib import Path
from pilot import ROOT,limit
from process import run
source=Path.home()/'ara/toolchain/riscv-isa-sim'
out=Path('/tmp/conv-spike-trace-build')
out.mkdir(parents=True,exist_ok=True)
env=dict(os.environ,CC='/usr/bin/gcc',CXX='/usr/bin/g++',CFLAGS='-O2 -g0',CXXFLAGS='-O2 -g0')
configure=[str(source/'configure'),'--prefix='+str(out/'install'),'--enable-commitlog','--enable-histogram','--without-boost','--without-boost-asio','--without-boost-regex']
start=time.monotonic()
with (out/'configure.log').open('w') as f:
    run(configure,cwd=out,env=env,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
with (out/'make.log').open('w') as f:
    # One compiler under one shared heavy slot; benchmark may use the other.
    run(['make','-j1','spike'],cwd=out,env=env,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=7200)
(out/'build_record.json').write_text(json.dumps(dict(source=str(source),configure=configure,make=['make','-j1','spike'],seconds=time.monotonic()-start,source_modified=False,trace_only=True),indent=2)+'\n')
artifact=ROOT/'input_stationary/spike/trace_bin';artifact.mkdir(parents=True,exist_ok=True)
for name in ('spike','build_record.json','config.h'):shutil.copy2(out/name,artifact/name)
print('BUILT',artifact/'spike',flush=True)
