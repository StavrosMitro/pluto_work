#!/usr/bin/env python3
"""Validate transferred conv2_2 Flat/NCHW kernels on two datasets/VLENs."""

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

from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import re
from workspace_paths import subprocess
import sys

HERE=_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'tools/fpga')))
from check_stream_host import scalarize,memory_limit

def main():
    report=[]
    datasets=int(os.environ.get("CONV_CHECK_DATASETS","2"))
    assert datasets in (1,2)
    for family in ('flat','nchw'):
        source=_ws.resource(HERE/family);out=_ws.resource(source/'checks');out.mkdir(exist_ok=True)
        manifest=json.load(open(_ws.resource(source/'manifest.json')))
        (_ws.resource(out/'host_vlen.h')).write_text('extern unsigned long host_vlen;\n')
        text=(_ws.resource(source/'main.c')).read_text()
        text=re.sub(r'asm volatile\("fence; csrr %0, cycle" : "=r"\(c\)(?: :: "memory")?\);','c=0;',text)
        text=re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(v(\d)\)\);',lambda m:f'v{m[2]}=HOST_VLEN/32*{m[1]};',text)
        text=re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(vlmax\[(\d)\]\)\);',lambda m:f'vlmax[{m[2]}]=HOST_VLEN/32*{m[1]};',text)
        if 'asm volatile' in text:raise RuntimeError('Untranslated main assembly')
        text='#include <stdlib.h>\nunsigned long host_vlen;\n'+text
        marker='int main(void)\n{';assert text.count(marker)==1
        text=text.replace(marker,marker+'\n    host_vlen=strtoul(getenv("CONV_HOST_VLEN"),0,10);')
        (_ws.resource(out/'main.c')).write_text(text)
        paths=[_ws.resource(out/'main.c')]
        for table in ('kernels.c','kernels_pluto.c'):
            p=_ws.resource(out/table);p.write_text((_ws.resource(source/table)).read_text());paths.append(p)
        for entry in manifest['kernels']:
            p=_ws.resource(_ws.resource(source/'kernels')/(entry['name']+'.c'))
            assert hashlib.sha256(p.read_bytes()).hexdigest()==entry['source_sha256']
            target=_ws.resource(out/p.name);target.write_text(scalarize(p.read_text()));paths.append(target)
        flags=[f'-DNUM_DATA={datasets}','-O0','-fno-fast-math','-ffp-contract=off','-std=gnu99','-DARA_LINUX=1','-DSEW=32','-DHOST_VLEN=host_vlen','-I',str(source),'-include',str(_ws.resource(out/'host_vlen.h'))]
        def compile_one(path):
            with _ws.resource(path.with_suffix('.log')).open('w') as log:
                subprocess.run(['gcc',*flags,'-c',str(path),'-o',str(_ws.resource(path.with_suffix('.o')))],stdout=log,stderr=subprocess.STDOUT,check=True,preexec_fn=memory_limit,timeout=120)
        with ThreadPoolExecutor(2) as pool:list(pool.map(compile_one,paths))
        exe=_ws.resource(out/'check')
        subprocess.run(['gcc','-o',str(exe),*[str(_ws.resource(p.with_suffix('.o'))) for p in paths]],check=True,preexec_fn=memory_limit,timeout=120)
        for vlen in ((8192,) if datasets == 1 else (128,8192)):
            r=subprocess.run([str(exe)],capture_output=True,text=True,preexec_fn=memory_limit,timeout=180,env=dict(os.environ,CONV_HOST_VLEN=str(vlen)))
            (_ws.resource(out/f'result_v{vlen}.log')).write_text(r.stdout+r.stderr)
            summary=re.search(r'== (\d+) kernels, (\d+) PASS, (\d+) FAIL(?:, (\d+) SKIP)?, reference (ok|WRONG) ==',r.stdout)
            if r.returncode or not summary or tuple(summary.group(i) for i in (1,2,3))!=('100','100','0') or summary[5]!='ok':raise RuntimeError('Host check failed: '+str(out))
            report.append(dict(family=family,vlen=vlen,passed=100,datasets=datasets,manifest_sha256=hashlib.sha256((_ws.resource(source/'manifest.json')).read_bytes()).hexdigest()))
            print('HOST_PASS',family,vlen,f'100 kernels, {datasets} datasets',flush=True)
    (_ws.resource(HERE/('host_validation_one_dataset.json' if datasets == 1 else 'host_validation.json'))).write_text(json.dumps(dict(fpga_measurement=False,checks=report),indent=2)+'\n')

if __name__=='__main__':main()
