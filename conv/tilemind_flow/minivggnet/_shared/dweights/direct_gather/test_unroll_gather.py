#!/usr/bin/env python3
"""Independent maximality and numerical boundary tests of the gather emitter."""
import ctypes as ct
import importlib.util
from pathlib import Path
import subprocess
import tempfile
import unittest
import numpy as np

HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('gather_unroll',HERE/'unroll_gather.py')
g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)

class GeneratorTests(unittest.TestCase):
    def test_maximality_exhaustive(self):
        for rows in range(1,11):
            for strips in range(1,11):
                for m in (1,2,4,8):
                    feasible={(r,s) for r in range(1,rows+1) for s in range(1,strips+1)
                              if (r*s+3)*m<=32}
                    oracle={a for a in feasible if not any(b!=a and b[0]>=a[0] and b[1]>=a[1]
                                                          for b in feasible)}
                    self.assertEqual(set(g.maximal_blocks(rows,strips,m)),oracle)

    def test_boundaries(self):
        # Row tail, strip cleanup, element tail, odd q, multiple reduction tiles.
        for c,h,w,tk,tn,r,s,vlen,m in [(7,3,5,5,3,3,2,512,1),
                                     (3,1,1,5,1,3,1,512,1),
                                     (3,3,3,5,2,2,1,1024,2),
                                     (32,1,1,5,1,5,1,2048,4)]:
            n=tn*2;k=tk*2;D=c*9;Q=h*w
            schedule={'shape':{'N':n,'C':c,'K':k,'H':h,'W':w},'rows':tk,
                      'loops':[('kt','0','1'),('nt','0','1'),
                               ('kk',f'{tk}*kt',f'{tk}*kt+{tk-1}'),
                               ('nn',f'{tn}*nt',f'{tn}*nt+{tn-1}'),
                               ('hh','0',str(h-1)),('ww','0',str(w-1)),
                               ('cc','0',str(c-1)),('rr','0','2'),('ss','0','2')]}
            code=g.Emitter(schedule,vlen,m,r,s,True).source('test_kernel')
            # Legal balanced VL when VLMAX < AVL < 2*VLMAX: the generated
            # single-strip loop must use returned VL, not assume VLMAX.
            capacity=vlen*m//32
            if s==1 and capacity<D<2*capacity:
                code=code.replace(f'vl={capacity};',f'vl={(D+1)//2};',1)
            with tempfile.TemporaryDirectory(prefix='gather_boundary_') as temp:
                source=Path(temp)/'host.c';source.write_text(code);libpath=Path(temp)/'host.so'
                subprocess.run(['cc','-O2','-ffp-contract=off','-shared','-fPIC',str(source),'-o',str(libpath)],check=True)
                lib=ct.CDLL(str(libpath));f=ct.POINTER(ct.c_float);u=ct.POINTER(ct.c_uint32)
                lib.test_kernel.argtypes=[f,f,u,f]
                rng=np.random.default_rng(13)
                xp=rng.integers(-2,3,(n,c,h+2,w+2)).astype(np.float32)
                dy=rng.integers(-3,4,(n,k,h,w)).astype(np.float32)
                offsets=np.empty((Q,D),dtype=np.uint32)
                expected=np.empty((k,c,3,3),dtype=np.float64)
                yy,xx=np.indices((h,w))
                for cc in range(c):
                    for rr in range(3):
                        for ss in range(3):
                            offsets[:,cc*9+rr*3+ss]=4*(cc*(h+2)*(w+2)+(yy+rr)*(w+2)+xx+ss).ravel()
                for rr in range(3):
                    for ss in range(3):
                        expected[:,:,rr,ss]=np.einsum('nkhw,nchw->kc',dy.astype(np.float64),xp[:,:,rr:rr+h,ss:ss+w].astype(np.float64))
                output=np.full(k*D+2,999999,dtype=np.float32);middle=output[1:-1]
                lib.test_kernel(xp.ctypes.data_as(f),dy.ctypes.data_as(f),offsets.ctypes.data_as(u),middle.ctypes.data_as(f))
                np.testing.assert_array_equal(middle.reshape(expected.shape),expected)
                self.assertEqual(output[0],999999);self.assertEqual(output[-1],999999)

if __name__=='__main__':unittest.main()
