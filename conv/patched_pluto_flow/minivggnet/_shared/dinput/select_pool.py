#!/usr/bin/env python3
"""Recompute accepted dInput RVV combinations from corrected unskewed tiles."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
import itertools
import json
import math
from collections import Counter
from fractions import Fraction
from pathlib import Path
import re
import prepare as base
TEMPS={'ld':1,'sl':4,'db':2}
UK=(1,2,3,4,8)

def coverage(extent,tile,factor):
    whole,tail=divmod(extent,tile)
    return Fraction(whole*(tile//factor*factor)+tail//factor*factor,extent)

OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue')


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def select(scalar_root=None, output_root=None, prefer_slides=False):
    scalar_root=base.TILED if scalar_root is None else _ws.resource(Path(scalar_root))
    output_root=OUT if output_root is None else _ws.resource(Path(output_root))
    scalar = json.loads((_ws.resource(scalar_root/'summary.json')).read_text())
    assert scalar['complete'] and len(scalar['results']) == 18
    tags = {}
    for path in sorted(_ws.glob_paths(_ws.resource(base.ROOT/'fpga/bitstreams'), '*.bit')):
        m = re.search(r'(L\d+_V(\d+))_',path.name)
        if m:
            tags[m[1]] = int(m[2])
    assert len(tags) == 6
    rows, groups = [], []
    rejected = Counter()
    for meta in scalar['results']:
        assert meta['mode'] == 'noskew'
        layout,shape = meta['layout'],meta['shape']
        sizes = {t['schedule_coordinate']:t['size'] for b in meta.get('tile_bands',meta.get('automatic_tile_bands')) for t in b['tiles']}
        n = shape['N']; group = f"{layout}_{meta['layer']}_n{n}"
        axes = ['n','c'] if layout == 'flat' else ['n','c','h'] if layout == 'nchw' else ['n','h','w']
        extents = dict(n=n,c=shape['C'],h=shape['P'],w=shape['Q'])
        vector_axis = 't' if layout == 'flat' else 'w' if layout == 'nchw' else 'c'
        vector_extent = shape['P']*(shape['Q']+2) if layout == 'flat' else shape['Q'] if layout == 'nchw' else shape['C']
        max_avl = min(vector_extent,sizes[vector_axis])
        source = _ws.resource(_ws.resource(scalar_root/group)/'out.c')
        metadata = _ws.resource(source.with_name('metadata.json'))
        start = len(rows)

        def eligible(m):
            return [tag for tag,v in tags.items() if m == 1 or v//32*(m//2) < max_avl]

        def add(m,mode,factors,control=None):
            if not eligible(m): return
            count = math.prod(factors[a] for a in axes)
            registers = (count+TEMPS[mode])*m
            name = 'c_'+''.join(a+str(factors[a]) for a in axes)+'k'+str(factors['k'])+f'_m{m}_{mode}'
            if registers > 32 or any(r['name'] == name for r in rows[start:]): return
            share = math.prod(coverage(extents[a],sizes[a],factors[a]) for a in axes)
            rows.append(dict(group=group,name=name,kind='custom',policy='noskew',
                layout=layout,layer=meta['layer'],batch=n,lmul=m,mode=mode,
                factors=factors,lowering_factors=dict(factors,r=1,s=1),pluto_factor=None,
                source=str(_ws.relative(source, base.ROOT)),source_sha256=sha(source),
                baseline_metadata=str(_ws.relative(metadata, base.ROOT)),
                accumulator_vectors=count,registers=registers,max_avl=max_avl,
                eligible_tags=eligible(m),control=bool(control),control_reason=control,
                output_main_coverage=dict(numerator=share.numerator,denominator=share.denominator,fraction=float(share)),
                reduction_stage='joint output-block / Uk sweep',cache_tiles=sizes))

        for mode in (('db',) if layout == 'nhwc' else ('ld','sl')):
            for m in (1,2,4,8):
                if not eligible(m):
                    rejected['mode_lmul_no_vl_gain'] += 1; continue
                cap = 32//m-TEMPS[mode]
                if cap < 1:
                    rejected['mode_lmul_no_accumulators'] += 1; continue
                values = []
                for v in itertools.product(*(range(1,min(cap,extents[a],sizes[a],2 if a=='n' else cap)+1) for a in axes)):
                    if not 28 <= (math.prod(v)+TEMPS[mode])*m <= 32:
                        rejected['output_tuple_register_occupancy'] += 1; continue
                    share = math.prod(coverage(extents[a],sizes[a],u) for a,u in zip(axes,v))
                    if share < Fraction(3,4):
                        rejected['output_tuple_main_coverage'] += 1; continue
                    factors = dict(n=1,c=1,h=1,w=1,k=1,r=3,s=3)
                    factors.update(zip(axes,v));values.append(factors)
                    for k in UK:
                        if k <= min(shape['K'],sizes['k']):
                            add(m,mode,dict(factors,k=k))
                if layout == 'nhwc' and values and not any(r['control_reason']=='matched_ld' for r in rows[start:]):
                    factors = min(values,key=lambda f:(math.prod(f[a] for a in axes),tuple(f[a] for a in axes)))
                    add(m,'ld',factors,'matched_ld')
        primary = 'db' if layout == 'nhwc' else 'sl'
        for mode in ('ld',primary):
            add(1,mode,dict(n=1,c=1,h=1,w=1,k=1,r=3,s=3),'small_baseline')
        mains = [r for r in rows[start:] if not r['control'] and r['factors']['k']==1]
        if mains and shape['K'] <= sizes['k']:
            r = min(mains,key=lambda r:(r['accumulator_vectors'],-r['output_main_coverage']['fraction'],r['name']))
            add(r['lmul'],r['mode'],dict(r['factors'],k=shape['K']),'full_channel_unroll')
        choices = []
        for mode in (('db',) if layout == 'nhwc' else ('sl','ld')):
            for m in (1,2,4,8):
                cap = 32//m-TEMPS[mode]
                if not eligible(m) or cap < 4: continue
                for v in itertools.product(*(range(1,min(cap,extents[a],sizes[a])+1) if a!='n' else (4,) for a in axes)):
                    if not 28 <= (math.prod(v)+TEMPS[mode])*m <= 32: continue
                    share = math.prod(coverage(extents[a],sizes[a],u) for a,u in zip(axes,v))
                    if share >= Fraction(3,4):
                        factors = dict(n=1,c=1,h=1,w=1,k=1,r=3,s=3);factors.update(zip(axes,v))
                        choices.append((m,mode,factors,share))
        if choices:
            m,mode,factors,_ = min(choices,key=lambda x:(-x[3],math.prod(x[2][a] for a in axes),x[0],str(x[2])))
            add(m,mode,factors,'batch_unroll_4')
        if prefer_slides and layout!='nhwc':
            sliding_lmuls={r['lmul'] for r in rows[start:] if r['mode']=='sl'}
            retained=[r for r in rows[start:] if not (r['mode']=='ld' and r['lmul'] in sliding_lmuls)]
            rejected['ld_removed_slides_available'] += len(rows[start:])-len(retained)
            rows[start:]=retained
        selected = rows[start:]
        assert any(not r['control'] for r in selected),group
        groups.append(dict(group=group,kernels=len(selected),main=sum(not r['control'] for r in selected),
                           controls=sum(r['control'] for r in selected),max_avl=max_avl))
    assert len({(r['group'],r['name']) for r in rows}) == len(rows)
    assert all(r['control'] or (28<=r['registers']<=32 and r['factors']['n'] in (1,2)
               and r['factors']['k'] in UK and r['factors']['r']==r['factors']['s']==3
               and r['output_main_coverage']['fraction']>=.75) for r in rows)
    return dict(prepared=True,sources_generated=False,compiled=False,fpga_run=False,
                policy=str(_ws.relative(_ws.resource(output_root/'SWEEP_RULES.md'), base.ROOT)),policy_sha256=sha(_ws.resource(output_root/'SWEEP_RULES.md')),
                tags=tags,kernels=len(rows),main_kernels=sum(g['main'] for g in groups),
                controls=sum(g['controls'] for g in groups),groups=groups,rows=rows,
                rejection_counts=dict(rejected),scalar_manifest_sha256=sha(_ws.resource(scalar_root/'summary.json')),
                selector_sha256=sha(_ws.resource(Path(__file__))),skewed_controls=False)

