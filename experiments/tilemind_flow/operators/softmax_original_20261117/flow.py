#!/usr/bin/env python3
"""The user's exact naive Softmax reference; no stable/Jacobian substitution."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import copy
import json
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
REORDER = HERE.parent / 'pool_softmax_reorder_20261117'
sys.path.insert(0, str(REORDER))
import workflow as shared

DEST = ROOT / 'operators/tilemind_flow/minivggnet/softmax_original_20261117'
RESULTS = ROOT / 'results/tilemind_flow/operators/softmax_original_20261117'
sha = shared.sha
write = shared.write
parse_tree = shared.parse_tree

REFERENCE = '''#include <math.h>
typedef struct nonlinear_op {float *input;float *d_input;float *output;float *d_output;int units;short batchsize;} nonlinear_op;
void softmax_op_forward(nonlinear_op *op)
{
    register float *input  = op->input;
    register float *output = op->output;
    for (int p = 0; p < op->batchsize; p++)
    {
        register float esum=0;
        for (int i = 0; i < op->units; i++)
            esum += exp(*(input++));
        for (int i = 0; i < op->units; i++)
            *(output++) = exp(op->input[i + p * op->units]) / esum;
    }
}
void softmax_op_backward(nonlinear_op *op)
{
    for (int i = 0; i < op->units; i++)
    {
        for (int j = 0; j < op->units; j++)
        {
            if (i==j) {
                op->d_input[j] += op->d_output[j] * (1 - op->d_output[i]);
            }else {
                op->d_input[j] -= op->d_output[j] * op->d_output[i];
            }
        }
    }
    for (int i = 0; i < op->units; i++)
        op->d_input[i] /= op->units;
}
'''


def prepare():
    HERE.mkdir(exist_ok=True)
    (HERE / 'reference.c').write_text(REFERENCE)
    rows = []
    for mode in ['forward', 'backward']:
        arrays = ({'I':('float',[32,100]),'Y':('float',[32,100]),'total':('float',[32])} if mode=='forward' else
                  {'DY':('float',[32,100]),'DX':('float',[32,100])})
        phases = ([('sum','for(int n=0;n<32;n++)total[n]=0.0f;',
                    'for(int n=0;n<32;n++)for(int i=0;i<100;i++)total[n]+=exp(I[n][i]);'),
                   ('normalize','', 'for(int n=0;n<32;n++)for(int i=0;i<100;i++)Y[n][i]=exp(I[n][i])/total[n];')]
                  if mode=='forward' else
                  [('update','', '''for(int i=0;i<100;i++)for(int j=0;j<100;j++)
DX[0][j]=(i==j)?DX[0][j]+DY[0][j]*(1-DY[0][i]):DX[0][j]-DY[0][j]*DY[0][i];'''),
                   ('scale','', 'for(int i=0;i<100;i++)DX[0][i]=DX[0][i]/100;')])
        folder=DEST/mode;folder.mkdir(parents=True,exist_ok=True)
        row=dict(identity='softmax_original_'+mode,mode=mode,arrays=arrays,
                 family='softmax' if mode=='forward' else 'softmax_original_backward',
                 directory=str(folder.relative_to(ROOT)),phases=[],approximate_exp=mode=='forward',
                 original_backward_has_batch_loop=False,reference_sha256=sha(HERE/'reference.c'))
        for name,init,body in phases:
            p=folder/'phases'/name;p.mkdir(parents=True,exist_ok=True)
            text='#include <math.h>\n'+shared.declarations(row)+'\nvoid kernel(void){\n'+init+'\n#pragma scop\n'+body+'\n#pragma endscop\n}\n'
            (p/'input.c').write_text(text)
            row['phases'].append(dict(name=name,directory=str(p.relative_to(ROOT)),input_sha256=sha(p/'input.c')))
        (folder/'scalar.c').write_text(shared.compose(row,[ROOT/p['directory']/'input.c' for p in row['phases']]))
        row['scalar_sha256']=sha(folder/'scalar.c')
        write(folder/'provenance.json',row);rows.append(row)
    write(HERE/'cases.json',rows)
    print('Prepared the exact-reference forward/backward adapters',flush=True)


def run(stage,jobs):
    rows=json.loads((HERE/'cases.json').read_text())
    tasks=[p for r in rows for p in r['phases']]
    worker=shared.probe_one if stage=='probe' else shared.tile_one
    with ThreadPoolExecutor(max_workers=jobs) as pool: output=list(pool.map(worker,tasks))
    lookup={p['directory']:p for p in output}
    for row in rows:
        row['phases']=[lookup[p['directory']] for p in row['phases']]
        status_key='probe' if stage=='probe' else 'tiling'
        if all(p.get(status_key)=='PASS' for p in row['phases']):
            files=[ROOT/p['probe_directory']/'scheduled.c' for p in row['phases']] if stage=='probe' else [ROOT/p['directory']/'tiling/pluto/out.c' for p in row['phases']]
            name='reordered.c' if stage=='probe' else 'tiled.c'
            target=ROOT/row['directory']/name
            target.write_text(shared.compose(row,files))
            row['reordered_sha256' if stage=='probe' else 'tiled_sha256']=sha(target)
            if stage=='tile':row['tiling']='PASS'
        write(ROOT/row['directory']/'provenance.json',row)
    write(HERE/'cases.json',rows)
    status_key='probe' if stage=='probe' else 'tiling'
    write(RESULTS/('AXES.json' if stage=='probe' else 'TILING.json'),dict(phases=output,total=4,passed=sum(p.get(status_key)=='PASS' for p in output)))


if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('stage',choices=['prepare','probe','tile']);p.add_argument('--jobs',type=int,default=2)
    a=p.parse_args();prepare() if a.stage=='prepare' else run(a.stage,a.jobs)
