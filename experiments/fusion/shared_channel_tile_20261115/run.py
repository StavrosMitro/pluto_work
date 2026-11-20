#!/usr/bin/env python3
"""Shared diagnostic TK=16 in NHWC convolution/ReLU and training BN."""
from pathlib import Path
import argparse
import importlib.util
import json
import subprocess

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('staged', HERE.parent/'flat_staged_bn_20261115/run.py')
staged = importlib.util.module_from_spec(spec)
spec.loader.exec_module(staged)
COMMON = ['--pet', '--lastwriter', '--noparallel', '--nounrolljam', '--debug']


def invoke(d, flags):
    cmd=[str(Path.home()/'pluto/polycc'),'input.c',*flags,'-o','out.c']
    (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
    (d/'out.c').unlink(missing_ok=True)
    with (d/'pluto.log').open('w') as log:
        r=subprocess.run(['/usr/bin/time','-v','-o','resources.log','prlimit',
                          '--as=1073741824','--cpu=180','--core=0','--',*cmd],
                         cwd=d,stdout=log,stderr=subprocess.STDOUT,timeout=210)
    if r.returncode:
        (d/'FAILURE.json').write_text(json.dumps(dict(exit_code=r.returncode,
            cpu_limit_seconds=180,address_space_limit_bytes=1073741824),indent=2)+'\n')
        raise RuntimeError('Pluto failed: '+str(d))
    (d/'FAILURE.json').unlink(missing_ok=True)
    audit=staged.audit((d/'out.c').read_text())
    audit.update(source_sha256=staged.sha(d/'out.c'),numeric_validation='pending')
    (d/'AUDIT.json').write_text(json.dumps(audit,indent=2)+'\n')
    print(d.name,'pragmas',audit['vector_pragmas'],'MAC',audit['mac_vector_loops'],
          'ReLU',audit['relu_vector_loops'],flush=True)


def blocked(body):
    return 'for(int kb=0;kb<2;kb++) {\n'+body+'\n}\n'


def prepare():
    # Separate kb loops per phase: no common outer kb encompassing BN is
    # supplied by us. Pluto must discover any fusion between these loops.
    channel = 'for(int k=16*kb;k<16*kb+16;k++)'
    spatial = 'for(int n=0;n<32;n++) for(int y=0;y<32;y++) for(int x=0;x<32;x++)'
    conv = spatial+' {\n'+channel+' O[n][y][x][k]=bias[k];\n'
    conv += 'for(int r=0;r<3;r++) for(int s=0;s<3;s++) for(int c=0;c<32;c++)\n'
    conv += channel+' O[n][y][x][k]+=I[n][y+r][x+s][c]*W[r][s][c][k];\n'
    conv += channel+' R[n][y][x][k]=O[n][y][x][k]>0.0f?O[n][y][x][k]:0.0f;\n}\n'
    # Preserve the same arithmetic, n/y/x reduction order and intermediates
    # as the previously validated natural-NHWC BN input.
    phases = [channel+' bn_sum[k]=0.0f;', conv,
              spatial+' '+channel+' bn_sum[k]+=R[n][y][x][k];',
              channel+' bn_mean[k]=bn_sum[k]*(1.0f/32768);',
              channel+' bn_sqsum[k]=0.0f;',
              spatial+' '+channel+' bn_sqsum[k]+=(R[n][y][x][k]-bn_mean[k])*(R[n][y][x][k]-bn_mean[k]);',
              channel+' bn_var[k]=bn_sqsum[k]*(1.0f/32768);',
              channel+' {\n'
              'bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];\n'
              'bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)32768/((float)32768-1.0f)));\n}',
              'for(int n=0;n<32;n++) '+channel+' bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);',
              spatial+' '+channel+' {\n'
              'Xnorm[n][y][x][k]=(R[n][y][x][k]-bn_mean[k])*bn_invstd[n][k];\n'
              'Y[n][y][x][k]=bn_gamma[k]*Xnorm[n][y][x][k]+bn_beta[k];\n}']
    header = '''#include <math.h>
float I[32][34][34][32],W[3][3][32][32],bias[32],O[32][32][32][32],R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
#pragma scop
'''
    code = header+''.join(blocked(p) for p in phases)+'#pragma endscop\n}\n'
    d=HERE/'fusion';d.mkdir(parents=True,exist_ok=True)
    (d/'input.c').write_text(code)
    (d/'provenance.json').write_text(json.dumps(dict(
        TK=16,K=32,batch=32,layout='NHWC',layer='conv1_2',
        tile_selection='manual diagnostic, no TileMind',
        input_schedule='separate kb loops per phase; k innermost within each phase',
        no_shared_outer_kb_supplied=True, no_cache_footprint_claim=True,
        input_sha256=staged.sha(d/'input.c')),indent=2)+'\n')


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('stage',choices=['fusion','vector_notile','vector_envelope'])
    a=p.parse_args()
    if a.stage=='fusion':
        prepare();d=HERE/'fusion'
        flags=COMMON+['--maxfuse','--notile','--nointratileopt','--prevector']
    else:
        d=HERE/a.stage;d.mkdir(parents=True,exist_ok=True)
        src=HERE/'fusion/out.c'
        (d/'input.c').write_text(staged.wrap(src,'forward_relu_bn'))
        flags=COMMON+['--identity','--intratileopt','--prevector']
        if a.stage=='vector_notile':
            flags+=['--notile']
        else:
            flags+=['--tile','--nodiamond-tile']
            (d/'tile.sizes').write_text('1048576\n'*64)
        (d/'provenance.json').write_text(json.dumps(dict(
            incoming_source=str(src.relative_to(ROOT)), incoming_sha256=staged.sha(src),
            preparation='alpha-rename actual fusion output and wrap in SCoP',
            envelope=a.stage=='vector_envelope'),indent=2)+'\n')
    invoke(d,flags)


if __name__=='__main__':main()
