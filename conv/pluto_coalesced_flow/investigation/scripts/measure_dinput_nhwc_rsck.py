from collections import Counter, defaultdict
from functools import lru_cache
from itertools import product
from math import prod
from pathlib import Path
import csv
import re

from sweep_dinput_nhwc_rsck import DOMAIN, loop_axes

archive = Path(__file__).resolve().parents[1]

STRIDE = dict(n=324,h=18,w=1,r=18,s=1)

def decomposed(groups,names,widths):
    dimensions = []
    for group, axis in zip(groups,names):
        width=widths[axis]
        extent=prod(DOMAIN[g] for g in group)
        shapes=set()
        for start in range(0,extent,width):
            count=min(width,extent-start)
            values=[]
            for idx in range(start,start+count):
                values.append({g:idx//prod(DOMAIN[a] for a in group[i+1:])%DOMAIN[g] for i,g in enumerate(group)})
            bases={sum(value[g]*STRIDE[g] for g in group if g in STRIDE) for value in values}
            low=min(bases)
            channels=len({value.get('c',0) for value in values})
            shapes.add((count,channels,tuple(sorted(v-low for v in bases))))
        dimensions.append(shapes)
    for combination in product(*dimensions):
        count=prod(shape[0] for shape in combination)
        c=prod(shape[1] for shape in combination)
        positions=tuple(sorted({sum(points) for points in product(*(shape[2] for shape in combination))}))
        yield count,c,positions

def reduction_groups(groups, terms):
    layout,_=loop_axes(groups,'qu')
    tiled=[(expr,width) for expr,width in terms if set(re.findall('[a-z]',expr)).intersection(layout)]
    compiled=[]
    for expr,width in tiled:
        coords=[(int(factor or 1),axis) for factor,axis in re.findall(r'([0-9]*)([a-z])',expr)]
        compiled.append((coords,width))
    tiles=defaultdict(list)
    for point in product(*(range(d) for d in layout.values())):
        at=dict(zip(layout,point))
        key=tuple(sum(at[name]*factor for factor,name in coords)//width for coords,width in compiled)
        by_axis={g:v//prod(DOMAIN[a] for a in group[i+1:])%DOMAIN[g]
                 for group,v in zip(groups,point) for i,g in enumerate(group)}
        tiles[key].append((by_axis['k'],18*by_axis['r']+by_axis['s']))
    return tiles.values()

@lru_cache(maxsize=5000)
def footprint(positions,shifts):
    return len({p+s for p in positions for s in shifts})

def measure(row):
    out,red=map(lambda x:x.split('_'),row['coalescing'].split('__'))
    axes,_=loop_axes(out,'px')
    terms=[(k,int(v)) for k,v in re.findall(r'([^, ]+)/([0-9]+)',row['tiled_schedule'])]
    widths={axis:min(width,next((n for e,n in terms if e==axis),width)) for axis,width in axes.items()}
    outputs=set(decomposed(out,axes,widths))
    reductions=reduction_groups(red,terms)
    cases=set()
    for tile in reductions:
        offsets=defaultdict(set)
        for k,pos in tile:
            offsets[k].add(pos)
        cases.add((len(tile),tuple(sorted(Counter(tuple(sorted(pos)) for pos in offsets.values()).items()))))
    maximum=0
    for count,c,positions in outputs:
        for inputs, case in cases:
            memory=4*(count+c*inputs+sum(factor*footprint(positions,shifts) for shifts,factor in case))
            maximum=max(maximum,memory)
    row.update(output_tile=' '.join(f'{axis}={w}' for axis,w in widths.items()),
               reduction_tiles=len(reductions), footprint_bytes=maximum, fits_2MiB=maximum <= 2097152)

path=archive/'dinput_nhwc_rsck_coalescings.tsv'
with path.open() as stream:
    reader=csv.DictReader(stream,delimiter='\t')
    columns=reader.fieldnames
    rows=list(reader)
for row in rows:
    measure(row)
with path.open('w') as stream:
    writer=csv.DictWriter(stream,fieldnames=list(dict.fromkeys([*columns, 'output_tile', 'reduction_tiles', 'footprint_bytes', 'fits_2MiB'])),
                          delimiter='\t',lineterminator='\n')
    writer.writeheader()
    writer.writerows(rows)
for row in rows:
    if row['mac_vector_pragma']=='True' and row['reduction_tiles']==1:
        print(*(row[i] for i in ('coalescing','output_tile','reduction_tiles','footprint_bytes','fits_2MiB')))
