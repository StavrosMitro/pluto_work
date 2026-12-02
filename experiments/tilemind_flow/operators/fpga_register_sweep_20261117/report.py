#!/usr/bin/env python3
"""Refresh navigable sources and honest live FPGA status; never infer PASS."""
import collections
import csv
import json
from pathlib import Path
import sweep as s

def refresh():
 entries=json.loads((s.HERE/'candidates.json').read_text());cases=s.cases();root=s.DEST;root.mkdir(exist_ok=True)
 groups={}
 for e in entries:groups.setdefault(e['source_sha256'],[]).append(e)
 fields=['case','kind','vlen','lmul','factors','peak_registers','source','source_sha256','host','host_sha256']
 with (root/'INDEX.csv').open('w',newline='') as f:
  writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader()
  for e in entries:writer.writerow({key:json.dumps(e[key],sort_keys=True) if key=='factors' else e[key] for key in fields})
 text=['# Standalone tiled operators: simple και register-blocked RVV','',
 'Το `simple.c` είναι χωρίς unroll. Τα `unroll_*/kernel.c` χρησιμοποιούν vector assembly και πραγματικά ανεξάρτητα outputs/seeds σε registers. Το `host_model.c` είναι μόνο μοντέλο ελέγχου, όχι RVV παραγωγής.','',
 'Πλήρης κατάλογος: [INDEX.csv](INDEX.csv). Περιλαμβάνει κάθε ενεργό profile, LMUL, factors, peak physical VR και SHA256. Τα byte-identical BN layers μοιράζονται unroll sources ως ρητά aliases. Αρχεία παλαιότερων προσωρινών επιλογών εκτός INDEX.csv δεν συμμετέχουν.','',
 'Οι επαληθεύσεις και η ζωντανή FPGA κατάσταση βρίσκονται στο `experiments/tilemind_flow/operators/fpga_register_sweep_20261117/README.md` και `results/tilemind_flow/operators/fpga_register_sweep_20261117/LIVE.json`. Ένα source/Spike PASS δεν σημαίνει FPGA PASS.','',
 '| Kernel | Simple VLEN512, m1 | Unroll παράδειγμα |','|---|---|---|']
 for row in cases:
  selected=[e for e in entries if e['case']==row['identity']]
  simple=next(e for e in selected if e['kind']=='simple' and e['vlen']==512)
  unroll=next((e for e in selected if e['kind']=='unroll' and e['vlen']==512 and e['lmul']==1),None)
  relative=lambda e:Path(s.ROOT/e['source']).relative_to(root).as_posix()
  text.append('| '+row['identity']+' | [simple.c]('+relative(simple)+') | '+('[kernel.c]('+relative(unroll)+')' if unroll else '—')+' |')
 (root/'README.md').write_text('\n'.join(text)+'\n')
 summary=dict(profiles=len(entries),byte_unique_sources=len(groups),simple_sources=len({e['source_sha256'] for e in entries if e['kind']=='simple'}),unroll_sources=len({e['source_sha256'] for e in entries if e['kind']=='unroll'}),fpga={})
 for name in ('board_pilot','board_simple','board_diagnostic','board_diagnostic_v2','board_vector_div_probe','board_unroll','board_softmax_ce','board_softmax_ce_phase_diagnostic','board_softmax_ce_v2'):
  folder=s.HERE/name
  if not folder.exists():continue
  status=json.loads((folder/'status.json').read_text()) if (folder/'status.json').exists() else {}
  results=[json.loads(p.read_text()) for p in sorted(folder.glob('g*/FINAL.json'))]
  summary['fpga'][name]=dict(status=status,completed=len(results),outcomes=dict(collections.Counter(r['result'] for r in results)),measurements=str((folder/'measurements.csv').relative_to(s.ROOT)))
 host=s.RESULTS/'HOST_CHECKS.json'
 if host.exists():
  record=json.loads(host.read_text());summary['native']=dict(passed=record['passed'],total=record['total'],datasets=record['datasets'])
 s.save(s.RESULTS/'LIVE.json',summary)
 print(json.dumps({key:summary[key] for key in ('profiles','byte_unique_sources','simple_sources','unroll_sources','native')},indent=2))
 for name,value in summary['fpga'].items():print(name,value['completed'],value['outcomes'],value['status'].get('phase'))
if __name__=='__main__':refresh()
