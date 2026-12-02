from pathlib import Path
import json,sys,subprocess
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
name=sys.argv[1];planname=sys.argv[2];plans=json.loads((HERE/planname).read_text());built=HERE/('BUILT_'+name+'.json');output=HERE/('READY_'+name.lower()+'.json')
subprocess.run([sys.executable,'-B',str(ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117/readiness.py'),'--built',str(built),'--out',str(output),'--require-actual-object'],check=True)
r=json.loads(output.read_text());r['bitstream_inventory'].pop('L4_V512',None)
expected={(x['case'],x['architecture']):x['untiled_sha256'] for x in plans}
r['tasks']=[t for t in r['tasks'] if t['row']['bitstream']!='L4_V512' and expected.get((t['row']['layer'],t['row']['bitstream']))==t['row']['rvv_sha256']]
# Multiple validated header-wrapper revisions may share a pinned kernel hash.
# Later supplemental manifests replace the earlier compatible revision.
selected={}
for task in r['tasks']:
 key=(task['row']['layer'],task['row']['bitstream'])
 selected[key]=task
r['tasks']=list(selected.values())
assert len(r['tasks'])==len(expected),(len(r['tasks']),len(expected));r['runs']=len(r['tasks']);output.write_text(json.dumps(r,indent=2)+'\n');print(output.name,'selected exactly',r['runs'])
