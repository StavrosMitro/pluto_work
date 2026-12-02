#!/usr/bin/env python3
"""Build isolated scheduled NCHWc FPGA images; no deployment or board access."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
import resource
from workspace_paths import subprocess

HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
ARA=_ws.resource(Path.home()/'ara')
CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang')
OBJCOPY=_ws.resource(ARA/'install/riscv-llvm/bin/llvm-objcopy')
OBJDUMP=_ws.resource(ARA/'install/riscv-llvm/bin/llvm-objdump')
SYSROOT=_ws.resource(ARA/'install/riscv-llvm/riscv64-unknown-elf')

def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))
def main():
    manifest=json.loads((_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled/manifest.json')).read_text())
    checked=json.loads((_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled/host_validation.json')).read_text())
    assert {128,8192} <= set(checked['vlens'])
    expected_checks={(r['group'],r['kernel'],r['source_sha256'],vl) for r in manifest['kernels'] for vl in checked['vlens']}
    actual_checks={(r['group'],r['kernel'],r['source_sha256'],r['vlen']) for r in checked['kernels'] if r['result']=='PASS' and r['datasets']==2}
    assert actual_checks==expected_checks and len(checked['kernels'])==len(expected_checks)
    identities={(r['group'],r['kernel'],r['source_sha256']) for r in checked['kernels'] if r['result']=='PASS'}
    assert identities=={(r['group'],r['kernel'],r['source_sha256']) for r in manifest['kernels']}
    flags=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','-fuse-ld=lld',f'--sysroot={SYSROOT}',f'-resource-dir={ARA}/install/riscv-llvm-fp16only-rt/resource-dir',f'-L{SYSROOT}/lib/rv64imac/lp64','-fno-vectorize','-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',f'-I{ARA}/apps/common','-O3','-g','-ffast-math','-fno-common','-fno-builtin-printf','-Wall','-Wextra','-Wno-unused-command-line-argument','-DFPGA=1','-ffunction-sections','-fdata-sections','-std=gnu99','-DSEW=32']
    runtime=[_ws.resource(_ws.resource(ARA/'apps/common')/x) for x in ('crt0.S.o.fpga16','printf.c.o.fpga16','string.c.o.fpga16','serial.c.o.fpga16','util.c.o.fpga16')]
    link=['-static','-nostartfiles',str(_ws.resource(SYSROOT/'lib/rv64imac/lp64/libm.a')),'-Wl,--gc-sections','-T'+str(_ws.resource(_workspace_root / 'tools/fpga/link.fpga.ld'))]
    out=_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled/bin');out.mkdir(exist_ok=True)
    images=[]
    for group in sorted(manifest['groups']):
        rows=[r for r in manifest['kernels'] if r['group']==group]
        layer,b=group.rsplit('_B',1);c,p,ref=(32,32,-6895) if layer=='conv1_2' else (64,16,-1477)
        defs=[f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={b}',f'-DREF_CHECKSUM={ref}']
        obj=_ws.resource(_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled/obj')/group);obj.mkdir(parents=True,exist_ok=True)
        def compile_one(source):
            target=_ws.resource(obj/(source.stem+'.o'))
            with _ws.resource(target.with_suffix('.log')).open('w') as f:
                subprocess.run([str(CC),*flags,*defs,'-c',str(source),'-o',str(target)],stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
            return target
        sources=[_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/main.c')]+[_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled/kernels')/group)/(r['kernel']+'.c')) for r in rows]
        for r, source in zip(rows, sources[1:]):
            assert hashlib.sha256(source.read_bytes()).hexdigest()==r['source_sha256']
        with ThreadPoolExecutor(2) as pool:list(pool.map(compile_one,sources))
        for index,offset in enumerate(range(0,len(rows),200)):
            batch=rows[offset:offset+200];name=f'nchwc_{group}_sched{index}'
            table=['#include "'+str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/dse.h'))+'"']+[f'void dse_{r["kernel"]}(void);' for r in batch]
            table+=['const dse_kernel_t dse_kernels[]={']+['{"%s",dse_%s,%d,0,0,%d},'%(r['kernel'],r['kernel'],r['lmul'],r['mode']=='db') for r in batch]+['};',f'const int dse_num_kernels={len(batch)};']
            t=_ws.resource(obj/f'table_{index}.c');t.write_text('\n'.join(table)+'\n');compile_one(t)
            elf=_ws.resource(out/(name+'.elf'));binary=_ws.resource(out/(name+'.fpga.bin'))
            command=[str(CC),*flags,'-o',str(elf),*map(str,runtime),str(_ws.resource(obj/'main.o')),str(_ws.resource(t.with_suffix('.o'))),*[str(_ws.resource(obj/(r['kernel']+'.o'))) for r in batch],*link]
            with (_ws.resource(out/(name+'.link.log'))).open('w') as log:subprocess.run(command,stdout=log,stderr=subprocess.STDOUT,check=True,timeout=120)
            subprocess.run([str(OBJCOPY),'-O','binary',str(elf),str(binary)],check=True)
            disasm=subprocess.check_output([str(OBJDUMP),'--mattr=+v,+d','-d',str(elf)],text=True)
            if re.search(r'\s(fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s',disasm):raise RuntimeError('Unexpected double instruction')
            images.append(dict(name=name,group=group,count=len(batch),kernels=[r['kernel'] for r in batch],md5=hashlib.md5(binary.read_bytes()).hexdigest(),bytes=binary.stat().st_size))
            print('BUILT',name,len(batch),binary.stat().st_size,flush=True)
    (_ws.resource(out/'catalog.json')).write_text(json.dumps(dict(fpga_run=False,datasets=1,main_sha256=hashlib.sha256((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/main.c')).read_bytes()).hexdigest(),images=images),indent=2)+'\n')
    (_ws.resource(out/'md5sums.txt')).write_text(''.join(f'{r["md5"]}  {r["name"]}.fpga.bin\n' for r in images))
    print('BUILD_COMPLETE',len(images),'isolated binaries; NOT deployed',flush=True)

if __name__=='__main__':main()
