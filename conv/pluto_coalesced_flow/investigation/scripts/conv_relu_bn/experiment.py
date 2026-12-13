from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import resource
import subprocess
import sys
import traceback

DIR=Path(__file__).parent
PREV=Path('/tmp/pluto-flow-joined.ZWbK2JAG')
sys.path.insert(0,str(PREV))
import verify

COMMON='''#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[512][16][64], R[8192][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

'''

CONV_REFERENCE='''    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w)
                for (int k = 0; k < 64; ++k) {
                    int p = 16*n + h;
                    O[p][w][k] = bias[k];
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int c = 0; c < 64; ++c)
                                O[p][w][k] += I[n][h+r][w+s][c] * W[r][s][c][k];
                }

    for (int j = 0; j < 8192; ++j)
        for (int k = 0; k < 64; ++k)
            R[j][k] = O[j/16][j%16][k] > 0.0f ? O[j/16][j%16][k] : 0.0f;

'''

MEAN_REFERENCE='''    for (int k = 0; k < 64; ++k) {
        sum[k] = 0.0f;
        for (int j = 0; j < 8192; ++j)
            sum[k] += R[j][k];
        mean[k] = sum[k] * (1.0f / 8192);
    }

'''

MEAN_COMMIT='''    for (int k = 0; k < 64; ++k)
        for (int j = 0; j < 8192; ++j) {
            if (j == 0)
                sum[k] = 0.0f;
            sum[k] += R[j][k];
            if (j == 8191)
                mean[k] = sum[k] * (1.0f / 8192);
        }

'''

VARIANCE_COMMIT='''    for (int k = 0; k < 64; ++k)
        for (int j = 0; j < 8192; ++j) {
            if (j == 0)
                sq[k] = 0.0f;
            sq[k] += (R[j][k] - mean[k]) * (R[j][k] - mean[k]);
            if (j == 8191) {
                variance[k] = sq[k] * (1.0f / 8192);
                running_mean[k] = (1.0f - 0.1f) * running_mean[k] + 0.1f * mean[k];
                running_var[k] = (1.0f - 0.1f) * running_var[k] +
                                 0.1f * (variance[k] * ((float)8192 / (8192 - 1)));
                inv[k] = 1.0f / sqrtf(variance[k] + 1.0e-5f);
            }
        }

'''

NORMALIZE='''    for (int j = 0; j < 8192; ++j)
        for (int k = 0; k < 64; ++k) {
            XN[j][k] = (R[j][k] - mean[k]) * inv[k];
            Y[j][k] = bn_gamma[k] * XN[j][k] + bn_beta[k];
        }
'''

RELU='R[16*p + w][k] = O[p][w][k] > 0.0f ? O[p][w][k] : 0.0f;'
SUM='sum[k] += R[16*p + w][k];'
CONV_JOIN='''    for (int p = 0; p < 512; ++p)
        for (int w = 0; w < 16; ++w)
            for (int k = 0; k < 64; ++k) {
                O[p][w][k] = bias[k];
                for (int q = 0; q < 576; ++q) {
                    O[p][w][k] += I[p/16][p%16 + q/192][w + (q/64)%3][q%64]
                                * W[q/192][(q/64)%3][q%64][k];
                    if (q == 575) {
                        RELU_AND_OPTIONAL_STATS
                    }
                }
            }

'''

INIT_SUM='''    for (int k = 0; k < 64; ++k)
        sum[k] = 0.0f;

'''
STORE_MEAN='''    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

'''

def source(variant):
    begin=COMMON+'void forward_block(void)\n{\n'
    end='#pragma endscop\n}\n'
    if variant=='reference':
        return begin+CONV_REFERENCE+MEAN_REFERENCE+VARIANCE_COMMIT+NORMALIZE+'}\n'
    if variant.startswith('separate'):
        conv=CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU)
        return begin+'#pragma scop\n'+conv+MEAN_COMMIT+VARIANCE_COMMIT+NORMALIZE+end
    if variant.startswith('epilogue_mean'):
        lines=[RELU,
               'if (p == 0 && w == 0)',
               '    sum[k] = 0.0f;',
               SUM,
               'if (p == 511 && w == 15)',
               '    mean[k] = sum[k] * (1.0f / 8192);']
        return begin+'#pragma scop\n'+CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS','\n                        '.join(lines))+VARIANCE_COMMIT+NORMALIZE+end
    if variant.startswith('epilogue_sum'):
        return begin+'#pragma scop\n'+INIT_SUM+CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU+'\n                        '+SUM)+STORE_MEAN+VARIANCE_COMMIT+NORMALIZE+end
    if variant.startswith('shaped_'):
        def scop(body):
            return '    {\n#pragma scop\n'+body+'#pragma endscop\n    }\n'
        def shape_stats(body):
            return (body.replace('for (int j = 0; j < 8192; ++j)',
                         'for (int p = 0; p < 512; ++p)\n            for (int w = 0; w < 16; ++w)')
                        .replace('j == 0', 'p == 0 && w == 0')
                        .replace('j == 8191', 'p == 511 && w == 15')
                        .replace('R[j][k]', 'R[p][w][k]')
                        .replace('[j]', '[16*p + w]'))
        begin=begin.replace('R[8192][64]', 'R[512][16][64]')
        stats=shape_stats(MEAN_COMMIT+VARIANCE_COMMIT)
        conv=CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU).replace('R[16*p + w]', 'R[p][w]')
        if 'epilogue' in variant:
            conv=CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU+'\n                        '+SUM)
            conv=INIT_SUM+conv.replace('R[16*p + w]', 'R[p][w]')+STORE_MEAN
            stats=shape_stats(VARIANCE_COMMIT)
        norm=shape_stats(NORMALIZE)
        tail=scop(stats+norm) if variant=='shaped_two_regions' else scop(stats)+scop(norm)
        return begin+scop(conv)+tail+'}\n'
    if variant in ('two_regions','three_regions','two_regions_epilogue_sum','two_regions_epilogue_mean'):
        def scop(body):
            return '    {\n#pragma scop\n'+body+'#pragma endscop\n    }\n'
        stats=MEAN_COMMIT+VARIANCE_COMMIT
        conv=CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU)
        if variant=='two_regions_epilogue_sum':
            conv=INIT_SUM+CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU+'\n                        '+SUM)+STORE_MEAN
            stats=VARIANCE_COMMIT
        if variant=='two_regions_epilogue_mean':
            lines=[RELU,
                   'if (p == 0 && w == 0)',
                   '    sum[k] = 0.0f;',
                   SUM,
                   'if (p == 511 && w == 15)',
                   '    mean[k] = sum[k] * (1.0f / 8192);']
            conv=CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS','\n                        '.join(lines))
            stats=VARIANCE_COMMIT
        tail=scop(stats+NORMALIZE) if variant!='three_regions' else scop(stats)+scop(NORMALIZE)
        return begin+scop(conv)+tail+'}\n'
    assert variant=='two_scops'
    return begin+'#pragma scop\n'+CONV_JOIN.replace('RELU_AND_OPTIONAL_STATS',RELU)+'#pragma endscop\n\n#pragma scop\n'+MEAN_COMMIT+VARIANCE_COMMIT+NORMALIZE+end

def run_check(name,path,original,generated):
    driver, ref_symbols, out_symbols=verify.driver(original,path/'scalar.c')
    (path/'driver.c').write_text(driver)
    flags=['-std=gnu11','-O3','-fno-fast-math','-ffp-contract=off','-fno-common']
    for candidate in ('source_check','tiled_check'):
        output=path/'scalar.c' if candidate=='source_check' else generated
        with (path/(candidate+'.log')).open('w') as log:
            try:
                for fn,names,prefix in ((original,ref_symbols,'ref_'),(output,out_symbols,'out_')):
                    subprocess.run(['cc',*flags,*(f'-D{n}={prefix}{n}' for n in sorted(names)),'-c',fn,'-o',
                                   path/(prefix+'.o')],check=True,stdout=log,stderr=subprocess.STDOUT,timeout=60)
                subprocess.run(['cc',*flags,path/'driver.c',path/'ref_.o',path/'out_.o','-lm','-o',path/'check'],
                               check=True,stdout=log,stderr=subprocess.STDOUT,timeout=60)
                rc=subprocess.run([path/'check'],stdout=log,stderr=subprocess.STDOUT,timeout=60).returncode
            except subprocess.CalledProcessError:
                rc=2
        print(name,candidate,rc,sep='\t',flush=True)

def run(variant):
    path=DIR/variant
    path.mkdir(exist_ok=True)
    (path/'scalar.c').write_text(source(variant))
    flags='--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --coeff-bound=2048 --maxfuse --intratileopt --prevector --noparallel --nodiamond-tile --nounrolljam --debug'.split()
    if variant.endswith('lastwriter'):
        flags.append('--lastwriter')
    if variant.endswith('nofuse'):
        flags[flags.index('--maxfuse')]='--nofuse'
    command=['/home/stavros/pluto/polycc','scalar.c',*flags,'-o','tiled.c']
    (path/'command.txt').write_text(' '.join(command)+'\n')
    with (path/'pluto.log').open('w') as log:
        try:
            rc=subprocess.run(command,cwd=path,stdout=log,stderr=subprocess.STDOUT,timeout=55).returncode
        except subprocess.TimeoutExpired:
            rc=124
    (path/'returncode').write_text(str(rc)+'\n')
    print(variant,'pluto',rc,sep='\t',flush=True)
    if rc==0:
        try:
            run_check(variant,path,DIR/'reference.c',path/'tiled.c')
        except Exception:
            (path/'harness_error.log').write_text(traceback.format_exc())
            raise

if __name__=='__main__':
    resource.setrlimit(resource.RLIMIT_CORE,(0,0))
    resource.setrlimit(resource.RLIMIT_AS,(2_147_483_648,2_147_483_648))
    (DIR/'reference.c').write_text(source('reference'))
    with ThreadPoolExecutor(max_workers=3) as pool:
        variants=sys.argv[1:] or ('separate_stats','epilogue_sum','epilogue_mean','two_scops',
                                  'separate_lastwriter','epilogue_sum_lastwriter','separate_nofuse')
        list(pool.map(run,variants))
