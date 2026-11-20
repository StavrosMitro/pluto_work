#!/usr/bin/env python3
"""Affine Pluto flow with an explicit supplemental gather-LUT footprint.

Cache selection only: a marked scalar axis is not yet the flattened RVV
feature width C*R*S. No VLEN/LMUL matrix selection is claimed here.
"""
import argparse
import json
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[5]
sys.path.insert(0,str(ROOT/'tools/tilemind'))
import sympy as sp
from probe import probe
from frontend import prepare_probe, parameters, reference_optimum, write_run, sha
from flow import tile
from solve import solve


def add_lut(model, contract):
    """Count LUT[h,w,c,r,s] once; it is shared across n and k.

    Original affine loop extents/coordinates come from the retained probe,
    not from assumed order or an imposed TN. Each LUT dimension is either a
    real band tile width or its full untiled extent.
    """
    mapping=model['generated_to_original']
    original={original:generated for generated,original in mapping.items()}
    if set(('h','w','c','r','s'))-set(original):
        raise ValueError('Missing feature/spatial axes in retained schedule')
    terms={}
    for axis in ('h','w','c','r','s'):
        generated=original[axis]
        terms[axis]=(sp.Symbol(f'd{model["band"].index(generated)}_b0_tile')
                     if generated in model['band'] else model['extents'][generated])
    lut=sp.expand(4*sp.prod(terms.values()))
    expected=contract['lut']['bytes']
    full={sp.Symbol(f'd{i}_b0_tile'):model['extents'][v] for i,v in enumerate(model['band'])}
    if int(lut.subs(full))!=expected:
        raise ValueError('LUT geometry differs from scalar input contract')
    model['footprints']['offsets_u32']=str(lut)
    model['footprint_expression']=str(sp.expand(sum(sp.sympify(v) for v in model['footprints'].values())))
    model['supplemental_arrays']={'offsets_u32':{
        'shape':contract['lut']['shape'],'element_bytes':4,
        'logical_access':'offsets[h][w][c][r][s]',
        'shared_axes':['n','k'],'footprint_expression':str(lut),
        'reason':'actual indexed lowering reads LUT; not an affine activation array'}}
    model['tn_policy']='selected by TileMind if n is in the actual Pluto band; otherwise full N'
    model['reference']=reference_optimum(model,1000000)
    return model


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--reference',type=Path,required=True)
    p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--pluto',type=Path,default=Path.home()/'pluto/polycc')
    p.add_argument('--cache-bytes',type=int,default=2097152)
    args=p.parse_args()
    reference=args.reference.resolve(); target=args.out_dir.resolve()
    contract=json.loads((reference/'contract.json').read_text())
    if sha(reference/'input.c')!=contract['source_sha256']:
        raise ValueError('Scalar input differs from its contract')
    target.mkdir(parents=True,exist_ok=False)
    probe(reference/'input.c',target/'probe',pluto=args.pluto.resolve())
    model,_,artifacts=prepare_probe(target/'probe',cache_bytes=args.cache_bytes,
                                   reserve_fraction=0,vector_policy='none',max_combinations=1000000)
    add_lut(model,contract)
    model['lut_adapter_sha256']=sha(Path(__file__))
    model['source_contract_sha256']=sha(reference/'contract.json')
    write_run(target/'tilemind',model,parameters(model),artifacts)
    chosen=solve(target/'tilemind',export_candidates=True)
    applied=tile(target/'pluto',model,chosen,args.pluto.resolve(),90)
    widths={axis:model['extents'][axis] for axis in model['extents']}
    widths.update(dict(zip(model['band'],chosen['tiles'])))
    by_original={original:widths[axis] for axis,original in model['generated_to_original'].items()}
    values={sp.Symbol(f'd{i}_b0_tile'):t for i,t in enumerate(chosen['tiles'])}
    report=dict(applied,tiles_original=by_original,TN=by_original['n'],
                footprint_bytes=chosen['footprint_bytes'],budget_bytes=model['budget_bytes'],
                footprint_by_array={name:int(sp.sympify(expr).subs(values))
                                    for name,expr in model['footprints'].items()},
                source_contract_sha256=model['source_contract_sha256'],
                lut_adapter_sha256=model['lut_adapter_sha256'],
                cache_selection_only=True,rvv_feature_axis_not_selected=True)
    (target/'result.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))

if __name__=='__main__':main()
