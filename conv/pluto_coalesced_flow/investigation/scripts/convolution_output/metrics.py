from collections import Counter, defaultdict
from functools import lru_cache
from itertools import product
from pathlib import Path
import csv
import json
import math
import re
import sys
import numpy as np
from sweep_output import WORK,PREV,ROOT,cases
from audit import conv_order,domains,expanded,groups,reduction_statements,section,sizes_output

SPATIAL=Path('/tmp/pluto-flow-spatial.bbHSsJpl')
LIMIT=2*1024*1024

@lru_cache(maxsize=24000)
def union_size(points, shifts):
    if len(shifts)==1:
        return len(points)
    return np.unique(np.array(points)[:,None]+np.array(shifts)[None,:]).size

def project(ranges, axes, columns):
    selected=[np.unique(data[:,ids],axis=0) for data,part in zip(ranges,axes)
              if (ids:=[j for j,name in enumerate(part) if name in columns])]
    selected_names=[name for part in axes for name in part if name in columns]
    result=np.concatenate([np.repeat(values, math.prod(len(t) for t in selected[i+1:]),axis=0)
                           if i==0 else np.tile(np.repeat(values,math.prod(len(t) for t in selected[i+1:]),axis=0),
                                                (math.prod(len(t) for t in selected[:i]),1))
                           for i,values in enumerate(selected)],axis=1)
    return {name:result[:,i] for i,name in enumerate(selected_names)}

def shapes(old_dims, block, axes, widths, mode, ch):
    names=[axes]+[[index] for index in block if index!='p']
    max_ranges=[np.arange(block[index])[:,None] for index in block if index!='p']
    shape_set=set()
    for lo in range(0,math.prod(old_dims[x] for x in axes),block['p']):
        xs=np.arange(lo,min(lo+block['p'],math.prod(old_dims[x] for x in axes)))
        decoded=np.stack([xs // math.prod(old_dims[x] for x in axes[i+1:]) % old_dims[name]
                          for i,name in enumerate(axes)],axis=1)
        ranges=[decoded]+max_ranges
        count=math.prod(len(r) for r in ranges)
        ch_count=np.unique(project(ranges,names,{ch})[ch]).size
        if mode=='dw':
            inp=project(ranges,names,{'c','r','s'})
            offset=widths[0]*inp['r']+inp['s']
            c_sets=defaultdict(set)
            for c,off in zip(inp['c'],offset):
                c_sets[c].add(int(off))
            shape=tuple(sorted(Counter(tuple(sorted(insets)) for insets in c_sets.values()).items()))
        else:
            vars={'n','t'} if 't' in old_dims else {'n','h','w'}
            inp=project(ranges,names,vars)
            base=inp['n']*widths[1]+(inp['t'] if 't' in inp else inp['h']*widths[0]+inp['w'])
            shape=tuple(np.unique(base-base.min()))
        shape_set.add((count,ch_count,shape))
    return shape_set

def metrics(rel,axes,folder):
    cell=ROOT/rel
    original=(cell/'scalar.c').read_text()
    transformed=(folder/'scalar.c').read_text()
    old_dims=domains(original)
    dims=domains(transformed)
    old_red,_=conv_order(original)
    red,out=conv_order(transformed)
    op=rel.parts[4]
    mode='dw' if op.startswith('dWeights') else 'dinput' if op=='dInput' else 'forward'
    out_ch='c' if mode=='dinput' else 'k'
    red_ch='k' if mode=='dinput' else 'c'
    if 't' in old_dims:
        width={1088:34,288:18}[old_dims['t']]
        physical=old_dims['t']+2*width+2
    else:
        width=old_dims['w']+2
        physical=(old_dims['h']+2)*width

    log=(folder/'pluto.log').read_text()
    number, = [i for i,name in reduction_statements(folder)]
    row=section(log,'tile')[number]
    block=sizes_output(row,out,dims)
    iters,tile_red=groups(row,red,dims)
    coords=expanded(red,iters,old_red,old_dims,[(a,old_dims[a]) for a in old_red])
    shapeset=shapes(old_dims,block,axes,(width,physical),mode,out_ch)
    max_bytes=0
    if mode=='dw':
        base=coords['n']*physical+(coords['t'] if 't' in coords else coords['h']*width+coords['w'])
        for indices in tile_red:
            points=tuple(sorted(base[indices]-base[indices].min()))
            max_bytes=max(max_bytes,max(4*(out_count+channels*len(indices)+sum(
                union_size(points,shifts)*repeats for shifts,repeats in pattern))
                for out_count,channels,pattern in shapeset))
    else:
        shifts=coords['r']*width+coords['s']
        channels=coords[red_ch]
        for indices in tile_red:
            sets=defaultdict(set)
            for ch,shift in zip(channels[indices],shifts[indices]):
                sets[ch].add(int(shift))
            offset_hist=Counter(tuple(sorted(values)) for values in sets.values())
            max_bytes=max(max_bytes,max(4*(out_count+channels*len(indices)+sum(
                union_size(pattern,shifts)*repeats for shifts,repeats in offset_hist.items()))
                for out_count,channels,pattern in shapeset))
    point_dims=[p for p in section(log,'final')[number] if not p.lstrip('-').isdigit() and '/' not in p and not p.startswith('zT')]
    return dict(reduction_tiles=len(tile_red),max_tile_bytes=max_bytes,fits_2MiB=max_bytes<=LIMIT,
                output_tile=' '.join(f'{d}={v}' for d,v in block.items()),innermost=point_dims[-1],
                output_tile_count=math.prod(math.ceil(dims[d]/b) for d,b in block.items()),schedule=', '.join(row))

def dump(filename,rows):
    with (WORK/filename).open('w') as stream:
        writer=csv.DictWriter(stream,fieldnames=list(dict.fromkeys(k for row in rows for k in row)),delimiter='\t',lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)

def complete():
    new=[]
    for rel,axes in cases():
        name='p_'+''.join(axes)
        folder=WORK/'runs'/name/rel
        rc=(folder/'returncode').read_text().strip()
        profile=dict(kernel=str(rel),variant=name,join=' '.join(axes),pluto_exit=rc,tiled_c=str(folder/'tiled.c'))
        if rc=='0':
            status=(folder/'validation_status').read_text().strip()
            profile['bitwise']='PASS' if status=='0' else 'FAIL'
            profile.update(metrics(rel,axes,folder))
        new.append(profile)
    dump('new_trials.tsv',new)

def compare():
    old=[]
    for row in csv.DictReader((PREV/'convolution_tiles.tsv').open(),delimiter='\t'):
        rel=Path(row['kernel'])
        old_dims=domains((ROOT/rel/'scalar.c').read_text())
        floats=dict(re.findall(r'(\w+)=(\d+)',row['output_tile']))
        folder=Path(row['generated_c']).parent
        num,= [i for i,name in reduction_statements(folder)]
        point=[p for p in section((folder/'pluto.log').read_text(),'final')[num]
               if not p.lstrip('-').isdigit() and '/' not in p and not p.startswith('zT')]
        old.append(dict(kernel=str(rel),variant=row['variant'],pluto_exit='0',bitwise='PASS',
                        reduction_tiles=row['reduction_tiles'],max_tile_bytes=row['max_tile_bytes'],
                        fits_2MiB=row['fits_actual'],output_tile=row['output_tile'],
                        output_tile_count=math.prod(math.ceil(old_dims[d]/int(s)) for d,s in floats.items()),
                        innermost=point[-1],schedule=row['tiled_schedule'],tiled_c=row['generated_c']))
    for row in csv.DictReader((SPATIAL/'comparison.tsv').open(),delimiter='\t'):
        if row['variant'] not in ('baseline','reduction_join'):
            row['pluto_exit']=row.pop('pluto')
            old.append(row)
    data=old+list(csv.DictReader((WORK/'new_trials.tsv').open(),delimiter='\t'))
    dump('all_convolution_trials.tsv',data)

if __name__=='__main__':
    complete()
    compare()
