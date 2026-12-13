#!/usr/bin/env python3
"""Build the pluto_flow minivggnet fully connected kernels (fc1, fc2, batch 32) for the board, plus a Spike sample.
Runs on coroni (Python 3.6), next to build.py and build_ops.py.

    python3 build_fc.py --src SRC --out OUT [--jobs 15] [--stage fpga|spike|all] [--sample 0.03] [--cells a,b]

SRC is a copy of fc/pluto_flow/minivggnet. 2026-12-07 (user): fc1 and fc2 at batch 32 on every bitstream we measure,
L2_V1024, L4_V2048, L2_V4096 and the noprobes_20261202 builds L2_V2048, L4_V4096, with the conv procedure.
This is build_ops.py (build.py's compiler flags, runtime, link script, blob object, Spike, one binary per variant,
HOST_EXPECTED + DATASETS=1 on the board, the 3% Spike sample with the same seed) with three FC differences:
- the reference is in the harness (check.h), as for the operators. The dump build that makes the dataset-0 blob on
  Spike compiles the harness with -ffp-contract=fast, as build.py compiles the conv scalar.c reference and as the FC
  README asks (bitwise compare with the vfmacc kernels). Board and sample builds keep -ffp-contract=off like every
  other cell; there the harness runs no reference.
- the blob is sizeof RESULT: BATCH x OUT (fwd), IN x OUT (dWeights), BATCH x IN (dInput, both layouts).
- tasks: each maximal VLEN goes to all of its bitstreams, 2048 to L4_V2048 and L2_V2048, 4096 to L2_V4096 and
  L4_V4096 (same rule as the L2_V2048 / L4_V4096 conv runs). VLEN 512 has no bitstream that we run.
The fused cell (fwd_fused_fc_relu) is left out by the chain (--cells), as everywhere (user).
"""
import json, re, sys
from pathlib import Path

import build_ops as B

NEWTAG = {'L4_V2048': 'L2_V2048', 'L2_V4096': 'L4_V4096'}      # same VLEN, extra bitstream


def defines(src, cell):
    return {k: v for k, v in re.findall(r'^#define (\w+)[ \t]*(\S*)', (src / cell / 'harness/check.c').read_text(), re.M)}


def expected_bytes(src, cell):
    d = defines(src, cell); b, i, o = int(d['BATCH']), int(d['IN']), int(d['OUT'])
    return 4 * (b * o if 'FORWARD' in d else i * o if 'DWEIGHTS' in d else b * i)


_objects = B.objects


def objects(src, cell, kernel, mode, out, extra=()):
    if '-DDUMP_EXPECTED' in extra:                    # the reference build only; clang keeps the last -ffp-contract
        extra = list(extra) + ['-ffp-contract=fast']
    return _objects(src, cell, kernel, mode, out, extra)


def main():
    B.expected_bytes, B.objects = expected_bytes, objects
    B.main()
    out = Path(sys.argv[sys.argv.index('--out') + 1])
    stage = sys.argv[sys.argv.index('--stage') + 1] if '--stage' in sys.argv else 'all'
    if stage in ('fpga', 'all'):
        images = json.loads((out / 'images.json').read_text())
        for i in images:
            i['bitstreams'] = list(dict.fromkeys(i['bitstreams'] + [NEWTAG[b] for b in i['bitstreams'] if b in NEWTAG]))
        (out / 'images.json').write_text(json.dumps(images, indent=1))
        tasks = [dict(i, bitstream=b) for i in images for b in i['bitstreams']]
        (out / 'tasks.json').write_text(json.dumps(tasks, indent=1))
        n = {}
        for t in tasks:
            n[t['bitstream']] = n.get(t['bitstream'], 0) + 1
        print('fc: images %d, board tasks %d %s' % (len(images), len(tasks), n), flush=True)


if __name__ == '__main__':
    main()
