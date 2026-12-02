#!/usr/bin/env python3
"""Check the scalar C derivative against finite differences of a double oracle."""
import ctypes
import json
import math
from pathlib import Path
import subprocess
import tempfile
HERE=Path(__file__).resolve().parent
N,C=3,7
x=[((i*17)%31-15)/8 for i in range(N*C)]
labels=[0,3,6]
def oracle(z):
 loss=0.0
 for n in range(N):
  a=z[n*C:(n+1)*C];m=max(a)
  loss+=math.log(sum(math.exp(v-m) for v in a))+(m-a[labels[n]])
 return loss/N
with tempfile.TemporaryDirectory() as temp:
 lib=Path(temp)/'reference.so'
 subprocess.run(['gcc','-shared','-fPIC','-O2','-fno-fast-math','-ffp-contract=off',str(HERE/'reference.c'),'-lm','-o',str(lib)],check=True)
 fn=ctypes.CDLL(str(lib)).cross_entropy_loss
 F=ctypes.c_float;P=ctypes.POINTER(F)
 fn.argtypes=[P,P,P,ctypes.POINTER(ctypes.c_int),ctypes.c_int,ctypes.c_int];fn.restype=F
 grad=(F*(N*C))();prob=(F*(N*C))();inputs=(F*(N*C))(*x);lab=(ctypes.c_int*N)(*labels)
 loss=fn(grad,prob,inputs,lab,C,N)
 assert abs(loss-oracle(x))<2e-6
 errors=[]
 for k in range(N*C):
  h=1e-4;plus=x.copy();minus=x.copy();plus[k]+=h;minus[k]-=h
  numerical=(oracle(plus)-oracle(minus))/(2*h)
  errors.append(abs(grad[k]-numerical))
 assert max(errors)<1e-7,max(errors)
 result=dict(status='PASS',coordinates=N*C,max_gradient_error=max(errors),loss_error=abs(loss-oracle(x)))
 out=HERE.parents[2]/'results/tilemind_flow/operators/softmax_ce_20261117/GRADIENT.json'
 out.write_text(json.dumps(result,indent=2)+'\n');print(result)
