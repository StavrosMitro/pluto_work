import pathlib,json,csv,subprocess,collections
B=pathlib.Path(__file__).resolve().parent; P=B.parent; rows=json.load(open(B/'single_sweep/task_plan.json'))['run']; lookup={(x['bitstream'],x['case'],x['variant']):int(x['id']) for x in csv.DictReader(open(P/'history/tilemind_prepared_20261113/runs.csv'))}
tasks=[r for r in rows if r['bitstream']!='L4_V512' and not r['case'].endswith('_flat_fwd')]
pending=[]
for r in tasks:
 i=lookup[(r['bitstream'],r['case'],r['variant'])]
 if not (B/'next_stages'/f'id{i:04d}'/'FINAL.json').exists():pending.append((i,r))
remote='''import pathlib,json
p=pathlib.Path('/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113/images');a={}
for d in p.glob('custom_*/fpga'):
 try:
  m=json.loads((d/'manifest.json').read_text());r=m['group']['rows']
  if len(r)==1 and ((d/'study.bin').is_file() or (d/'study.bin.gz').is_file()):a[d.parent.name.split('_')[1]]=[r[0]['rvv_sha256'],(d/'study.bin').is_file(),(d/'study.bin.gz').is_file()]
 except (OSError,ValueError,KeyError,IndexError):pass
print(json.dumps(a))
'''
p=subprocess.run(['ssh','-o','BatchMode=yes','-o','ConnectTimeout=10','coroni','python3','-'],input=remote,text=True,capture_output=True,check=True); a=json.loads(p.stdout); found=[(i,r,a[str(i)]) for i,r in pending if str(i) in a and a[str(i)][0]==r['rvv_sha256']]; print(json.dumps({'pending':len(pending),'by_bitstream':dict(collections.Counter(r['bitstream'] for i,r in pending)),'remote_existing':len(found),'remote_ids':[i for i,r,v in found],'remote_raw':sum(v[1] for i,r,v in found),'remote_gz':sum(v[2] for i,r,v in found),'local_raw':sum((B/'next_stages'/f'id{i:04d}'/'study.bin').is_file() for i,r in pending)}))
