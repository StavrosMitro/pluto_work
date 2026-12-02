#!/usr/bin/env python3
"""Fresh FP32 training BN: actual Pluto schedules and native bitwise checks."""
import ctypes as ct
import hashlib
import json
from pathlib import Path
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
DEST = ROOT / 'operators/tilemind_flow/minivggnet'


def cell(name, sub):
    """Training BN shape (bn1_bn2, bn3_bn4) -> operators/tilemind_flow/minivggnet/<name>/fwd/NCHW/<scalar|pluto|generated>."""
    return DEST / name / 'fwd' / 'NCHW' / sub
PLUTO = Path.home() / 'pluto/polycc'


def source(C, S, exported=False):
    count = 32*C*S
    scratch = ', float sum[restrict %d], float sq[restrict %d], float inv[restrict %d]' % (C,C,C) if exported else ''
    avg = 'sum[c]' if exported else 'avg'
    var = 'sq[c]' if exported else 'var'
    std = 'inv[cc]' if exported else 'inv_std'
    return f'''#include <math.h>
#include <stddef.h>
/* NCHW, batch32, FP32 accumulation; supplied two-pass variance algorithm.
 * EPSILON preserves the original unsuffixed 0.00001 constant. */
void kernel(const float input[restrict {count}], float output[restrict {count}],
            float x_norm[restrict {count}], const float gamma[restrict {C}],
            const float beta[restrict {C}], float mean[restrict {C}],
            float variance[restrict {C}], float running_mean[restrict {C}],
            float running_var[restrict {C}]{scratch}) {{
#pragma scop
    for (int c = 0; c < {C}; c++) {{
        const float factor = 1.0f / (32 * {S});
        {'' if exported else 'float '}{avg} = 0.0f;
        for (int p = 0; p < 32; p++) {{
            for (int i = 0; i < {S}; i++) {{
                {avg} += input[(p * {C} + c) * {S} + i];
            }}
        }}
        {avg} *= factor;
        {'' if exported else 'float '}{var} = 0.0f;
        for (int p = 0; p < 32; p++) {{
            for (int i = 0; i < {S}; i++) {{
                float diff = input[(p * {C} + c) * {S} + i] - {avg};
                {var} += diff * diff;
            }}
        }}
        mean[c] = {avg};
        variance[c] = {var} * factor;
    }}
    for (int c = 0; c < {C}; c++) {{
        running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
        running_var[c] = (1.0f - 0.1f) * running_var[c]
                       + 0.1f * (variance[c] * ((float)(32 * {S}) / ((float)(32 * {S}) - 1.0f)));
    }}
    for (int n = 0; n < 32; n++) {{
        for (int cc = 0; cc < {C}; cc++) {{
            {'' if exported else 'const float '}{std} = 1.0f / sqrtf(variance[cc] + 0.00001);
            for (int s = 0; s < {S}; s++) {{
                x_norm[(n * {C} + cc) * {S} + s] =
                    (input[(n * {C} + cc) * {S} + s] - mean[cc]) * {std};
                output[(n * {C} + cc) * {S} + s] =
                    gamma[cc] * x_norm[(n * {C} + cc) * {S} + s] + beta[cc];
            }}
        }}
    }}
#pragma endscop
}}
'''


def check(ref, candidate, C, S, exported):
    import numpy as np
    libs=[]
    for path in (ref, candidate):
        libpath=path.with_suffix('.so')
        compile_path=path
        if '/* GLOBAL_ARRAY_PROBE */' in path.read_text():
            names=['input','output','x_norm','gamma','beta','mean','variance','running_mean','running_var','sum','sq','inv']
            if 'bn_gamma' in path.read_text():names[3]='bn_gamma'
            wrapper='#include <string.h>\n'+path.read_text().replace('void kernel(void)', 'void generated(void)')
            wrapper+='\nvoid kernel('+','.join(f'float *a{i}' for i in range(12))+') {\n'
            wrapper+=''.join(f'memcpy({name},a{i},sizeof({name}));\n' for i,name in enumerate(names))
            wrapper+='generated();\n'
            wrapper+=''.join(f'memcpy(a{i},{name},sizeof({name}));\n' for i,name in enumerate(names))+'}\n'
            compile_path=path.with_suffix('.validation.c');compile_path.write_text(wrapper)
        subprocess.run(['gcc','-shared','-fPIC','-O2','-ffp-contract=off',
                        '-fno-tree-vectorize','-Wno-unknown-pragmas',str(compile_path),'-lm','-o',str(libpath)],check=True)
        lib=ct.CDLL(str(libpath)); lib.kernel.argtypes=[ct.c_void_p]*(12 if exported and path==candidate else 9)
        libs.append(lib)
    rng=np.random.default_rng(20261118)
    results=[]
    for dataset in range(5):
        size=32*C*S
        x=(rng.standard_normal(size)*[1,0,0.001,100,1][dataset]).astype(np.float32)
        if dataset==4:x=(np.arange(size,dtype=np.int32)%17-8).astype(np.float32)*0.25+64
        gamma=rng.uniform(-2,2,C).astype(np.float32);beta=rng.uniform(-1,1,C).astype(np.float32)
        rm=rng.standard_normal(C).astype(np.float32);rv=rng.uniform(.1,2,C).astype(np.float32)
        outputs=[]
        for j,lib in enumerate(libs):
            args=[x.copy(),np.full(size,-77,dtype=np.float32),np.full(size,-77,dtype=np.float32),
                  gamma.copy(),beta.copy(),np.full(C,-77,dtype=np.float32),
                  np.full(C,-77,dtype=np.float32),rm.copy(),rv.copy()]
            if exported and j==1:args += [np.full(C,-77,dtype=np.float32) for _ in range(3)]
            lib.kernel(*(a.ctypes.data for a in args))
            outputs.append(args)
        mismatches={name:int(np.count_nonzero(outputs[0][i].view(np.uint32)!=outputs[1][i].view(np.uint32)))
                    for i,name in [(1,'output'),(2,'x_norm'),(5,'mean'),(6,'variance'),(7,'running_mean'),(8,'running_var')]}
        results.append(dict(dataset=dataset,mismatches=mismatches,passed=not any(mismatches.values())))
    return dict(passed=all(r['passed'] for r in results),datasets=results)


def main():
    rows=[]
    for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
        public=cell(name,'scalar');public.mkdir(parents=True,exist_ok=True)
        ref=public/'scalar.c';ref.write_text(source(C,S))
        for form in ('literal','exported_scratch','affine_scratch','explicit_dependencies'):
            folder=HERE/name/form;folder.mkdir(parents=True,exist_ok=True)
            input_path=folder/'input.c'
            text=source(C,S,form!='literal')
            if form in ('affine_scratch','explicit_dependencies'):
                text=text.replace(f'        const float factor = 1.0f / (32 * {S});\n','')
                text=text.replace('factor',f'(1.0f / (32 * {S}))')
                expr=f'(input[(p * {C} + c) * {S} + i] - sum[c])'
                text=text.replace(f'                float diff = input[(p * {C} + c) * {S} + i] - sum[c];\n','')
                text=text.replace('diff * diff',f'{expr} * {expr}')
            if form=='explicit_dependencies':
                text=text.replace(f'        sum[c] *= (1.0f / (32 * {S}));',
                                  f'        mean[c] = sum[c] * (1.0f / (32 * {S}));')
                text=text.replace(' - sum[c]', ' - mean[c]')
                text=text.replace('        mean[c] = sum[c];\n','')
                text=text.replace('sum[c] +=', 'sum[c] = sum[c] +')
                text=text.replace('sq[c] +=', 'sq[c] = sq[c] +')
            input_path.write_text(text)
            flags=['--pet','--maxfuse','--intratileopt','--prevector','--nounrolljam','--noparallel','--debug']
            cmd=[str(PLUTO),'input.c',*flags,'-o','out.c']
            (folder/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
            try:
                with (folder/'pluto.log').open('w') as out:
                    proc=subprocess.run(cmd,cwd=folder,stdout=out,stderr=subprocess.STDOUT,timeout=60)
                row=dict(shape=name,form=form,returncode=proc.returncode,flags=flags)
                if proc.returncode==0:
                    row['input_check']=check(ref,input_path,C,S,form!='literal')
                    row['check']=check(ref,folder/'out.c',C,S,form!='literal')
                    row['output_sha256']=hashlib.sha256((folder/'out.c').read_bytes()).hexdigest()
            except (subprocess.TimeoutExpired,subprocess.CalledProcessError) as err:
                row=dict(shape=name,form=form,error=str(err))
            rows.append(row)
            (HERE/'RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n')
            print(name,form,json.dumps(row),flush=True)


if __name__=='__main__':main()
