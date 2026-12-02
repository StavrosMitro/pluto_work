#!/usr/bin/env python3
"""Assembler/FP32 register-allocation probes for all three paths and all LMULs."""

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

from concurrent.futures import ThreadPoolExecutor
import hashlib, json, re; from workspace_paths import subprocess
from pathlib import Path
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run
import harness
ARA=_ws.resource(Path.home()/'ara');CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang');OBJDUMP=_ws.resource(CC.with_name('llvm-objdump'))

def main():
    rows=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/pilot_manifest.json')).read_text())['kernels'];selected=[]
    for v in ROOTS:
        for m in (1,2,4,8):
            for mode in (('ld','sl') if v=='nchw' else ('ld','db')):
                matches=[r for r in rows if r['variant']==v and r['lmul']==m and r['mode']==mode and r['layer']=='conv2_2']
                if not matches:continue
                selected.append(max(matches,key=lambda r:(r['block'],r['registers_reserved'],r['ufactor'])))
    d=_ws.resource(_workspace_root / 'experiments/input_stationary/compiler_probes');d.mkdir(exist_ok=True)
    def compile_one(r):
        c,p,_=LAYERS[r['layer']];inc=harness.prepare(r['variant'],r['layer'],r['block']);dest=_ws.resource(d/(r['kernel']+'.o'))
        cmd=[str(CC),'-march=rv64imafc_zve64f','-mabi=lp64','-mno-implicit-float','-fno-vectorize','-O3','-std=gnu99','-fno-fast-math','-ffp-contract=off','-DSEW=32',f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={r["block"] or 1}','-I'+str(inc),'-c',str(_ws.resource(ROOT/r['source'])),'-o',str(dest)]
        result=run(cmd,capture_output=True,text=True,timeout=120,preexec_fn=limit);_ws.resource(dest.with_suffix('.log')).write_text(result.stdout+result.stderr)
        if result.returncode:raise RuntimeError(str(_ws.resource(dest.with_suffix('.log'))))
        asm=subprocess.check_output([str(OBJDUMP),'--mattr=+v,+d','-d',str(dest)],text=True);_ws.resource(dest.with_suffix('.asm')).write_text(asm)
        assert not re.search(r'\s(fld|fsd|f[a-z]+\.d)\s',asm)
        return dict(kernel=r['kernel'],variant=r['variant'],lmul=r['lmul'],mode=r['mode'],registers_reserved=r['registers_reserved'],source_sha256=r['source_sha256'],object_sha256=hashlib.sha256(dest.read_bytes()).hexdigest(),scalar_fp_stack_instructions=len(re.findall(r'\s(?:flw|fsw)\s+[^\n]*\(sp\)',asm)),command=cmd)
    with ThreadPoolExecutor(2) as pool:results=list(pool.map(compile_one,selected))
    (_ws.resource(_workspace_root / 'experiments/input_stationary/compiler_probes.json')).write_text(json.dumps(results,indent=2)+'\n')
    print('COMPILER_PROBE_PASS',len(results),flush=True)
if __name__=='__main__':main()
