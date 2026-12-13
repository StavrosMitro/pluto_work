from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import json
import math
import re
import shlex
import subprocess
import sys
import traceback

WORK=Path(__file__).parent
PREV=Path('/tmp/pluto-flow-joined.ZWbK2JAG')
sys.path.insert(0,str(PREV))
from sweep import LAYERS, ROOT, LOOP
from audit import conv_order, domains
from verify import verify

def cases():
    for rel in LAYERS:
        if rel.parts[0]!='conv':
            continue
        _,out=conv_order((ROOT/rel/'scalar.c').read_text())
        if rel.parts[4].startswith('dWeights'):
            if rel.name=='NHWC':
                axes=(out[:2],out[1:3],out[:3])
            else:
                axes=(out[:2],out[1:3],out[2:],out[1:])
        elif rel.name=='NCHW':
            axes=(out[:2],out[1:3],out[2:],out[:3])
        elif rel.name=='FLAT':
            axes=(out[:2],out[1:])
        else:
            continue
        for group in axes:
            yield rel,group

def transform(source, axes):
    dims=domains(source)
    _,outputs=conv_order(source)
    start_index=outputs.index(axes[0])
    assert outputs[start_index:start_index+len(axes)]==axes
    prefix,rest=source.split('#pragma scop',1)
    body,suffix=rest.split('#pragma endscop',1)
    candidate=next(m for m in LOOP.finditer(body) if m[2]==axes[0])
    last=candidate
    for axis in axes[1:]:
        last=LOOP.match(body,last.end())
        assert last and last[2]==axis, (axes,last)
    mac=next(line for line in body.splitlines() if '+=' in line)
    output=mac.split('+=')[0].strip().split('[')[0]
    assert output in ('O','dI','dW')
    decl_old=''.join(f'[{dims[a]}]' for a in axes)
    new_extent=math.prod(dims[a] for a in axes)
    prefix,n=re.subn(rf'(\bfloat {output}' + re.escape(''.join(f'[{dims[a]}]' for a in outputs[:start_index]))
                     + r')' + re.escape(decl_old),rf'\1[{new_extent}]',prefix)
    assert n==1, (output,axes)
    prefix=re.sub(r'(&'+output+r')' + re.escape('[0]'*len(outputs)),
                  r'\1' + '[0]'*(len(outputs)-len(axes)+1),prefix)
    # First collapse the LHS and the separate zero/bias initialization access.
    indices=''.join(f'[{a}]' for a in outputs[:start_index])
    to_merge=''.join(f'[{a}]' for a in axes)
    access=re.compile(rf'(\b{output}'+re.escape(indices)+r')'+re.escape(to_merge))
    tail,n=access.subn(r'\1[p]',body[last.end():])
    assert n>=1
    # Array index variables removed from the loop header survive only in RHS accesses.
    from sweep import decoded_indices, substitute
    tail=substitute(tail,decoded_indices([(a,dims[a]) for a in axes],'p'))
    begin=f'{candidate[1]}for (int p = 0; p < {new_extent}; ++p)'
    if last[4]:
        begin+=' {'
    return prefix+'#pragma scop'+body[:candidate.start()]+begin+'\n'+tail+'#pragma endscop'+suffix

def generate(pair):
    rel,axes=pair
    folder=WORK/'runs'/('p_'+''.join(axes))/rel
    folder.mkdir(parents=True,exist_ok=True)
    label=''.join(axes)
    try:
        cell=ROOT/rel
        source=PREV/'runs/reduction_join'/rel/'scalar.c'
        (folder/'scalar.c').write_text(transform(source.read_text(),axes))
        (folder/'axes.json').write_text(json.dumps(axes))
        for parent in tuple(cell.parents)[:3]:
            for header in parent.glob('*.h'):
                link=WORK/'runs'/('p_'+label)/header.relative_to(ROOT)
                link.parent.mkdir(parents=True,exist_ok=True)
                try:
                    link.symlink_to(header)
                except FileExistsError:
                    pass
        flags=shlex.split((cell/'pluto_command.txt').read_text().replace('\\\n',' '))
        (folder/'command.txt').write_text(shlex.join(flags)+'\n')
        with (folder/'pluto.log').open('w') as fout:
            rc=subprocess.run(flags,cwd=folder,stdout=fout,stderr=subprocess.STDOUT,timeout=60).returncode
    except Exception:
        rc=2
        (folder/'experiment.log').write_text(traceback.format_exc())
    (folder/'returncode').write_text(f'{rc}\n')
    print('GENERATE',label,rel,rc,sep='\t',flush=True)
    if rc==0:
        return label,rel,folder,folder/'tiled.c',folder/'scalar.c'

if __name__=='__main__':
    with ThreadPoolExecutor(max_workers=4) as pool:
        succeeded=[job for job in pool.map(generate,cases()) if job]
        list(pool.map(verify,succeeded))
