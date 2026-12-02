#!/usr/bin/env python3
"""Start with NCHW: typed/hybrid fusion using the existing GLPK build."""
from pathlib import Path
import argparse,importlib.util,json,shutil
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('staged_flow',HERE.parent/'flat_staged_bn_20261115/run.py')
flow=importlib.util.module_from_spec(spec);spec.loader.exec_module(flow)


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--policies',nargs='+',choices=['typedfuse','hybridfuse','smartfuse'],default=['typedfuse','hybridfuse'])
    args=parser.parse_args()
    cases=[]
    original=json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())
    for old in original:
        if old['layout']!='NCHW':continue
        for policy in args.policies:
            d=HERE/old['layer']/policy;d.mkdir(parents=True,exist_ok=True)
            source=ROOT/old['directory']/'input.c';shutil.copyfile(source,d/'input.c')
            c=dict(old,directory=str(d.relative_to(ROOT)),policy=policy,
                   baseline_directory=old['directory'],input_sha256=flow.sha(source))
            (d/'provenance.json').write_text(json.dumps(c,indent=2)+'\n')
            try:
                glpk=policy!='smartfuse';pluto=Path.home()/('pluto_glpk/polycc' if glpk else 'pluto/polycc')
                flags=[('--'+policy if f=='--maxfuse' else f) for f in flow.FUSION]+(['--glpk'] if glpk else [])
                flow.invoke(d,flags,pluto)
                vd=d/'vectorization';vd.mkdir(exist_ok=True)
                (vd/'input.c').write_text(flow.wrap(d/'out.c','forward_relu_bn'))
                (vd/'tile.sizes').write_text((str(flow.vector.ENVELOPE)+'\n')*64)
                flow.invoke(vd,flow.vector.FLAGS+(['--glpk'] if glpk else []),pluto)
                c['pluto_status']='completed'
            except RuntimeError as e:
                c['pluto_status']=str(e);print(c['pluto_status'],flush=True)
            cases.append(c);(HERE/('cases_smart.json' if args.policies==['smartfuse'] else 'cases.json')).write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
