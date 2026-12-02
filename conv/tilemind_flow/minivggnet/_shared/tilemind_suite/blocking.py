"""Finite maximal register-block search; independent from execution selection.

All extents describe the retained Pluto point loops. 'v' counts SIMD strips,
not scalar elements. The search never changes a cache tile.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import itertools
import math


def product(values):
    result=1
    for value in values:result*=value
    return result


def useful_lmul(span,vlen,lmul):
    return lmul==1 or vlen//32*(lmul//2)<span


def usage(case,factors,lmul,mode):
    a=product(factors.values())
    reduction=case['vector_kind']=='reduction'
    # dY buffers are reused between strips; the distinct accumulators stay live.
    g=factors.get('k',1) if reduction else 0
    seed=int(reduction)
    if mode=='sp':
        # The horizontal-sum seed reuses an input group after the MACs.
        # Two live input buffers are mandatory, including LMUL=8.
        return dict(accumulator_groups=a,operand_groups=2+g,seed_groups=0,
                    input_groups=2,gradient_groups=g,forward_pipeline=True,
                    registers=(a+2+g)*lmul,seed_reuses_dead_input=True)
    inputs=4 if mode=='sl' and not reduction else 2 if mode=='db' else 1
    pipeline=False
    forward=factors.get('s',1)+1
    if reduction and mode=='sl' and factors.get('c',1)*factors.get('r',1)>=2 and (a+g+forward+seed)*lmul<=32:
        inputs=forward;pipeline=True
    return dict(accumulator_groups=a,operand_groups=inputs+g,seed_groups=seed,
                input_groups=inputs,gradient_groups=g,forward_pipeline=pipeline,
                registers=(a+inputs+g+seed)*lmul)


def tuples(extents,cap):
    axes=tuple(extents)
    def walk(i,factors,used):
        if i==len(axes):
            yield dict(factors);return
        axis=axes[i]
        for u in range(1,min(extents[axis],cap//used)+1):
            factors[axis]=u
            yield from walk(i+1,factors,used*u)
    yield from walk(0,{},1)


def enumerate_blocks(case,extents,lmul,double_buffer=False):
    """Keep every componentwise-maximal feasible tuple, before pass dedup."""
    reduction=case['vector_kind']=='reduction'
    preferred=('sp' if double_buffer else 'sl') if case['layout']!='nhwc' else 'db'
    def feasible(f,mode):
        return not (reduction and mode=='sl' and f.get('s',1)<2) and usage(case,f,lmul,mode)['registers']<=32
    candidates=list(tuples(extents,32//lmul))
    # When the cached-slide schedule cannot fit (notably LMUL=8), output
    # stencils can still slide in place in one operand group. Keep slides
    # before considering a loads-only fallback.
    fallback='sc' if not reduction and case['layout']!='nhwc' else 'ld'
    mode=preferred if double_buffer or any(feasible(f,preferred) for f in candidates) else fallback
    valid=[f for f in candidates if feasible(f,mode)]
    result=[]
    for f in valid:
        extendable=False
        for axis in extents:
            if f[axis]<extents[axis]:
                larger=dict(f);larger[axis]+=1
                if feasible(larger,mode):extendable=True;break
        if not extendable:
            result.append(dict(factors=f,mode=mode,usage=usage(case,f,lmul,mode),
                               passes={a:(extents[a]+u-1)//u for a,u in f.items()}))
    return result


def name(vlen,lmul,case,factors,taps):
    labels=[f'u{axis}{value}' for axis,value in factors.items() if axis!='v']
    labels += [f'u{axis}{value}' for axis,value in taps.items()]
    if case['layout']=='nhwc':labels += [f'up{case["reduction_axes"][-1]}2']
    labels += [f'uv{case["vector_axis"]}{factors["v"]}']
    return f'v{vlen}_m{lmul}_'+ '_'.join(labels)
