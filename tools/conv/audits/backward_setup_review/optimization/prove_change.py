#!/usr/bin/env python3
"""Compare sampled old/new generator output and catalogue configuration scopes."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/conv/audits/backward_setup_review/optimization'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import ast
from collections import Counter
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import sys

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
HERE = _ws.resource(_workspace_root / 'tools/conv/audits/backward_setup_review/optimization')
BEFORE = _ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/before')
sys.path[:0] = [str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')), str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')), str(ROOT)]
# Bind dInput's prepare before the IR module adds its own search directory.
import prepare
import unroll_kernels as dw
import rvv_lower
import pool_emit
from format_rvv import ASM, STR


def module(name, relative):
    spec = importlib.util.spec_from_file_location(name, _ws.resource(BEFORE/relative))
    value = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(value)
    return value


def effects(source):
    result = []
    for match in ASM.finditer(source):
        template = ''.join(ast.literal_eval(s) for s in re.findall(STR, match[1]))
        if template.startswith('vsetvli'):
            continue
        result.append((template, re.sub(r'\s+', '', match[2])))
    return result


def compare(label, old, new):
    assert effects(old) == effects(new), label
    loops = lambda source: [re.sub(r'\s+', '', line) for line in source.splitlines()
                            if line.strip().startswith('for (') or line.strip().startswith('for(')]
    assert loops(old) == loops(new), label
    return dict(label=label, non_configuration_asm_statements=len(effects(new)),
                loop_headers_unchanged=True, all_other_asm_templates_and_constraints_unchanged=True,
                old_vset_sites=old.count('vsetvli'), new_vset_sites=new.count('vsetvli'))


def main():
    old_dw = module('before_dw_unroll', 'dweights/unroll_kernels.py')
    old_lower = module('before_dw_lower', 'dweights/rvv_lower.py')
    old_di = module('before_di_schedule', 'dinput/rvv_schedule.py')
    rows = json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/pilot_summary.json')).read_text())['results']
    scalar = json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/summary.json')).read_text())['results']
    metadata = {r['output']:r for r in scalar}
    proofs = []
    for row in rows:
        args = (_ws.resource(ROOT/row['source']), metadata[row['source']], row['lmul'], row['factors'], row['reduction_unroll_n'])
        old = old_dw.generate(*args)[0]
        new = dw.generate(*args)[0]
        assert new==(_ws.resource(_ws.resource(ROOT/row['directory'])/'rvv.c')).read_text()
        proofs.append(compare('dW '+row['group']+'/'+row['name'], old, new))
    baseline = json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_batch_only/summary.json')).read_text())['results']
    for layout in ('nchw', 'nhwc'):
        row = next(r for r in baseline if r['sampled'] and r['layout']==layout)
        info = row['lowering']
        args = (_ws.resource(ROOT/row['source']), metadata[row['source']], info['lmul'], info['unroll_s'], info['mode'])
        new=rvv_lower.generate(*args)[0]
        assert new==(_ws.resource(_ws.resource(ROOT/row['directory'])/'rvv.c')).read_text()
        proofs.append(compare('baseline '+row['group']+'/'+row['name'], old_lower.generate(*args)[0], new))
    specimens = json.loads((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production_validation/specimens.json')).read_text())
    for row in specimens:
        args = (_ws.resource(ROOT/row['source']), row['metadata'], row['lmul'], row['lowering_factors'], row['mode'])
        with pool_emit.fast_substitution():
            old = old_di.generate(*args)[0]
        new = pool_emit.generate(*args)[0]
        produced=_ws.resource(_ws.resource(_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production')/row['group'])/row['name'])/'rvv.c')
        assert pool_emit.linked_source(new,row['function'])==produced.read_text()
        proofs.append(compare('dInput '+row['group']+'/'+row['name'], old, new))
    counts = Counter()
    flat_unchanged = Counter()
    for family, path, old_path, field in (
            ('dW', _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/summary.json'), _ws.resource(BEFORE/'dweights/rvv_unrolled/summary.json'), 'results'),
            ('baseline', _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_batch_only/summary.json'), _ws.resource(BEFORE/'dweights/rvv_batch_only/summary.json'), 'results'),
            ('dInput', _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/fpga_batch_only/production/manifest.json'), _ws.resource(BEFORE/'dinput/fpga_batch_only/production/manifest.json'), 'results')):
        rows = json.loads(path.read_text())[field]
        old = {(r['group'],r['name']):r for r in json.loads(old_path.read_text())[field]}
        for row in rows:
            file = _ws.resource(_ws.resource(ROOT/row['directory'])/'rvv.c')
            text = file.read_text()
            invariant = row['lowering'].get('invariant_vl',False)
            layout = row['group'].split('_')[0]
            if layout!='flat':
                assert invariant and text.count('vsetvli')==1, file
                counts[family] += 1
            else:
                assert hashlib.sha256(file.read_bytes()).hexdigest() == old[(row['group'],row['name'])]['artifacts']['rvv.c'], file
                flat_unchanged[family] += 1
    report = dict(complete=True, sampled_generator_comparisons=proofs,
                  hoisted_sources=dict(counts), byte_identical_flat_sources=dict(flat_unchanged),
                  fpga_access=False, floating_point_mac_order_changed=False)
    (_ws.resource(_workspace_root / 'results/conv/backward_setup_review/optimization/source_proof.json')).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps({k:v for k,v in report.items() if k!='sampled_generator_comparisons'},indent=2))


if __name__=='__main__':
    main()
