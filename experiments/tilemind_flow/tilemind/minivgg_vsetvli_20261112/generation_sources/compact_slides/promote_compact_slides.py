import json,shutil,sys,hashlib
from pathlib import Path
project=Path.cwd();sys.path.insert(0,str(project/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
from organize import organize_case
from validate import refresh
root=project/'experiments/tilemind_flow/tilemind/minivgg_vsetvli_20261112'
delta=project/'experiments/tilemind_flow/tilemind/minivgg_compact_slides_20261112'
archive=root/'history/loads_before_compact_slides';archive.mkdir(parents=True,exist_ok=False)
key=lambda r:(r['vlen'],r['lmul'],tuple(sorted(r['factors'].items())))
save=lambda p,v:p.write_text(json.dumps(v,indent=2,ensure_ascii=False)+'\n')
changes=[]
for d in sorted(delta.iterdir()):
 if not (d/'case.json').exists():continue
 target=root/d.name;mp=target/'unrolls/manifest.json';data=json.loads(mp.read_text());oldrows=data['variants'];newrows=json.loads((d/'unrolls/manifest.json').read_text())['variants'];lookup={key(r):r for r in newrows}
 history=archive/d.name;history.mkdir()
 for name in ['unrolls/manifest.json','validation/result.json','validation/compiled.json']:
  dest=history/Path(name).name;shutil.copy2(target/name,dest)
 replaced=[];rows=[]
 for old in oldrows:
  if key(old) not in lookup:rows.append(old);continue
  new=lookup[key(old)];assert old['mode']=='ld' and new['mode']=='sc'
  assert old['tiles']==new['tiles'] and old['scalar_sha256']==new['scalar_sha256']
  assert new['metrics']['slide_sites']>0 and new['registers_reserved']<=32
  oldpath=target/'unrolls'/Path(old['directory']).name;newpath=target/'unrolls'/Path(new['directory']).name
  shutil.move(str(oldpath),str(history/oldpath.name));shutil.copytree(Path(new['directory']),newpath)
  new['directory']=str(newpath);new['scalar_source']=old['scalar_source'];rows.append(new);replaced.append(old['rvv_sha256'])
  changes.append(dict(case=d.name,old=oldpath.name,new=newpath.name,rvv_sha256=new['rvv_sha256'],slide_sites=new['metrics']['slide_sites']))
 compiled_path=target/'validation/compiled.json';compiled=json.loads(compiled_path.read_text());compiled=[r for r in compiled if r['rvv_sha256'] not in replaced]
 compiled+=json.loads((d/'validation/compiled.json').read_text());save(compiled_path,compiled)
 reportpath=target/'validation/result.json';report=json.loads(reportpath.read_text());additional=json.loads((d/'validation/result.json').read_text())
 valid={r['rvv_sha256'] for r in rows}
 removed={name:check for name,check in report['checks'].items() if check['spike']['rvv_sha256'] not in valid}
 report['checks']={name:check for name,check in report['checks'].items() if name not in removed}
 report['checks'].update(additional['checks']);report.setdefault('superseded_checks',{}).update(removed)
 for name in additional['checks']:
  shutil.copytree(d/'validation'/name,target/'validation'/name)
 report['compile'].update(variants=len(rows),unique_sources=len(valid),all_compiled=True)
 report['compact_slide_correction']=dict(replaced=len(newrows),fresh_native_checks=len(additional['checks']),fresh_spike_checks=len(additional['checks']),all_compiled=True)
 save(reportpath,report);data['variants']=rows;save(mp,data);refresh(rows,report,mp);organize_case(target)
save(root/'compact_slides_changes.json',dict(replaced=len(changes),tiles_unchanged=True,factors_unchanged=True,changes=changes,board_run=False))
print('Promoted',len(changes),'slide kernels')
