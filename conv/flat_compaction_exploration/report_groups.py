"""Rebuild timeout configuration report from immutable group sources and UART logs."""
import pathlib,json,csv,re
Q=pathlib.Path(__file__).resolve().parent/'group_sweep'
def refresh():
 rows=[]
 for p in sorted(Q.glob('g*/board_run/status.json')):
  d=json.loads(p.read_text())
  if d.get('result')!='TIMEOUT':continue
  folder=p.parent.parent; sources=json.loads((folder/'source_rows.json').read_text())
  log=(p.parent/'result.txt').read_text() if (p.parent/'result.txt').exists() else ''
  began=set(map(int,re.findall(r'^BEGIN kernel=(\d+)',log,re.M)))
  completed={int(m[0]):int(m[1]) for m in re.findall(r'^RESULT kernel=(\d+) data=\d+ total=\d+ outputs=\d+ bad=(\d+)',log,re.M)}
  for i,r in enumerate(sources):
   state=('PASS' if completed[i]==0 else 'NUMERIC_FAIL') if i in completed else 'STARTED_NO_RESULT' if i in began else 'NOT_REACHED'
   rows.append(dict(binary=folder.name,bitstream=r['bitstream'],case=r['case'],index=i,variant=r['variant'],lmul=r['lmul'],factors=json.dumps(r.get('factors',{}),sort_keys=True),kernel_status=state,group_status='TIMEOUT',source=r['source'],rvv_sha256=r['rvv_sha256'],log=str((p.parent/'result.txt').relative_to(Q))))
 with (Q/'TIMEOUT_CONFIGURATIONS.csv').open('w') as f:
  fields=list(rows[0]) if rows else ['binary','bitstream','case','index','variant','kernel_status','group_status']
  w=csv.DictWriter(f,fieldnames=fields);w.writeheader();w.writerows(rows)
 text=['# Configurations in timed-out binaries','','Group TIMEOUT does not imply that each kernel ran or timed out. STARTED_NO_RESULT identifies a kernel whose BEGIN was logged without a RESULT; NOT_REACHED means no BEGIN was recorded.','','| Binary | Bitstream | Case | Index | Configuration | Kernel status |','|---|---|---|---:|---|---|']
 for r in rows:text.append('| '+' | '.join(str(r[k]) for k in ['binary','bitstream','case','index','variant','kernel_status'])+' |')
 (Q/'TIMEOUT_CONFIGURATIONS.md').write_text('\n'.join(text)+'\n')
 return rows
if __name__=='__main__':print('Configurations recorded:',len(refresh()))
