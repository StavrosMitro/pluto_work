#!/usr/bin/env python3
"""Enable only Spike's upstream PC histogram, reusing ABI-compatible objects.

RISCV_ENABLE_HISTOGRAM occurs only in execute.cc and processor.cc; pc_histogram
is already an unconditional member in processor.h. Commit logging remains off,
so state_t layout and all original instruction implementations are unchanged.
"""
import argparse,hashlib,json,shutil,subprocess
from pathlib import Path
from pilot import ROOT,limit
from process import run
ap=argparse.ArgumentParser();ap.add_argument('--vl-hook',action='store_true');args=ap.parse_args()
source=Path.home()/'ara/toolchain/riscv-isa-sim';original=source/'build'
out=Path('/tmp/conv-spike-histogram'+('-vl' if args.vl_hook else ''));out.mkdir(exist_ok=True)
artifact=ROOT/'input_stationary/spike/trace_bin';artifact.mkdir(exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
installed=Path.home()/'ara/install/riscv-isa-sim/bin/spike'
assert sha(original/'spike')==sha(installed),'existing object build must match the measured Spike binary'
assert '#ifdef RISCV_ENABLE_HISTOGRAM' not in (source/'riscv/processor.h').read_text()
config=(original/'config.h').read_text();assert '/* #undef RISCV_ENABLE_COMMITLOG */' in config
includes=[original,source,*[source/x for x in ('fesvr','riscv','disasm','customext','fdt','softfloat','spike_main','spike_dasm')]]
commands=[]
for name in ('execute','processor'):
    code=source/'riscv'/(name+'.cc')
    if args.vl_hook and name=='execute':
        text=code.read_text();anchor='inline reg_t execute_insn(processor_t* p, reg_t pc, insn_fetch_t fetch)\n{'
        assert text.count(anchor)==1
        text=text.replace('#include <cassert>','#include <cassert>\n#include "spike_vl_trace.h"')
        text=text.replace(anchor,anchor+'\n  conv_trace_vector_memory(p,pc);')
        code=out/'execute.cc';code.write_text(text)
    cmd=['/usr/bin/g++','-O2','-g0','-fPIC','-std=c++17','-DRISCV_ENABLE_HISTOGRAM',f'-I{ROOT}/input_stationary',*[f'-I{p}' for p in includes],'-c',str(code),'-o',str(out/(name+'.o'))]
    commands.append(cmd)
    with (out/(name+'.log')).open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
shutil.copy2(original/'libriscv.a',out/'libriscv.a')
cmd=['ar','r',str(out/'libriscv.a'),str(out/'execute.o'),str(out/'processor.o')];commands.append(cmd);run(cmd,check=True,preexec_fn=limit,timeout=120)
libs=[original/'libspike_main.a',out/'libriscv.a',*[original/('lib'+n+'.a') for n in ('disasm','softfloat','fesvr','fdt')]]
filename='spike_vl' if args.vl_hook else 'spike'
cmd=['/usr/bin/g++','-Wl,--export-dynamic','-o',str(artifact/filename),str(original/'spike.o'),*map(str,libs),'-lpthread','-lboost_regex','-lboost_system'];commands.append(cmd)
with (out/'link.log').open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=120)
record=dict(histogram=True,commitlog=False,vector_vl_counters=args.vl_hook,original_spike_sha256=sha(installed),spike_sha256=sha(artifact/filename),commands=commands,original_sources_modified=False,upstream_source_hashes={str(p.relative_to(source)):sha(p) for p in [source/'riscv/execute.cc',source/'riscv/processor.cc',source/'riscv/processor.h',original/'config.h']})
if args.vl_hook:record.update(generated_execute_sha256=sha(out/'execute.cc'),counter_header_sha256=sha(ROOT/'input_stationary/spike_vl_trace.h'))
(artifact/('vl_build_record.json' if args.vl_hook else 'build_record.json')).write_text(json.dumps(record,indent=2)+'\n')
print('BUILT',artifact/filename,flush=True)
