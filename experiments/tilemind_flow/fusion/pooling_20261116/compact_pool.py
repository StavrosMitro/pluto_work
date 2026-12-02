#!/usr/bin/env python3
"""Retry failed whole-kernel cases with two pure pool assignments/window."""
from pathlib import Path
import concurrent.futures
import importlib.util
import json

HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('experiment',HERE/'run.py')
exp=importlib.util.module_from_spec(spec);spec.loader.exec_module(exp)


def compact(layout):
    y=lambda dy,dx: (f'Y[n][2*py+{dy}][2*px+{dx}][k]' if layout=='NHWC'
                     else f'Y[n][k][2*py+{dy}][2*px+{dx}]')
    a,b,c,d=[y(dy,dx) for dy,dx in [(0,0),(1,0),(0,1),(1,1)]]
    first=lambda x,y:f'(({x})>=({y})?({x}):({y}))'
    value=first(first(a,b),first(c,d))
    winner=f'(({a}>={b} && {a}>={c} && {a}>={d})?0:(({b}>={c} && {b}>={d})?2:({c}>={d}?1:3)))'
    p='P[n][py][px][k]' if layout=='NHWC' else 'P[n][k][py][px]'
    idx=p.replace('P[','PoolIdx[')
    old=exp.pool(layout)[1]
    loops=old.split(' {\n',1)[0]
    return loops+' {\n'+p+'='+value+';\n'+idx+'='+winner+';\n}\n'


def main():
    cases=[]
    for layout in ['NCHW','FLAT']:
        base=exp.OUT/layout/'pluto_fusion_20261116'
        case=json.loads((base/'provenance.json').read_text())
        d=base/'compact_pool';d.mkdir(exist_ok=True)
        code=(base/'input.c').read_text()
        old=exp.pool(layout)[1];assert code.count(old)==1
        (d/'input.c').write_text(code.replace(old,compact(layout)))
        case.update(directory=str(d.relative_to(exp.ROOT)),pluto_directory=str(d.relative_to(exp.ROOT)),
                    pool_form='two pure final assignments; equivalent for the finite FP32 validation domain',
                    original_attempt=str(base.relative_to(exp.ROOT)))
        case.pop('status',None)
        (d/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
        cases.append(case)
    (HERE/'cases_compact.json').write_text(json.dumps(cases,indent=2)+'\n')
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        for case in pool.map(exp.invoke,cases):
            (exp.ROOT/case['directory']/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
    (HERE/'cases_compact.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
