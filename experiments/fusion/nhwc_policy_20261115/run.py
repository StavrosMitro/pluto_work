#!/usr/bin/env python3
"""NHWC fusion policies: inspect first outputs only, no second Pluto pass."""
from pathlib import Path
import importlib.util,json,shutil
ROOT=Path(__file__).resolve().parents[3];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('flow',HERE.parent/'flat_staged_bn_20261115/run.py')
flow=importlib.util.module_from_spec(spec);spec.loader.exec_module(flow)


def main():
    old=json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())
    cases=[]
    for baseline in old:
        if baseline['layout']!='NHWC':continue
        for policy in ['smartfuse','typedfuse','hybridfuse']:
            d=HERE/baseline['layer']/policy;d.mkdir(parents=True,exist_ok=True)
            source=ROOT/baseline['directory']/'input.c';shutil.copyfile(source,d/'input.c')
            c=dict(baseline,directory=str(d.relative_to(ROOT)),policy=policy,
                   baseline_directory=baseline['directory'],input_sha256=flow.sha(source))
            (d/'provenance.json').write_text(json.dumps(c,indent=2)+'\n')
            glpk=policy!='smartfuse';pluto=Path.home()/('pluto_glpk/polycc' if glpk else 'pluto/polycc')
            flags=[('--'+policy if f=='--maxfuse' else f) for f in flow.FUSION]+(['--glpk'] if glpk else [])
            try:
                flow.invoke(d,flags,pluto);c['status']='generated'
            except RuntimeError as e:
                c['status']=str(e);print(c['status'],flush=True)
            cases.append(c);(HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
