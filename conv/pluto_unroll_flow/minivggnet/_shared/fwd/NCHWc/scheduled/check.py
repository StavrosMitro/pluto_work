#!/usr/bin/env python3
"""Check every scheduled RVV kernel against both integer-reference datasets.

Scalar RVV model only: these outputs are never FPGA cycle measurements.
Two compiler workers at most, 2 GiB each. All LMULs checked, including those
that benchmark VL policy would skip. Checks live outside fpga/results/.
"""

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

import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import os
from workspace_paths import subprocess
import sys

HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'tools/fpga')))
from check_stream_host import scalarize,memory_limit


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--vlens',type=int,nargs='+',default=[128,8192],choices=(128,256,512,1024,2048,4096,8192))
    ap.add_argument('--group',action='append')
    args=ap.parse_args()
    manifest=json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/manifest.json')).read_text())
    checked=[]
    for group in sorted(manifest['groups']):
        if args.group and group not in args.group:continue
        rows=[r for r in manifest['kernels'] if r['group']==group]
        layer,bs=group.rsplit('_B',1)
        c,p,ref=(32,32,-6895) if layer=='conv1_2' else (64,16,-1477)
        d=_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/checks')/group);d.mkdir(parents=True,exist_ok=True)
        (_ws.resource(d/'host_vlen.h')).write_text('extern unsigned long host_vlen;\n')
        main_c=(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/main.c')).read_text()
        main_c=main_c.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");','c=0;')
        main_c=main_c.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c));','c=0;')
        main_c=re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(v(\d)\)\);',lambda m:f'v{m[2]}=HOST_VLEN/32*{m[1]};',main_c)
        main_c=main_c.replace('skipped[i] = !lmul_adds_vl(dse_kernels[i].lmul, vlmax1);','skipped[i] = 0;')
        if 'asm volatile' in main_c:raise ValueError('Untranslated assembly in native main')
        main_c = '#include <stdlib.h>\nunsigned long host_vlen;\n' + main_c
        entry = 'int main(void)\n{'
        assert main_c.count(entry) == 1
        main_c = main_c.replace(entry, entry+'\n    host_vlen = strtoul(getenv("CONV_HOST_VLEN"), 0, 10);')
        (_ws.resource(d/'main.c')).write_text(main_c)
        flags=['-O1','-fno-fast-math','-ffp-contract=off','-std=gnu99','-DARA_LINUX=1','-DSEW=32','-DHOST_VLEN=host_vlen','-include',str(_ws.resource(d/'host_vlen.h')),f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={bs}',f'-DREF_CHECKSUM={ref}','-I',str(HERE.parent)]
        (_ws.resource(d/'compiler_flags.json')).write_text(json.dumps(flags,indent=2)+'\n')
        def compile_one(path):
            with _ws.resource(path.with_suffix('.build.log')).open('w') as f:
                subprocess.run(['gcc',*flags,'-c',str(path),'-o',str(_ws.resource(path.with_suffix('.o')))],stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=memory_limit,timeout=120)
            return _ws.resource(path.with_suffix('.o'))
        paths=[_ws.resource(d/'main.c')]
        for r in rows:
            src=_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/kernels')/group)/(r['kernel']+'.c'))
            assert hashlib.sha256(src.read_bytes()).hexdigest()==r['source_sha256']
            text=re.sub(r'asm volatile\("vmv\.v\.v v(\d+), v(\d+)"\);',
                        lambda m:f'for (size_t host_j=0;host_j<vl;++host_j) host_v[{m[1]}][host_j]=host_v[{m[2]}][host_j];',src.read_text())
            target=_ws.resource(d/src.name);target.write_text(scalarize(text));paths.append(target)
        with ThreadPoolExecutor(2) as pool:list(pool.map(compile_one,paths))
        for offset in range(0,len(rows),64):
            batch=rows[offset:offset+64]
            table=['#include "dse.h"']+[f'void dse_{r["kernel"]}(void);' for r in batch]
            table+=['const dse_kernel_t dse_kernels[]={']+['{"%s",dse_%s,%d,0,0,%d},'%(r['kernel'],r['kernel'],r['lmul'],r['mode']=='db') for r in batch]+['};',f'const int dse_num_kernels={len(batch)};']
            t=_ws.resource(d/f'table_{offset:04}.c');t.write_text('\n'.join(table)+'\n');compile_one(t)
            exe=_ws.resource(d/f'check_{offset:04}')
            subprocess.run(['gcc','-o',str(exe),str(_ws.resource((_ws.resource(d/'main.c')).with_suffix('.o'))),str(_ws.resource(t.with_suffix('.o'))),*[str(_ws.resource(d/(r['kernel']+'.o'))) for r in batch]],check=True,preexec_fn=memory_limit,timeout=120)
            for vlen in args.vlens:
                run=subprocess.run([str(exe)],capture_output=True,text=True,preexec_fn=memory_limit,timeout=180,env=dict(os.environ,CONV_HOST_VLEN=str(vlen)))
                log=_ws.resource(d/f'result_{offset:04}_v{vlen}.log');log.write_text(run.stdout+run.stderr)
                end=re.search(r'== (\d+) kernels, (\d+) PASS, (\d+) FAIL(?:, (\d+) SKIP)?, reference (ok|WRONG) ==',run.stdout)
                if run.returncode or not end or int(end[2])!=len(batch) or int(end[3]) or int(end[4] or 0) or end[5]!='ok':
                    raise RuntimeError('Native correctness failed: '+str(log))
                checked.extend(dict(kernel=r['kernel'],group=group,vlen=vlen,source_sha256=r['source_sha256'],result='PASS',datasets=2,log=str(_ws.relative(log, HERE))) for r in batch)
                print('HOST_PASS',group,offset,len(batch),'VLEN',vlen,flush=True)
    report=dict(fpga_measurement=False,all_lmul=True,vlens=args.vlens,kernels=checked)
    (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled/host_validation.json')).write_text(json.dumps(report,indent=2)+'\n')
    print('HOST_ALL_PASS',len(checked),'kernel/VLEN checks, two datasets; NOT hardware timing',flush=True)

if __name__=='__main__':main()
