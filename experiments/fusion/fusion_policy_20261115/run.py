#!/usr/bin/env python3
"""Compare fusion policies on byte-identical, validated direct FLAT+BN input."""
from pathlib import Path
import importlib.util, json, shutil

ROOT=Path(__file__).resolve().parents[3];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('flat_staged_run',HERE.parent/'flat_staged_bn_20261115/run.py')
flow=importlib.util.module_from_spec(spec);spec.loader.exec_module(flow)


def main():
    old=json.loads((HERE.parent/'flat_staged_bn_20261115/cases_direct.json').read_text())
    cases=[]
    for baseline in old:
        for policy in ['smartfuse','nofuse']:
            d=HERE/baseline['layer']/policy;d.mkdir(parents=True,exist_ok=True)
            source=ROOT/baseline['directory']/'input.c'
            shutil.copyfile(source,d/'input.c')
            assert flow.sha(source)==flow.sha(d/'input.c')
            case=dict(baseline,policy=policy,directory=str(d.relative_to(ROOT)),
                      baseline_directory=baseline['directory'],input_sha256=flow.sha(source))
            (d/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
            flags=[('--'+policy if flag=='--maxfuse' else flag) for flag in flow.FUSION]
            try:
                flow.invoke(d,flags)
                vd=d/'vectorization';vd.mkdir(exist_ok=True)
                (vd/'input.c').write_text(flow.wrap(d/'out.c',baseline['function']))
                (vd/'tile.sizes').write_text((str(flow.vector.ENVELOPE)+'\n')*64)
                flow.invoke(vd,flow.vector.FLAGS)
                case['pluto_status']='completed'
            except RuntimeError as error:
                case['pluto_status']=str(error)
                print(case['pluto_status'],flush=True)
            cases.append(case)
            (HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
