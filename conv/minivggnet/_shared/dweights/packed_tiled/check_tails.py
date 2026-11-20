#!/usr/bin/env python3
"""Address/UB sanitizers on tiny panels exercising both padding paths."""
import json,os,subprocess,tempfile
from pathlib import Path
HERE=Path(__file__).resolve().parent
code='''#include <stddef.h>
static void dw_gemm_32(float *o,const float *a,const float *b,unsigned long m,unsigned long l,unsigned long d) {
 for(unsigned long k=0;k<m;k++)for(unsigned long j=0;j<d;j++) {float sum=0;for(unsigned long i=0;i<l;i++)sum+=a[k*l+i]*b[i*d+j];o[k*d+j]=sum;}
}
#define TK 1
#define TL 1
#define TD 3
'''+(HERE/'panel_kernel.h').read_text()
with tempfile.TemporaryDirectory(prefix='packed_tail_') as d:
 src=Path(d)/'kernel.c';src.write_text(code);exe=Path(d)/'test'
 flags=['-DC=1','-DK=5','-DH=2','-DW=3','-DDW_HOST=1','-DNO_PLUTO=1','-DENTRY=synthetic_packed']
 subprocess.run(['gcc','-O1','-fno-fast-math','-ffp-contract=off','-fsanitize=address,undefined','-fno-pie','-no-pie',*flags,src,HERE/'check_native.c','-o',exe],check=True)
 env=dict(os.environ,ASAN_OPTIONS='detect_leaks=0',UBSAN_OPTIONS='halt_on_error=1')
 output=subprocess.check_output([exe],text=True,env=env);assert output.count('PASS data=')==2
 (HERE/'tail_validation.json').write_text(json.dumps({'result':'PASS','sanitizers':['address','undefined'],'leak_check_disabled':'LeakSanitizer unsupported under sandbox ptrace; address/UB checks enabled','shape':{'N':32,'C':1,'K':5,'H':2,'W':3},'tiles':{'k':1,'l':1,'d':3},'coverage':['row padding to16','odd reduction padding to2','feature slices','partial spatial rows','batch boundaries'],'log':output},indent=2)+'\n')
 print(output)
