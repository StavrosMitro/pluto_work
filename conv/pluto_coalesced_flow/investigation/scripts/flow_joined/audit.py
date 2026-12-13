from collections import Counter
import csv
from itertools import product
from pathlib import Path
import math
import re
import sys
import numpy as np
from sweep import LAYERS, LOOP, ROOT, WORK

LIMIT = 2 * 1024 * 1024
TUPLE = re.compile(r'^T\(S(\d+)\): \((.*)\)$')
TERM = re.compile(r'^(.*)/(\d+)$')

def section(log, heading):
    original_rows = {}
    sections = [original_rows]
    for line in log.splitlines():
        if line.startswith('[Pluto] After '):
            sections.append({})
        match = TUPLE.match(line)
        if match:
            sections[-1][int(match[1])] = match[2].split(', ')
    if heading == 'pre':
        return sections[0]
    if heading == 'tile':
        return sections[1]
    return next(s for s in reversed(sections) if s)

def tile_terms(schedule):
    found = []
    for token in schedule:
        k = TERM.fullmatch(token)
        if k:
            found.append((k[1],int(k[2]), token))
    return found

def domains(src):
    definitions = {name:int(value) for name,value in re.findall(r'(?m)^#define\s+(\w+)\s+(\d+)\s*$', src)}
    body = src.split('#pragma scop')[1].split('#pragma endscop')[0]
    result = {}
    for match in LOOP.finditer(body):
        name, limit = match[2], match[3]
        count = int(limit) if limit.isdigit() else definitions[limit]
        assert result.setdefault(name,count) == count
    return result

def reduction_statements(folder):
    cloog = folder/'tiled.pluto.cloog'
    if not cloog.exists():
        assert folder == ROOT/'conv/pluto_flow/minivggnet/conv2_2/fwd_fused_conv_relu/NHWC'
        rebuilt = Path('/tmp/pluto-conv22.sv4LpIXG/fwd_fused_conv_relu/base')
        assert (rebuilt/'tiled.c').read_bytes() == (folder/'tiled.c').read_bytes()
        cloog = rebuilt/'tiled.pluto.cloog'
    scop = cloog.read_text()
    return [(int(m[1]),m[2].strip().split('[')[0]) for m in re.finditer(r'^# S(\d+) \(([^\n]*?\+=.*?)\)$', scop, re.M)]

def keys(terms, reduction, dims):
    iters = np.indices([dims[k] for k in reduction], dtype=np.int64).reshape((len(reduction),-1))
    scope = dict(zip(reduction, iters))
    positions = []
    for expression, div, token in terms:
        ids = set(re.findall(r'[A-Za-z_]\w*', expression))
        if not ids.intersection(reduction):
            continue
        if ids.difference(reduction):
            raise ValueError(f'Correlated output and reduction coordinates: {token}')
        expression = re.sub(r'(\d)(?=[A-Za-z_])',r'\1*',expression)
        values = eval(expression, {"__builtins__": {}}, scope) // div
        positions.append(values)
    if positions:
        _, order = np.unique(np.stack(positions,axis=1),axis=0,return_inverse=True)
        return iters, order
    return iters, np.zeros(len(iters[0]),dtype=np.int64)

def groups(scat, red, dims):
    iters, grouped = keys(tile_terms(scat), red, dims)
    order = np.argsort(grouped,kind='stable')
    starts = np.flatnonzero(np.diff(grouped[order])) + 1
    return iters, np.split(order,starts)

def evaluated(source, dom):
    return {match[2]: int(match[3]) for match in LOOP.finditer(source) if match[3].isdigit() and match[2] in dom}

def sizes_output(scat, output, dims):
    terms = tile_terms(scat)
    block = {d:dims[d] for d in output}
    for expr, size, token in terms:
        ids = set(re.findall(r'[A-Za-z_]\w*', expr))
        if not ids.intersection(output):
            continue
        if expr not in output:
            raise ValueError(f'Non-orthogonal output coordinate: {token}')
        block[expr] = min(size,block[expr])
    return block

def conv_order(source):
    body = source.split('#pragma scop')[1].split('#pragma endscop')[0]
    mac = next(m for m in re.finditer(r'(?m)^.*\+=.*;$', body))
    loops = [m for m in LOOP.finditer(body) if m.end() <= mac.start()]
    output = set(re.findall(r'\[(\w+)\]',mac[0].split('+=')[0]))
    order = list(dict.fromkeys(m[2] for m in loops))
    return [d for d in order if d not in output], [d for d in order if d in output]

def expanded(reduced, iters, red_base, dims_base, join_axes):
    raw = dict(zip(reduced,iters))
    if join_axes:
        merged = raw.pop('q')
        for index, (axis, limit) in enumerate(join_axes):
            stride = math.prod(n for _,n in join_axes[index+1:])
            raw[axis] = merged // stride % limit
    if set(raw) != set(red_base):
        raise ValueError((reduced,raw.keys(),red_base))
    return raw

def covered(arrays, mode, indices, block, dims):
    if mode == 'dweights':
        r, s = block['r'], block['s']
        iw = dims.get('w',0)+2
        if 't' in arrays:
            iw = 34 if dims['t']==1088 else 18
            pitch = dims['t']+2*iw+2
            base = pitch * arrays['n'][indices] + arrays['t'][indices]
        else:
            pitch = (dims['h']+2)*iw
            base = pitch * arrays['n'][indices] + iw*arrays['h'][indices] + arrays['w'][indices]
        shifts = np.asarray([ri*iw+si for ri,si in product(range(r),range(s))])
        distinct = np.unique(base[:,None]+shifts[None,:]).size
        return (distinct*block['c'],len(indices)*block['k'],math.prod(block.values()))
    caxis = 'k' if mode=='dinput' else 'c'
    oaxis = 'c' if mode=='dinput' else 'k'
    if 't' in block:
        width = 34 if dims['t']==1088 else 18
        base = np.arange(block['t'])
    else:
        width = dims['w']+2
        base = (np.arange(block['h'])[:,None]*width + np.arange(block['w'])[None,:]).ravel()
    shifts = width * arrays['r'][indices] + arrays['s'][indices]
    cs = arrays[caxis][indices]
    input_points = 0
    pair = sorted(zip(cs, shifts))
    from itertools import groupby
    for _, values in groupby(pair, key=lambda x:x[0]):
        offsets = tuple(v for _,v in values)
        if len(offsets) == 1:
            input_points += len(base)
        else:
            input_points += np.unique(base[:,None] + np.asarray(offsets)[None,:]).size
    return (block['n']*input_points,len(indices)*block[oaxis],math.prod(block.values()))

def smallest_fit_partition(cost, total):
    start = count = 0
    while start < total:
        lo = start+1
        hi = total
        if cost(start,lo) > LIMIT:
            return 'output tile too large'
        while lo < hi:
            mid = (hi+lo+1)//2
            if cost(start,mid) <= LIMIT:
                lo = mid
            else:
                hi = mid-1
        start = lo
        count += 1
    return count

def conv_row(rel, folder, flavor):
    original = (ROOT/rel/'scalar.c').read_text()
    this_src = (folder/'scalar.c').read_text()
    base_dims = domains(original)
    dims = domains(this_src)
    base_red, base_outputs = conv_order(original)
    red, outputs = conv_order(this_src)
    assert base_outputs == outputs
    statement, = reduction_statements(folder)
    log = (folder/'pluto.log').read_text()
    schedule = section(log,'tile')[statement[0]]
    block = sizes_output(schedule, outputs, dims)
    iters, chunks = groups(schedule, red, dims)
    import json
    axes = json.loads((folder/'joined_axes.json').read_text()) if flavor != 'baseline' else []
    arrays = expanded(red,iters,base_red,base_dims,axes)
    kind = rel.parts[4]
    mode = 'dweights' if kind.startswith('dWeights') else 'dinput' if kind == 'dInput' else 'fwd'
    full = 4*sum(covered(arrays,mode,np.arange(iters.shape[1]),block,base_dims))
    minimum = ''
    if flavor == 'baseline':
        original_iters, _ = keys([],base_red,base_dims)
        original_order = dict(zip(base_red, original_iters))
        if full <= LIMIT:
            minimum = 1
        else:
            minimum = smallest_fit_partition(lambda lo,hi:4*sum(
                covered(original_order,mode,np.arange(lo,hi),block,base_dims)),iters.shape[1])
    actual, perarray = max((4*sum(c),c) for c in (covered(arrays,mode,chunk,block,base_dims) for chunk in chunks))
    return dict(kernel=str(rel), variant=flavor, reduction_axes=' '.join(red), reduction_terms=iters.shape[1],
                reduction_tiles=len(chunks), min_terms=min(map(len,chunks)), max_terms=max(map(len,chunks)),
                output_tile=' '.join(f'{axis}={count}' for axis,count in block.items()), max_tile_bytes=actual,
                full_reduction_same_output_bytes=full, min_passes_at_2MiB_same_output=minimum,
                fits_actual=actual<=LIMIT, fits_full=full<=LIMIT,
                tiled_schedule=', '.join(schedule), generated_c=str(folder/'tiled.c'))

def native_fc_blocks(rel,folder,schedule,dims,red,flavor):
    if 'q' in dims:
        import json
        axes = json.loads((folder/'joined_axes.json').read_text())
        first, second = axes
        qsize = sizes_output(schedule,['q'],dims)['q']
        output_shapes = []
        for i in range(0,dims['q'],qsize):
            points = np.arange(i,min(i+qsize,dims['q']))
            output_shapes.append((np.unique(points//second[1]).size,np.unique(points%second[1]).size,len(points)))
        return output_shapes, f'q={qsize}'
    output = [d for d in dims if d not in red]
    assert len(output)==2
    block = sizes_output(schedule,output,dims)
    return [(*block.values(),math.prod(block.values()))], ' '.join(f'{axis}={count}' for axis,count in block.items())

def pool_tiles(steps,dims):
    totals = set()
    for schedule in steps.values():
        sizes = dict(dims)
        axes = iter(('out_y','out_x'))
        for expression, div, token in tile_terms(schedule):
            if expression == 'out_':
                expression = next(axes)
            assert expression in dims, token
            sizes[expression] = min(dims[expression],div)
        totals.add(math.prod(math.ceil(dims[d]/sizes[d]) for d in dims))
    return '/'.join(map(str,sorted(totals)))

def generic_rows(rel, folder, flavor):
    source = (folder/'scalar.c').read_text()
    dims = domains(source)
    log = (folder/'pluto.log').read_text()
    steps = section(log,'tile')
    stem, category = rel.parts[3],rel.parts[0]
    if category == 'fc':
        op = rel.parts[4]
        red = ['n'] if op=='dWeights' else ['k'] if op=='dInput' else ['c']
    elif stem.startswith('bn'):
        red = [d for d in ('n','s','q') if d in dims]
    else:
        red = []
    macs = reduction_statements(folder)
    if not macs:
        return [dict(kernel=str(rel),variant=flavor,statement='no loop reduction',reduction_axes='',
                     reduction_tiles='',output_tiles=pool_tiles(steps,dims),
                     tile_schedule='; '.join(dict.fromkeys(', '.join(v) for v in steps.values())),
                     generated_c=str(folder/'tiled.c'))]
    rows = []
    for number, name in macs:
        scat = steps[number]
        iters, chunks = groups(scat, red, dims)
        full_terms = iters.shape[1]
        max_terms = max(map(len,chunks))
        if category == 'fc':
            shapes, block_desc = native_fc_blocks(rel,folder,scat,dims,red,flavor)
            full = max(4*((a+b)*full_terms+total) for a,b,total in shapes)
            actual = max(4*((a+b)*max_terms+total) for a,b,total in shapes)
            fits_per_pass = min((LIMIT//4-total)//(a+b) for a,b,total in shapes)
            output_tiles = math.ceil(dims['q']/int(block_desc[2:])) if 'q' in dims else math.prod(
                math.ceil(dims[d]/block) for d, block in sizes_output(scat,[d for d in dims if d not in red],dims).items())
        else:
            c = sizes_output(scat, ['c'], dims)['c']
            block_desc = f'c={c}'
            output_tiles = math.ceil(dims['c']/c)
            # Unique FP32 arrays referenced by the single accumulator statement.
            planes, vectors = {'sum': (1,1), 'sq': (1,2), 'd_gamma': (2,1),
                               'd_beta': (1,1), 'S1': (1,1), 'S2': (2,1)}[name]
            full = 4*c*(planes*full_terms+vectors)
            actual = 4*c*(planes*max_terms+vectors)
            fits_per_pass = (LIMIT//(4*c)-vectors)//planes
        minimum = math.ceil(full_terms/fits_per_pass) if fits_per_pass>0 else 'output tile too large'
        rows.append(dict(kernel=str(rel),variant=flavor,statement=name,reduction_axes=' '.join(red),
                         reduction_tiles=len(chunks),term_count=full_terms,output_tile=block_desc,
                         output_tiles=output_tiles,max_tile_bytes=actual,full_reduction_same_output_bytes=full,
                         fits_actual=actual<=LIMIT,fits_full=full<=LIMIT,
                         min_passes_at_2MiB_same_output=minimum,
                         tile_schedule=', '.join(scat),generated_c=str(folder/'tiled.c')))
    return rows

def available(rel, flavors):
    for flavor in flavors:
        if flavor == 'baseline':
            yield ROOT/rel, flavor
        else:
            folder = WORK/'runs'/flavor/rel
            rc = folder/'returncode'
            if rc.exists() and rc.read_text().strip() == '0':
                yield folder,flavor

def dump(name, fields, rows):
    with (WORK/name).open('w') as f:
        writer=csv.DictWriter(f,fieldnames=fields,delimiter='\t',lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)

def main():
    conv = []
    misc = []
    for rel in LAYERS:
        print(rel, flush=True)
        if rel.parts[0]=='conv':
            for folder, flavor in available(rel, ('baseline','reduction_join','inner_join','outer_join')):
                conv.append(conv_row(rel,folder,flavor))
        else:
            for folder, flavor in available(rel, ('baseline','reduction_join','fc_flat_output','bn_guards',
                'bn_flat_uses','bn_guards_lastwriter','bn_flat_uses_lastwriter','bn_guards_candl')):
                misc.extend(generic_rows(rel,folder,flavor))
    dump('convolution_tiles.tsv',list(conv[0]),conv)
    dump('fc_operators_tiles.tsv',list(dict.fromkeys(field for row in misc for field in row)),misc)

if __name__ == '__main__':
    main()
