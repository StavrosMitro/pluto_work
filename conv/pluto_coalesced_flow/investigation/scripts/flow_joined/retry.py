from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import math
import re
import shlex
import subprocess
from sweep import LAYERS, ROOT, WORK, prepare

def flat_fc(source, axes):
    width = axes[1][1]
    matches = re.findall(r'(?m)^\s*(\w+)\[\(q / \d+\)\]\[\(q % \d+\)\]\s*[+]?=', source)
    for name in set(matches):
        source, count = re.subn(rf'\b{name}\[\(q / {width}\)\]\[\(q % {width}\)\]', f'{name}[q]', source)
        assert count >= 1, (name, count)
        source, count = re.subn(rf'\b{name}\[{axes[0][1]}\]\[{width}\]', f'{name}[{math.prod(n for _,n in axes)}]', source)
        assert count == 1, (name, count)
    assert matches
    return source

def bn_guards(source, axes):
    width = axes[1][1]
    source = source.replace(f'(q / {width}) == 0 && (q % {width}) == 0', 'q == 0')
    source = source.replace(f'(q / {width}) == N - 1 && (q % {width}) == S - 1', 'q == M - 1')
    return source

def bn_flat_uses(source, axes, layout):
    source = bn_guards(source, axes)
    width = axes[1][1]
    if layout == 'NHWC':
        source = re.sub(rf'\[\(q / {width}\)\]\[\(q % {width}\)\]\[c\]', '[q][c]', source)
        source = source.replace('[restrict N][S][C]', '[restrict M][C]')
    else:
        source = re.sub(rf'\[\(q / {width}\)\]\[c\]\[\(q % {width}\)\]',
                        f'[q + (C - 1) * {width} * (q / {width}) + c * {width}]', source)
        source = source.replace('[restrict N][C][S]', '[restrict (M*C)]')
    return source

def job_for(rel, flavor):
    old = WORK / "runs" / flavor / rel / "returncode"
    if old.exists():
        return
    folder, command = prepare(rel, flavor)
    src = folder / 'scalar.c'
    import json
    axes = json.loads((folder / 'joined_axes.json').read_text())
    source = src.read_text()
    if flavor == 'fc_flat_output':
        source = flat_fc(source, axes)
    elif flavor in ('bn_guards', 'bn_guards_lastwriter', 'bn_guards_candl'):
        source = bn_guards(source, axes)
    elif flavor in ('bn_flat_uses', 'bn_flat_uses_lastwriter'):
        source = bn_flat_uses(source, axes, rel.name)
    if flavor.endswith('_lastwriter'):
        command.insert(-2, '--lastwriter')
    if flavor.endswith('_candl'):
        command.insert(-2, '--candldep')
    src.write_text(source)
    (folder / 'command.txt').write_text(shlex.join(command) + '\n')
    with (folder / 'pluto.log').open('w') as log:
        try:
            rc = subprocess.run(command, cwd=folder, stdout=log, stderr=subprocess.STDOUT, timeout=100).returncode
        except subprocess.TimeoutExpired:
            rc = 124
    (folder / 'returncode').write_text(f'{rc}\n')
    print(f'{flavor}\t{rel}\t{rc}', flush=True)

if __name__ == '__main__':
    jobs = []
    for rel in LAYERS:
        if rel.parts[0] == 'fc':
            jobs.append((rel, 'fc_flat_output'))
        elif rel.parts[0] == 'operators' and rel.parts[3] in ('bn1_bn2', 'bn3_bn4'):
            jobs += [(rel, f) for f in ('bn_guards','bn_flat_uses','bn_guards_lastwriter','bn_flat_uses_lastwriter','bn_guards_candl')]
        elif rel.parts[0] == 'conv' and rel.parts[4] != 'dWeights_reduction_flat':
            jobs.append((rel, 'inner_join'))
    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(lambda p: job_for(*p), jobs))
