#!/usr/bin/env python3
"""Compare captured RB cycles before/after eliminating duplicate bias loads."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from collections import defaultdict
import csv
from pathlib import Path
from statistics import median

OUT=_ws.resource(_workspace_root / 'experiments/fpga/results')

def read(name):
    with (_ws.resource(OUT/name)).open() as f:return list(csv.DictReader(f))

def main():
    old={(r['bitstream'],r['variant'],r['kernel']):r for r in read('bias_copy_baseline_20261016.csv')}
    rows=[]
    for r in read('latest_kernel_measurements.csv'):
        key=r['bitstream'],r['variant'],r['kernel'];before=old.get(key)
        if not before or r['binary_md5']==before['binary_md5'] or r['result']!='PASS' or before['result']!='PASS':continue
        a=sum(int(before['cycles_data'+d]) for d in ('0','1'))/2
        b=sum(int(r['cycles_data'+d]) for d in ('0','1'))/2
        rows.append(dict(bitstream=key[0],binary=key[1],kernel=key[2],old_data0=before['cycles_data0'],old_data1=before['cycles_data1'],new_data0=r['cycles_data0'],new_data1=r['cycles_data1'],fewer_cycles_percent=100*(1-_ws.resource(b/a)),speedup=_ws.resource(a/b),old_binary_md5=before['binary_md5'],new_binary_md5=r['binary_md5'],new_source=r['source_file']))
    if not rows:raise RuntimeError('No matching new measurements')
    with (_ws.resource(OUT/'bias_copy_comparison.csv')).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    groups=defaultdict(list)
    for r in rows:groups[r['bitstream'],r['binary'].split('_B')[0]].append(r)
    text=['# NCHWc: αποφυγή επαναλαμβανόμενων bias loads','','Ίδιο kernel, LMUL, block και bitstream πριν/μετά. Μέσος κύκλων των δύο datasets.',
          'Μία vector φόρτωση ανά διαφορετικό bias vector και vmv.v.v στα υπόλοιπα sums. Δεν αλλάζει η σειρά reduction.',
          'Οι ήδη μετρημένες ld διατηρούνται· τα υπόλοιπα νέα NCHWc runs περιλαμβάνουν μόνο db κατόπιν επιλογής χρήστη.',
          'Οι μικρές διαφορές μίας λήψης δεν αποδεικνύουν στατιστικά σημαντικό κέρδος. Δεν εξηγούν από μόνες τους τις διαφορές μεταξύ dataflows.','',
          f'Συγκρίνονται {len(rows)} PASS kernels. Διάμεση μείωση κύκλων: {median(r["fewer_cycles_percent"] for r in rows):.3f}%.','',
          '| Bitstream | Layer | Πλήθος | Γρηγορότερα | Διάμεση μείωση κύκλων |','|---|---|---:|---:|---:|']
    for (tag,binary),rs in sorted(groups.items()):
        text.append(f'| {tag} | {binary} | {len(rs)} | {sum(r["fewer_cycles_percent"]>0 for r in rs)} | {median(r["fewer_cycles_percent"] for r in rs):.3f}% |')
    text+=['','[Όλα τα ζεύγη και MD5](bias_copy_comparison.csv).','']
    (_ws.resource(OUT/'BIAS_COPY_COMPARISON.md')).write_text('\n'.join(text))
    print('Compared',len(rows),'PASS kernels')

if __name__=='__main__':main()
