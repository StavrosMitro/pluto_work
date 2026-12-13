from functools import lru_cache
from itertools import groupby
from pathlib import Path
import math
import csv
import numpy as np
from run import CASES, FLAVORS, ROOT, PREVIOUS, HERE
from audit import conv_order, domains, groups, reduction_statements, sizes_output, section, expanded, LIMIT

@lru_cache(maxsize=40000)
def union_size(points, shifts):
    if len(shifts)==1:
        return len(points)
    return np.unique(np.array(points)[:,None]+np.array(shifts)[None,:]).size

def count_bytes(rel,folder,flavor):
    old=(ROOT/rel/'scalar.c').read_text()
    actual=(folder/'scalar.c').read_text()
    red,output=conv_order(actual)
    old_red,_=conv_order(old)
    dims=domains(actual)
    old_dims=domains(old)
    number,_=reduction_statements(folder)[0]
    log=(folder/'pluto.log').read_text()
    rows=section(log,'tile')
    row=rows[number]
    block=sizes_output(row,output,dims)
    axes=flavor.split('_')[0]
    width=old_dims['w']
    height=old_dims['h']
    padding=width+2
    physical=(height+2)*padding
    samples=set()
    for start in range(0,dims['p'],block['p']):
        p=np.arange(start,min(dims['p'],start+block['p']))
        if axes=='nh':
            base=(p//height)*physical+(p%height)*padding
            for wstart in range(0,dims['w'],block['w']):
                ws=np.arange(wstart,min(dims['w'],wstart+block['w']))
                linear=(base[:,None]+ws[None,:]).ravel()
                samples.add(tuple(linear-linear[0]))
        else:
            linear=(p//width%height)*padding+p%width
            if axes=='nhw':
                linear+=(p//(height*width))*physical
            samples.add(tuple(linear-linear[0]))
    iters, batches=groups(row,red,dims)
    joined_axes=[(x,old_dims[x]) for x in old_red] if 'q' in red else []
    coords=expanded(red,iters,old_red,old_dims,joined_axes)
    out_axis='c' if rel.parts[4]=='dInput' else 'k'
    red_channels='k' if out_axis=='c' else 'c'
    shifts=coords['r']*padding+coords['s']
    channels=coords[red_channels]
    max_bytes=0
    for indices in batches:
        pairs=sorted(zip(channels[indices],shifts[indices]))
        shifts_by_channel=[tuple(v for _,v in keys) for _,keys in groupby(pairs,key=lambda x:x[0])]
        max_bytes=max(max_bytes,max(4*(block.get('n',1)*(len(pattern)*block[out_axis]+sum(
            union_size(pattern, shifts) for shifts in shifts_by_channel))+len(indices)*block[out_axis]) for pattern in samples))
    final=section(log,'final')[number]
    point_loops=[t for t in final if t.replace('+','').replace('-','').isdigit() is False and '/' not in t and not t.startswith('zT')]
    return dict(reduction_tiles=len(batches),max_tile_bytes=max_bytes,fits_2MiB=max_bytes<=LIMIT,
                output_tile=' '.join(f'{d}={v}' for d,v in block.items()),innermost=point_loops[-1],
                output_tile_count=math.prod(math.ceil(dims[d]/b) for d,b in block.items()),schedule=', '.join(row))

def main():
    ctrl={}
    for row in csv.DictReader((PREVIOUS/'convolution_tiles.tsv').open(),delimiter='\t'):
        ctrl[row['kernel'],row['variant']]=row
    rows=[]
    for rel in CASES:
        for flavor in ('baseline','reduction_join',*FLAVORS):
            if flavor in ('baseline','reduction_join'):
                profile=ctrl[str(rel),flavor]
                rows.append(dict(kernel=str(rel),variant=flavor,pluto='0',bitwise='PASS',
                                 reduction_tiles=profile['reduction_tiles'],max_tile_bytes=profile['max_tile_bytes'],
                                 fits_2MiB=profile['fits_actual'],output_tile=profile['output_tile'],
                                 schedule=profile['tiled_schedule'],tiled_c=profile['generated_c']))
            else:
                work=HERE/flavor/rel
                rc=(work/'returncode').read_text().strip()
                item=dict(kernel=str(rel),variant=flavor,pluto=rc)
                if rc=='0':
                    check=work/'validation_status'
                    item['bitwise']='PASS' if check.exists() and check.read_text().strip()=='0' else 'FAIL'
                    item.update(count_bytes(rel,work,flavor),tiled_c=str(work/'tiled.c'))
                rows.append(item)
    with (HERE/'comparison.tsv').open('w') as stream:
        writer=csv.DictWriter(stream,fieldnames=list(dict.fromkeys(k for row in rows for k in row)),delimiter='\t',lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)

if __name__=='__main__':
    main()
