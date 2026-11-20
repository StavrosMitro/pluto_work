import pathlib,json,subprocess,hashlib,datetime
P=pathlib.Path(__file__).resolve().parent
Q=P/'stress_100';Q.mkdir(exist_ok=True)
status={'limit':100,'completed':0,'pass':0,'phase':'running','fresh_pl':False,'timeout_seconds':20,'executions':[]}
def save():
 status['updated_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();(Q/'status.json').write_text(json.dumps(status,indent=2))
save()
for i in range(1,101):
 if (Q/'STOP').exists():status['phase']='stopped_by_request';break
 index=(i-1)%4+1;name=f'run_{i:03d}';source=P/f'run_{index:02d}.py'
 script=source.read_text().replace(f"OUT=HERE/'board_{index:02d}'",f"OUT=HERE/'stress_100/{name}'")
 assert "call(['bash',BASE/'board_helper.sh','program'" not in script
 runner=P/f'_stress_{i:03d}.py';runner.write_text(script)
 status.update(current=i,binary=f'{index:02d}.bin');save()
 with (Q/f'{name}.log').open('w') as f:r=subprocess.run(['python3',str(runner)],stdout=f,stderr=subprocess.STDOUT)
 resultpath=Q/name/'status.json';d=json.loads(resultpath.read_text()) if resultpath.exists() else {}
 entry={'execution':i,'binary':f'{index:02d}.bin','binary_sha256':hashlib.sha256((P/f'binaries/{index:02d}.bin').read_bytes()).hexdigest(),'result':d.get('result','INFRASTRUCTURE_ERROR'),'values':d.get('values',[]),'returncode':r.returncode,'log':str((Q/name/'result.txt').relative_to(P))}
 status['executions'].append(entry);status['completed']=i
 if entry['result']=='PASS':status['pass']+=1
 save();print(i,entry['result'],entry['values'],flush=True)
 if entry['result']!='PASS' or r.returncode:
  status['phase']='stopped_on_'+entry['result'].lower();break
else:status['phase']='finished_100'
save()
