"""Existing RTL executable only; isolated runtime copies; no board or RTL edits."""
import concurrent.futures
import hashlib
import json
from pathlib import Path
import subprocess
import os
import sys

HERE=Path(__file__).resolve().parent
ARA=Path('/home/smitropoulos/ara_alnet')
CC=ARA/'install/riscv-llvm/bin/clang'
MODEL=ARA/'hardware/build/verilator/Vara_tb_verilator'
JOB=Path('/home/smitropoulos/pluto_work_runs/flat_correction_20261112')
SPIKE=ARA/'install/riscv-isa-sim/bin/spike'
os.environ['PATH']=str(SPIKE.parent)+os.pathsep+os.environ['PATH']
FLAGS=['-march=rv64gcv_zfh_zvfh','-mabi=lp64d','-mno-relax','-mcmodel=medany','-O2',
       '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
       '-mno-implicit-float','-ffunction-sections','-fdata-sections',
       '--sysroot='+str(ARA/'install/riscv-llvm/riscv64-unknown-elf'),'-I'+str(ARA/'apps/common'),
       '-DNR_LANES=4','-DVLEN=2048','-fno-builtin-printf']

def run(cmd,log,timeout=180):
    with log.open('w') as out:
        p=subprocess.run([str(x) for x in cmd],stdout=out,stderr=subprocess.STDOUT,timeout=timeout)
    return p.returncode

# Link a driver against the SAME compiled RTL archives. Only the C++ thread
# count changes: the unmodified driver creates 40 host threads on coroni.
modeldir=MODEL.parent
src=(ARA/'hardware/tb/verilator/ara_tb.cpp').read_text().replace(
    'int main(int argc, char **argv) {',
    'int main(int argc, char **argv) {\n  Verilated::threadContextp()->threads(8);')
if len(sys.argv)>1 and sys.argv[1]=='observe':
    prefix='ara_tb_verilator__DOT__dut__DOT__i_ara_soc__DOT__i_system__DOT__i_ara__DOT__i_sldu__DOT__'
    fields=['state_q','issue_cnt_q','commit_cnt_q','i_p2_stride_gen__DOT__popc_q','i_p2_stride_gen__DOT__spare_stride_q']
    observer='''
#include "Vara_tb_verilator___024root.h"
#include "sim_ctrl_extension.h"
#include <cstdio>
class SlideObserver : public SimCtrlExtension {
 ara_tb_verilator *tb;
 public: explicit SlideObserver(ara_tb_verilator *p):tb(p){}
 void OnClock(unsigned long t) override {
  if(t==20000 || t==30000 || t==39999) {
   auto *r=tb->dut().rootp;
   fprintf(stderr,"SLDU t=%lu state=%u issue=%u commit=%u popc=%u spare=%u\\n",t,ARGS);
  }
 }
};
'''.replace('ARGS',','.join('unsigned(r->'+prefix+f+')' for f in fields))
    src=src.replace('int main(int argc, char **argv) {',observer+'\nint main(int argc, char **argv) {')
    src=src.replace('simctrl.RegisterExtension(&memutil);','simctrl.RegisterExtension(&memutil);\n SlideObserver observer(tb);simctrl.RegisterExtension(&observer);')
(HERE/'driver_8threads.cpp').write_text(src)
inc=[modeldir,ARA/'install/verilator/share/verilator/include',ARA/'install/verilator/share/verilator/include/vltstd']
for name in ('lowrisc_dv_verilator_memutil_dpi','lowrisc_dv_verilator_memutil_verilator','lowrisc_dv_verilator_simutil_verilator'):
    inc.append(ARA/'hardware/tb/verilator'/name/'cpp')
objs=[modeldir/(name+'.o') for name in ('dpi_memutil','sv_scoped','verilator_memutil','verilated_toplevel','verilator_sim_ctrl','verilated','verilated_dpi','verilated_threads')]
assert run(['g++','-std=c++14','-O1','-faligned-new','-DTOPLEVEL_NAME=ara_tb_verilator','-DNR_LANES=4','-DVM_TRACE=0',
            *['-I'+str(p) for p in inc],HERE/'driver_8threads.cpp',*objs,modeldir/'Vara_tb_verilator__ALL.a',
            modeldir/'Vlane_1/liblane_1.a','-lelf','-pthread','-latomic','-o',HERE/'sim_8threads'],HERE/'driver_build.log')==0
MODEL=HERE/'sim_8threads'

runtime=HERE/'runtime';runtime.mkdir(exist_ok=True)
for name in ('crt0.S','printf.c','serial.c','util.c','string.c'):
    assert run([CC,*FLAGS,'-c',ARA/'apps/common'/name,'-o',runtime/(name+'.o')],runtime/(name+'.log'))==0
objects=list(runtime.glob('*.o'))
cases=[(4,34,32,0),(4,34,32,1),(4,34,32,2),(4,2,30,0),(4,32,32,0),(4,18,16,2)]
profile=sys.argv[1] if len(sys.argv)>1 else 'regular'
if profile=='hang':cases=[(4,96,16,0),(4,96,16,2)]
if profile=='observe':cases=[(4,96,16,0)]

def check(case):
    m,off,length,mode=case
    folder=HERE/('m%d_o%d_l%d_mode%d'%case);folder.mkdir(exist_ok=True)
    defines=['-DLMUL='+str(m),'-DOFFSET='+str(off),'-DLENGTH='+str(length),'-DMODE='+str(mode)]
    obj=folder/'probe.o'
    assert run([CC,*FLAGS,*defines,'-c',HERE/'slide_probe.c','-o',obj],folder/'compile.log')==0
    elf=folder/'rtl.elf'
    assert run([CC,*FLAGS,'-fuse-ld=lld',*objects,obj,'-static','-nostartfiles',
                '-Wl,--gc-sections','-T'+str(ARA/'apps/common/link.ld'),'-lm','-o',elf],folder/'link.log')==0
    rc=run([MODEL,'--meminit=ram,'+str(elf)+',elf','--term-after-cycles=40000'],folder/'rtl.log',600)
    text=(folder/'rtl.log').read_text()
    result=dict(lmul=m,offset=off,length=length,mode=mode,rtl_rc=rc,
                pass_check='END bad=0' in text,finished='END bad=' in text,invalid='INVALID' in text)
    print(result,flush=True)
    return result

with concurrent.futures.ThreadPoolExecutor(3) as pool:
    results=list(pool.map(check,cases))
(HERE/('results_'+profile+'.json' if profile!='regular' else 'results.json')).write_text(json.dumps(dict(model_sha256=hashlib.sha256(MODEL.read_bytes()).hexdigest(),
    rtl_archives_sha256={str(p):hashlib.sha256(p.read_bytes()).hexdigest() for p in (modeldir/'Vara_tb_verilator__ALL.a',modeldir/'Vlane_1/liblane_1.a')},
    source_sha256=hashlib.sha256((HERE/'slide_probe.c').read_bytes()).hexdigest(),results=results),indent=2)+'\n')
