#!/usr/bin/env python3
"""Full-output scalar checks against independent dense NumPy contractions."""
import ctypes as ct
from pathlib import Path
import subprocess
import tempfile
import numpy as np

HERE=Path(__file__).resolve().parent
class Geometry(ct.Structure):
    _fields_=[(name,ct.c_size_t) for name in
              ('channels','input_h','input_w','output_h','output_w','filter_h',
               'filter_w','stride_h','stride_w','dilation_h','dilation_w')]
class Layout(ct.Structure):
    _fields_=[(name,ct.c_size_t) for name in
              ('positions','features','image_elements','offset_count')]
F=ct.POINTER(ct.c_float)
U=ct.POINTER(ct.c_uint32)

def main():
    with tempfile.TemporaryDirectory(prefix='dw_scalar_') as tmp:
        libpath=Path(tmp)/'scalar.so'
        subprocess.run(['cc','-std=c99','-O2','-Wall','-Wextra','-Werror',
                        '-ffp-contract=off','-shared','-fPIC',str(HERE/'scalar.c'),
                        '-o',str(libpath)],check=True)
        lib=ct.CDLL(str(libpath))
        lib.dw_scalar_layout.argtypes=[ct.POINTER(Geometry),ct.POINTER(Layout)]
        lib.dw_scalar_offsets.argtypes=[ct.POINTER(Geometry),U,ct.c_size_t]
        lib.dw_scalar_indexed.argtypes=[ct.POINTER(Geometry),ct.c_size_t,ct.c_size_t,F,F,U,F]
        lib.dw_scalar_affine.argtypes=[ct.POINTER(Geometry),ct.c_size_t,ct.c_size_t,F,F,F]
        cases=[('conv1_1',32,32,Geometry(3,34,34,32,32,3,3,1,1,1,1)),
               ('conv1_2',32,32,Geometry(32,34,34,32,32,3,3,1,1,1,1)),
               ('conv2_1',32,64,Geometry(32,18,18,16,16,3,3,1,1,1,1)),
               ('conv2_2',32,64,Geometry(64,18,18,16,16,3,3,1,1,1,1)),
               ('stride_dilation',2,3,Geometry(2,9,12,3,4,2,3,2,2,2,2)),
               ('one_by_one',1,2,Geometry(1,2,3,2,3,1,1,1,1,1,1))]
        for name,n,k,g in cases:
            l=Layout(); assert lib.dw_scalar_layout(ct.byref(g),ct.byref(l))==0
            table=np.full(l.offset_count+2,0xdeadbeef,dtype=np.uint32)
            lut=table[1:-1]; ptr=lut.ctypes.data_as(U)
            assert lib.dw_scalar_offsets(ct.byref(g),ptr,l.offset_count-1)==-1
            assert np.all(table==0xdeadbeef)
            assert lib.dw_scalar_offsets(ct.byref(g),ptr,l.offset_count)==0
            assert table[0]==table[-1]==0xdeadbeef
            saved=lut.copy()
            for seed in (0,1):
                rng=np.random.default_rng(91+seed)
                xp=rng.integers(-2,3,(n,g.channels,g.input_h,g.input_w)).astype(np.float32)
                dy=rng.integers(-3,4,(n,k,g.output_h,g.output_w)).astype(np.float32)
                expected=np.empty((k,g.channels,g.filter_h,g.filter_w),dtype=np.float64)
                for r in range(g.filter_h):
                    for s in range(g.filter_w):
                        patch=xp[:,:,r*g.dilation_h:r*g.dilation_h+g.output_h*g.stride_h:g.stride_h,
                                       s*g.dilation_w:s*g.dilation_w+g.output_w*g.stride_w:g.stride_w]
                        expected[:,:,r,s]=np.einsum('nkhw,nchw->kc',dy.astype(np.float64),patch.astype(np.float64))
                for fn in ('dw_scalar_indexed','dw_scalar_affine'):
                    storage=np.full(k*l.features+2,np.float32(999999))
                    out=storage[1:-1]
                    args=[ct.byref(g),n,k,xp.ctypes.data_as(F),dy.ctypes.data_as(F)]
                    if fn.endswith('indexed'):args.append(ptr)
                    assert getattr(lib,fn)(*args,out.ctypes.data_as(F))==0
                    np.testing.assert_array_equal(out.reshape(expected.shape),expected)
                    assert storage[0]==storage[-1]==999999
                np.testing.assert_array_equal(lut,saved)
            print(name,'PASS: indexed + affine, two inputs, full output',flush=True)
        bad=[Geometry(1,2,2,0,2,1,1,1,1,1,1),
             Geometry(1,2,2,2,2,3,3,1,1,1,1),
             Geometry(1,2,2,2,2,1,1,0,1,1,1),
             Geometry(1,65537,65537,1,1,1,1,1,1,1,1)]
        for g in bad:assert lib.dw_scalar_layout(ct.byref(g),ct.byref(Layout()))==-1
        print('Invalid geometry/u32 range rejection PASS')

if __name__=='__main__':main()
