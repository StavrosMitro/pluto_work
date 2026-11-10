#!/usr/bin/env python3
"""Assembler/FP32 register-allocation probes for all three paths and all LMULs."""
from concurrent.futures import ThreadPoolExecutor
import hashlib,json,re,subprocess
from pathlib import Path
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run
import harness
ARA=Path.home()/'ara';CC=ARA/'install/riscv-llvm/bin/clang';OBJDUMP=CC.with_name('llvm-objdump')

def main():
    rows=json.loads((ROOT/'input_stationary/pilot_manifest.json').read_text())['kernels'];selected=[]
    for v in ROOTS:
        for m in (1,2,4,8):
            for mode in (('ld','sl') if v=='nchw' else ('ld','db')):
                matches=[r for r in rows if r['variant']==v and r['lmul']==m and r['mode']==mode and r['layer']=='conv2_2']
                if not matches:continue
                selected.append(max(matches,key=lambda r:(r['block'],r['registers_reserved'],r['ufactor'])))
    d=ROOT/'input_stationary/compiler_probes';d.mkdir(exist_ok=True)
    def compile_one(r):
        c,p,_=LAYERS[r['layer']];inc=harness.prepare(r['variant'],r['layer'],r['block']);dest=d/(r['kernel']+'.o')
        cmd=[str(CC),'-march=rv64imafc_zve64f','-mabi=lp64','-mno-implicit-float','-fno-vectorize','-O3','-std=gnu99','-fno-fast-math','-ffp-contract=off','-DSEW=32',f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={r["block"] or 1}','-I'+str(inc),'-c',str(ROOT/r['source']),'-o',str(dest)]
        result=run(cmd,capture_output=True,text=True,timeout=120,preexec_fn=limit);dest.with_suffix('.log').write_text(result.stdout+result.stderr)
        if result.returncode:raise RuntimeError(str(dest.with_suffix('.log')))
        asm=subprocess.check_output([str(OBJDUMP),'--mattr=+v,+d','-d',str(dest)],text=True);dest.with_suffix('.asm').write_text(asm)
        assert not re.search(r'\s(fld|fsd|f[a-z]+\.d)\s',asm)
        return dict(kernel=r['kernel'],variant=r['variant'],lmul=r['lmul'],mode=r['mode'],registers_reserved=r['registers_reserved'],source_sha256=r['source_sha256'],object_sha256=hashlib.sha256(dest.read_bytes()).hexdigest(),scalar_fp_stack_instructions=len(re.findall(r'\s(?:flw|fsw)\s+[^\n]*\(sp\)',asm)),command=cmd)
    with ThreadPoolExecutor(2) as pool:results=list(pool.map(compile_one,selected))
    (ROOT/'input_stationary/compiler_probes.json').write_text(json.dumps(results,indent=2)+'\n')
    print('COMPILER_PROBE_PASS',len(results),flush=True)
if __name__=='__main__':main()
