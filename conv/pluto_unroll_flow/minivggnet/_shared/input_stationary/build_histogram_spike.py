#!/usr/bin/env python3
"""Enable only Spike's upstream PC histogram, reusing ABI-compatible objects.

RISCV_ENABLE_HISTOGRAM occurs only in execute.cc and processor.cc; pc_histogram
is already an unconditional member in processor.h. Commit logging remains off,
so state_t layout and all original instruction implementations are unchanged.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse, hashlib, json, shutil; from workspace_paths import subprocess
from pathlib import Path
from pilot import ROOT,limit
from process import run
ap=argparse.ArgumentParser();ap.add_argument('--vl-hook',action='store_true');args=ap.parse_args()
source=_ws.resource(Path.home()/'ara/toolchain/riscv-isa-sim');original=_ws.resource(source/'build')
out=_ws.resource(Path('/tmp/conv-spike-histogram'+('-vl' if args.vl_hook else '')));out.mkdir(exist_ok=True)
artifact=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/trace_bin');artifact.mkdir(exist_ok=True)
sha=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
installed=_ws.resource(Path.home()/'ara/install/riscv-isa-sim/bin/spike')
assert sha(_ws.resource(original/'spike'))==sha(installed),'existing object build must match the measured Spike binary'
assert '#ifdef RISCV_ENABLE_HISTOGRAM' not in (_ws.resource(source/'riscv/processor.h')).read_text()
config=(_ws.resource(original/'config.h')).read_text();assert '/* #undef RISCV_ENABLE_COMMITLOG */' in config
includes=[original,source,*[_ws.resource(source/x) for x in ('fesvr','riscv','disasm','customext','fdt','softfloat','spike_main','spike_dasm')]]
commands=[]
for name in ('execute','processor'):
    code=_ws.resource(_ws.resource(source/'riscv')/(name+'.cc'))
    if args.vl_hook and name=='execute':
        text=code.read_text();anchor='inline reg_t execute_insn(processor_t* p, reg_t pc, insn_fetch_t fetch)\n{'
        assert text.count(anchor)==1
        text=text.replace('#include <cassert>','#include <cassert>\n#include "spike_vl_trace.h"')
        text=text.replace(anchor,anchor+'\n  conv_trace_vector_memory(p,pc);')
        code=_ws.resource(out/'execute.cc');code.write_text(text)
    cmd=['/usr/bin/g++','-O2','-g0','-fPIC','-std=c++17','-DRISCV_ENABLE_HISTOGRAM',f'-I{ROOT}/input_stationary',*[f'-I{p}' for p in includes],'-c',str(code),'-o',str(_ws.resource(out/(name+'.o')))]
    commands.append(cmd)
    with (_ws.resource(out/(name+'.log'))).open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
shutil.copy2(_ws.resource(original/'libriscv.a'),_ws.resource(out/'libriscv.a'))
cmd=['ar','r',str(_ws.resource(out/'libriscv.a')),str(_ws.resource(out/'execute.o')),str(_ws.resource(out/'processor.o'))];commands.append(cmd);run(cmd,check=True,preexec_fn=limit,timeout=120)
libs=[_ws.resource(original/'libspike_main.a'),_ws.resource(out/'libriscv.a'),*[_ws.resource(original/('lib'+n+'.a')) for n in ('disasm','softfloat','fesvr','fdt')]]
filename='spike_vl' if args.vl_hook else 'spike'
cmd=['/usr/bin/g++','-Wl,--export-dynamic','-o',str(_ws.resource(artifact/filename)),str(_ws.resource(original/'spike.o')),*map(str,libs),'-lpthread','-lboost_regex','-lboost_system'];commands.append(cmd)
with (_ws.resource(out/'link.log')).open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=120)
record=dict(histogram=True,commitlog=False,vector_vl_counters=args.vl_hook,original_spike_sha256=sha(installed),spike_sha256=sha(_ws.resource(artifact/filename)),commands=commands,original_sources_modified=False,upstream_source_hashes={str(_ws.relative(p, source)):sha(p) for p in [_ws.resource(source/'riscv/execute.cc'),_ws.resource(source/'riscv/processor.cc'),_ws.resource(source/'riscv/processor.h'),_ws.resource(original/'config.h')]})
if args.vl_hook:record.update(generated_execute_sha256=sha(_ws.resource(out/'execute.cc')),counter_header_sha256=sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary/spike_vl_trace.h')))
(_ws.resource(artifact/('vl_build_record.json' if args.vl_hook else 'build_record.json'))).write_text(json.dumps(record,indent=2)+'\n')
print('BUILT',_ws.resource(artifact/filename),flush=True)
