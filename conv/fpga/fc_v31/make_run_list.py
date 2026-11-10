#!/usr/bin/env python3
"""Board run list of the fc_v31 images, with the rule of fc/make_run_list.py:
a variant runs on a bitstream only when VLMAX = VLEN/32 * LMUL divides NV
(100% VL usage). Writes run_list.csv next to this file; fc/run_list.csv is
not touched. For comparison the same rule applied to the reference runs is
written to run_list_reference.csv.
"""
import csv, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
FC = os.path.join(HERE, '..', '..', '..', 'fc')
sys.path.insert(0, FC)
from make_run_list import BITSTREAMS  # noqa: E402

SETS = {'run_list.csv': [('fwd_v31_pet', 512), ('dw_v31_pet', 512), ('dw_v31_rar', 512)],
        'run_list_reference.csv': [('fwd_auto_pet', 512), ('dw_auto_pet', 512), ('dw_auto_rar', 32)]}

for out, runs in SETS.items():
    rows = []
    for run, nv in runs:
        for v in csv.DictReader(open(os.path.join(FC, run, 'unrolled', 'variants.csv'))):
            for bs, vlen in BITSTREAMS:
                vlmax = vlen // 32 * int(v['LMUL'])
                if nv % vlmax == 0:
                    rows.append(dict(bitstream=bs, VLEN=vlen, run=run, NV=nv, variant=v['variant'],
                                     LMUL=v['LMUL'], U=v['U'], VLMAX=vlmax, strips=nv // vlmax))
    with open(os.path.join(HERE, out), 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    per = {}
    for r in rows:
        per[(r['run'], r['bitstream'])] = per.get((r['run'], r['bitstream']), 0) + 1
    print(out, len(rows), 'rows;', ', '.join(f'{k[0]}@{k[1]}={v}' for k, v in sorted(per.items())
                                            if k[1] in ('L2_V1024', 'L4_V2048')))
