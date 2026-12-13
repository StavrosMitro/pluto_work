from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import math
import re
import shlex
import subprocess
import sys

HERE=Path(__file__).parent
PREVIOUS=Path('/tmp/pluto-flow-joined.ZWbK2JAG')
sys.path.insert(0,str(PREVIOUS))
from sweep import LAYERS, ROOT, LOOP, decoded_indices, substitute
from verify import verify

CASES=[rel for rel in LAYERS if rel.parts[0]=='conv' and rel.parts[-1]=='NHWC'
       and rel.parts[4] in ('fwd','fwd_fused_conv_relu','dInput')]
FLAVORS=('hw','nhw','hw_with_reduction','nhw_with_reduction','nh','nh_with_reduction')

def transform(source, axes):
    prefix, rest=source.split('#pragma scop',1)
    body, suffix=rest.split('#pragma endscop',1)
    matches=[m for m in LOOP.finditer(body) if m[2]=='n']
    assert len(matches) in (1,2), matches
    ranges=[]
    for i, n in enumerate(matches):
        end=matches[i+1].start() if i+1<len(matches) else len(body)
        h=LOOP.match(body,n.end())
        w=LOOP.match(body,h.end())
        assert (n[2],h[2],w[2])==('n','h','w') and not any(m[4] for m in (n,h,w))
        merged={'nhw':(n,h,w), 'hw':(h,w), 'nh':(n,h)}[axes]
        extent=[(m[2],int(m[3])) for m in merged]
        uses=body[w.end():end]
        if axes in ('nhw','nh'):
            pattern=r'\b(O|R|dI)\[n\]\[h\]\[w\]'
            uses,count=re.subn(pattern,r'\1[p]',uses)
        else:
            pattern=r'\b(O|R|dI)\[n\]\[h\]\[w\]'
            uses,count=re.subn(pattern,r'\1[n][p]',uses)
        assert count
        uses=substitute(uses,decoded_indices(extent,'p'))
        if axes=='nh':
            uses=uses.replace('[p]', '[p][w]')  # output subscripts only
            uses=w[0]+uses
        first=merged[0]
        loop=f'{first[1]}for (int p = 0; p < {math.prod(size for _, size in extent)}; ++p)\n'
        ranges.append((first.start(),end,loop+uses))
    for start,end,chunk in reversed(ranges):
        body=body[:start]+chunk+body[end:]
    if axes=='nh':
        nn,hh,ww=(int(m[3]) for m in (n,h,w))
        prefix,count=re.subn(rf'\b(O|R|dI)\[{nn}\]\[{hh}\]\[{ww}\]',rf'\1[{nn*hh}][{ww}]',prefix)
    elif axes=='nhw':
        n,h,w=(int(m[3]) for m in (n,h,w))
        prefix,count=re.subn(rf'\b(O|R|dI)\[{n}\]\[{h}\]\[{w}\]',rf'\1[{n*h*w}]',prefix)
    else:
        n,h,w=(int(m[3]) for m in (n,h,w))
        prefix,count=re.subn(rf'\b(O|R|dI)\[{n}\]\[{h}\]\[{w}\]',rf'\1[{n}][{h*w}]',prefix)
    assert count
    return prefix+'#pragma scop'+body+'#pragma endscop'+suffix

def generate(pair):
    rel,flavor=pair
    cell=ROOT/rel
    work=HERE/flavor/rel
    work.mkdir(parents=True,exist_ok=True)
    if (work/'validation_status').exists():
        return
    original=PREVIOUS/'runs/reduction_join'/rel/'scalar.c' if flavor.endswith('with_reduction') else cell/'scalar.c'
    (work/'scalar.c').write_text(transform(original.read_text(),flavor.split('_')[0]))
    for parent in tuple(cell.parents)[:3]:
        for header in parent.glob('*.h'):
            target=HERE/flavor/header.relative_to(ROOT)
            target.parent.mkdir(parents=True,exist_ok=True)
            try:
                target.symlink_to(header)
            except FileExistsError:
                pass
    flags=shlex.split((cell/'pluto_command.txt').read_text().replace('\\\n',' '))
    (work/'command.txt').write_text(shlex.join(flags)+'\n')
    with (work/'pluto.log').open('w') as log:
        proc=subprocess.run(flags,cwd=work,stdout=log,stderr=subprocess.STDOUT,timeout=60)
    (work/'returncode').write_text(str(proc.returncode)+'\n')
    print(flavor,rel,proc.returncode,sep='\t',flush=True)
    if proc.returncode==0:
        return flavor,rel,work,work/'tiled.c',work/'scalar.c'

if __name__=='__main__':
    with ThreadPoolExecutor(max_workers=4) as pool:
        jobs=list(pool.map(generate,product(CASES,FLAVORS)))
        list(pool.map(verify,[job for job in jobs if job]))
