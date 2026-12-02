#!/usr/bin/env python3
"""One same-input NHWC maxfuse control with the installed GLPK build."""
from pathlib import Path
import importlib.util
import json
import shutil
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('experiment',HERE/'run.py')
exp=importlib.util.module_from_spec(spec);spec.loader.exec_module(exp)

base=exp.OUT/'NHWC/pluto_fusion_20261116'
case=json.loads((base/'provenance.json').read_text())
d=base/'glpk/bn_pool';d.mkdir(parents=True,exist_ok=True)
shutil.copyfile(base/'bn_pool/input.c',d/'input.c')
shutil.copyfile(base/'input.c',d.parent/'input.c')
case.update(directory=str(d.parent.relative_to(exp.ROOT)),pluto_directory=str(d.relative_to(exp.ROOT)),
            solver='glpk',cpu_limit=60,original_attempt=str(base.relative_to(exp.ROOT)),
            comparison='byte-identical BN+pool input; same maxfuse policy, different installed solver/build')
case=exp.invoke(case)
(d.parent/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
(HERE/'cases_glpk.json').write_text(json.dumps([case],indent=2)+'\n')
