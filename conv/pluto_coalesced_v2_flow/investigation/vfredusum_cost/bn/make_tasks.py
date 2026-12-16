#!/usr/bin/env python3
"""Write out/nonconv/vfredusum/tasks.json: the best BN NCHW kernel per (cell, bitstream) from the audit's qualifying
list (control, same session) and its _nop/_dep twins (same task with the twin source and its hash)."""
import hashlib, json, sys
from pathlib import Path

root, audit = Path(sys.argv[1]), Path(sys.argv[2])
BEST = {('bn1_bn2/fwd/NCHW', 'L2_V1024'): 'm8_banks3', ('bn1_bn2/fwd/NCHW', 'L4_V2048'): 'm8_banks3',
        ('bn1_bn2/bwd/NCHW', 'L2_V1024'): 'm4_banks1', ('bn1_bn2/bwd/NCHW', 'L4_V2048'): 'm4_banks1',
        ('bn3_bn4/fwd/NCHW', 'L2_V1024'): 'm8_banks3', ('bn3_bn4/fwd/NCHW', 'L4_V2048'): 'm4_banks7',
        ('bn3_bn4/bwd/NCHW', 'L2_V1024'): 'm4_banks1', ('bn3_bn4/bwd/NCHW', 'L4_V2048'): 'm4_banks1'}
src = root / 'src/nonconv'
qual = json.loads((audit / 'out/nonconv/qualifying/tasks.json').read_text())
tasks = []
for (cell, tag), variant in sorted(BEST.items()):
    base = [t for t in qual if t['cell'] == cell and t['variant'] == variant and t['bitstream'] == tag]
    assert len(base) == 1, (cell, variant, tag)
    base = base[0]
    tasks.append(dict(base, rule='vfredusum cost: original (control, same session)'))
    for kind in ('nop', 'dep'):
        t = json.loads(json.dumps(base))
        name = base['source'].replace('.c', '_%s.c' % kind)
        del t['hashes'][base['source']]
        t['hashes'][name] = hashlib.sha256((src / name).read_bytes()).hexdigest()
        t.update(variant=variant + '_' + kind, source=name, rule='vfredusum cost: %s twin' % kind)
        tasks.append(t)
out = root / 'out/nonconv/vfredusum'
out.mkdir(parents=True, exist_ok=True)
(out / 'tasks.json').write_text(json.dumps(tasks, indent=1) + '\n')
print(len(tasks), 'tasks')
