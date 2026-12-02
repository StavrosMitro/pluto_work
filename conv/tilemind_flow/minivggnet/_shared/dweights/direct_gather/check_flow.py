#!/usr/bin/env python3
"""Check indexed input, affine input and actual tiled C against dense oracle."""
import argparse
import ctypes as ct
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import numpy as np

HERE=Path(__file__).resolve().parent

def check(reference,flow):
    contract=json.loads((reference/'contract.json').read_text())
    n,c,k,h,w=[contract[x] for x in ('N','C','K','H','W')]
    sources=[('indexed',reference/'indexed_input.c','dw_indexed_kernel'),
             ('affine',reference/'input.c','dw_affine_kernel'),
             ('tiled',flow/'pluto/out.c','dw_affine_kernel')]
    results=[]
    with tempfile.TemporaryDirectory(prefix='dw_lut_flow_') as tmp:
        for kind,source,entry in sources:
            out=Path(tmp)/(kind+'.so')
            cmd=['cc','-std=c99','-O2','-fno-fast-math','-ffp-contract=off',
                 '-shared','-fPIC','-I'+str(HERE),str(source)]
            if kind=='indexed':cmd += [str(HERE/'scalar.c'),str(HERE/'offsets_rvv.c')]
            subprocess.run([*cmd,'-o',str(out)],check=True,capture_output=True)
            lib=ct.CDLL(str(out))
            xp=np.ctypeslib.as_array((ct.c_float*(n*c*(h+2)*(w+2))).in_dll(lib,'X')).reshape(n,c,h+2,w+2)
            dy=np.ctypeslib.as_array((ct.c_float*(n*k*h*w)).in_dll(lib,'dY')).reshape(n,k,h,w)
            dw=np.ctypeslib.as_array((ct.c_float*(k*c*9)).in_dll(lib,'dW')).reshape(k,c,3,3)
            if kind=='indexed':assert lib.init_offsets()==0
            for seed in (0,1):
                rng=np.random.default_rng(129+seed)
                dense=rng.integers(-2,3,(n,c,h,w)).astype(np.float32)
                xp[:]=np.pad(dense,((0,0),(0,0),(1,1),(1,1)))
                dy[:]=rng.integers(-3,4,dy.shape).astype(np.float32)
                before_x=xp.copy(); before_y=dy.copy()
                expected=np.empty(dw.shape,dtype=np.float64)
                for r in range(3):
                    for s in range(3):
                        expected[:,:,r,s]=np.einsum('nkhw,nchw->kc',
                          dy.astype(np.float64),xp[:,:,r:r+h,s:s+w].astype(np.float64))
                dw.fill(0) # scalar accumulation SCoP contract
                getattr(lib,entry)()
                np.testing.assert_array_equal(dw,expected)
                np.testing.assert_array_equal(xp,before_x)
                np.testing.assert_array_equal(dy,before_y)
            results.append({'kind':kind,'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),
                            'two_datasets_full_output':'PASS','inputs_unchanged':True})
            print(contract['layer'],kind,'PASS',flush=True)
    report={'layer':contract['layer'],'checks':results,'fpga_run':False}
    (flow/'native_checks.json').write_text(json.dumps(report,indent=2)+'\n')

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--reference',type=Path,required=True)
    p.add_argument('--flow',type=Path,required=True)
    a=p.parse_args();check(a.reference.resolve(),a.flow.resolve())

if __name__=='__main__':main()
