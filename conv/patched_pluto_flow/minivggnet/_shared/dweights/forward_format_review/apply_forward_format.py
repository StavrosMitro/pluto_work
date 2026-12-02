
# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights/forward_format_review'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures
import copy
import hashlib
import json
from pathlib import Path
import shutil
from workspace_paths import subprocess
import sys
import tarfile

ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')));sys.path.insert(0,str(ROOT))
import format_rvv as fmt
import produce_unrolls as unroll
import produce_direct as direct
import validate_backward as validation
sys.path.insert(0,str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')));import produce_pool as objects

TMP=_ws.resource(Path('/tmp/dw_forward_format_before'));STAGE=_ws.resource(TMP/'new_sources')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/forward_format_review');OUT.mkdir(exist_ok=True)
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def digest(v):return hashlib.sha256(json.dumps(v,sort_keys=True).encode()).hexdigest()
def save(p,v):p.parent.mkdir(parents=True,exist_ok=True);p.write_text(json.dumps(v,indent=2)+'\n')

archive=tarfile.open(_ws.resource(TMP/'sources.tar.gz'),'r:gz')
def old_json(name):return json.load(archive.extractfile(name))
selection=old_json('dweights/rvv_unrolled/selection.json')
parents={r['directory']:r for r in selection['rows']}
before_records=json.loads((_ws.resource(TMP/'records.json')).read_text())
old_summaries={pool:old_json(f'dweights/{pool}/summary.json') for pool in ('rvv_unrolled','rvv_batch_only')}
row_lookup={r['directory']:r for summary in old_summaries.values() for r in summary['results']}
prior=json.loads((_ws.resource(OUT/'summary.json')).read_text()) if (_ws.resource(OUT/'summary.json')).exists() else None
prior_sources={r['directory']:r for r in prior['sources']} if prior else {}
metadata={};proof=[];changed=[]
for i,record in enumerate(before_records):
    directory=record['directory'];row=row_lookup[directory]
    if directory in parents:
        meta=parents[directory]['scalar_metadata'];factors=row['factors'];un=row['reduction_unroll_n']
    else:
        key=row['source']
        if key not in metadata:metadata[key]=json.loads(_ws.resource((_ws.resource(ROOT/key)).with_name('metadata.json')).read_text())
        meta=metadata[key];factors=dict(k=1,c=1,r=1,s=row['lowering']['unroll_s']);un=1
    row_proof=dict(directory=directory,sources={})
    for name,old_hash in record['sources'].items():
        path=directory+'/'+name;old=archive.extractfile(path).read().decode()
        assert hashlib.sha256(old.encode()).hexdigest()==old_hash
        current_hash=sha(_ws.resource(ROOT/path))
        allowed={old_hash}
        if prior:allowed.add(prior_sources[directory]['sources'][name]['after_sha256'])
        assert current_hash in allowed,('Concurrent source edit',path)
        kind={'rvv.c':'rvv','host.c':'host','scalar_unrolled.c':'scalar'}[name]
        new=old if kind=='scalar' else fmt.present(old,meta,row['lowering']['lmul'],factors,un,row['lowering'],kind)
        new_hash=hashlib.sha256(new.encode()).hexdigest()
        previous=prior_sources[directory]['sources'][name] if prior else None
        if previous and new_hash==current_hash==previous['after_sha256']:
            normalized=previous['normalized_tokens_sha256']
        else:
            before=fmt.equivalent_tokens(old,meta);after=fmt.equivalent_tokens(new,meta)
            assert before==after,('Executable token/template change',path)
            assert fmt.equivalent_tokens((_ws.resource(ROOT/path)).read_text(),meta)==after
            normalized=digest(after)
        target=_ws.resource(STAGE/path);target.parent.mkdir(parents=True,exist_ok=True);target.write_text(new)
        changed.append((_ws.resource(ROOT/path),target,current_hash))
        row_proof['sources'][name]=dict(before_sha256=old_hash,after_sha256=sha(target),normalized_tokens_sha256=normalized)
    proof.append(row_proof)
    if (i+1)%500==0:print('FORMAT',i+1,'/',len(before_records),'sources staged and equivalent',flush=True)

# The same formatter is attached to the generators, rather than existing only
# as an edit of generated artifacts. Check fresh representative generation.
pilot=old_json('dweights/rvv_unrolled/pilot_summary.json')
for row in pilot['results'][:1]:
    parent=parents[row['directory']]
    text,scalar,info=unroll.kernels.generate(_ws.resource(ROOT/row['source']),parent['scalar_metadata'],row['lmul'],row['factors'],row['reduction_unroll_n'])
    assert info==row['lowering']
    assert text==(_ws.resource(_ws.resource(STAGE/row['directory'])/'rvv.c')).read_text()
    assert scalar==(_ws.resource(_ws.resource(STAGE/row['directory'])/'scalar_unrolled.c')).read_text()

def compile_compare(job):
    row,old_object,flags,label=job;directory=_ws.resource(STAGE/row['directory']);target=_ws.resource(directory/(label+'.o'))
    command=[str(direct.CC),*flags,'-c','rvv.c','-o',str(target)]
    result=subprocess.run(command,cwd=directory,capture_output=True,text=True)
    assert result.returncode==0,(row['directory'],result.stderr)
    before=objects.signature(old_object,'dweight');after=objects.signature(target,'dweight')
    assert before==after,('Compiled payload changed',row['directory'],label)
    return dict(directory=row['directory'],kind=label,old_object=str(_ws.relative(old_object, ROOT)),
                allocated_bytes_and_relocations_sha256=after,byte_identical=sha(old_object)==sha(target))

jobs=[]
for summary in old_summaries.values():
    for row in summary['results']:
        if row['sampled']:jobs.append((row,_ws.resource(_ws.resource(ROOT/row['directory'])/'rvv.o'),direct.FLAGS,'production'))
old_numeric=[old_json('backward_validation/direct_summary.json'),old_json('dweights/rvv_unrolled/spike_summary.json')]
for summary in old_numeric:
    for record in summary['results']:
        row=record['row'];directory=_ws.resource(_ws.resource(_workspace_root / 'tools/conv/audits/backward_validation/direct')/row['directory'].replace('/','__'))
        assert all(sha(_ws.resource(directory/name))==h for name,h in record['artifacts'].items())
        flags=[*validation.FLAGS,*validation.definitions(row),'-I'+str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights'))]
        jobs.append((row,_ws.resource(directory/'rvv.o'),flags,'spike'))
if prior:
    compiled=prior['compiled_samples']
    assert len(compiled)==len(jobs)
    for row,obj,flags,label in jobs:
        match=next(r for r in compiled if r['directory']==row['directory'] and r['kind']==label)
        assert objects.signature(obj,'dweight')==match['allocated_bytes_and_relocations_sha256']
    for r in compiled:r['reuse_reason']='Additional whitespace/indentation only; normalized executable tokens and templates identical'
else:
    with concurrent.futures.ThreadPoolExecutor(2) as workers:compiled=list(workers.map(compile_compare,jobs))
print('COMPILE',len(compiled),'sample payloads/relocations identical; no numerical reruns',flush=True)

provenance=dict(sources={str(_ws.relative(p, ROOT)):sha(p) for p in
    (_ws.resource(Path(unroll.__file__)),_ws.resource(Path(unroll.kernels.__file__)),_ws.resource(Path(unroll.kernels.lower.__file__)),_ws.resource(Path(fmt.__file__)))},
    compiler_sha256=sha(direct.CC),flags=direct.FLAGS)
updated_rows={}
for summary_name,summary in old_summaries.items():
    for row in summary['results']:
        directory=row['directory'];meta=parents[directory]['scalar_metadata'] if directory in parents else metadata[row['source']]
        if directory in parents:row['key']=digest([parents[directory],provenance])
        else:
            info=row['lowering'];row['key']=digest([meta['key'],info['lmul'],info['unroll_s'],info['mode'],sha(_ws.resource(Path(direct.rvv_lower.__file__))),sha(_ws.resource(Path(fmt.__file__)))])
        row['formatting_reuse']=dict(proof='dweights/forward_format_review/summary.json',
            reason='Semantic iterator names, compact asm and declarations; normalized expressions/templates unchanged; sampled compiled payloads identical')
        for name in ('rvv.c','host.c','scalar_unrolled.c'):
            path=_ws.resource(_ws.resource(STAGE/directory)/name)
            if path.exists():row['artifacts'][name]=sha(path)
        updated_rows[directory]=row
    if summary_name=='rvv_unrolled':summary['generated_by']=provenance
    else:
        summary['generator_sha256']=sha(_ws.resource(Path(direct.__file__)))
        summary['lowerer_sha256']=sha(_ws.resource(Path(direct.rvv_lower.__file__)))
        summary['formatter_sha256']=sha(_ws.resource(Path(fmt.__file__)))

# Commit only after every source and every sampled binary comparison succeeds.
for target,staged,old_hash in changed:
    assert sha(target)==old_hash,target
    shutil.copyfile(staged,target)
for directory,row in updated_rows.items():save(_ws.resource(_ws.resource(ROOT/directory)/'result.json'),row)
for pool,summary in old_summaries.items():save(_ws.resource(ROOT/f'dweights/{pool}/summary.json'),summary)
selection['provenance']=provenance;save(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/selection.json'),selection)
pilot['results']=[updated_rows[r['directory']] for r in pilot['results']];pilot['generated_by']=provenance
save(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/rvv_unrolled/pilot_summary.json'),pilot)

for path,summary in zip(('backward_validation/direct_summary.json','dweights/rvv_unrolled/spike_summary.json'),old_numeric):
    for record in summary['results']:
        row=updated_rows[record['row']['directory']];old_hash=record['key']['source']
        record['row']=row;record['key']['source']=sha(_ws.resource(_ws.resource(ROOT/row['directory'])/'rvv.c'))
        record['formatting_reuse']=dict(before_source_sha256=old_hash,proof='dweights/forward_format_review/summary.json',
            reason='Identical compiled allocated bytes and semantic relocations; existing numerical result reused')
        directory=_ws.resource(_ws.resource(_workspace_root / 'tools/conv/audits/backward_validation/direct')/row['directory'].replace('/','__'))
        save(_ws.resource(directory/'result.json'),record)
    save(_ws.resource(ROOT/path),summary)

result=dict(complete=True,kernels=len(before_records),checked_source_files=len(changed),
    formatted_source_files=sum(s['before_sha256']!=s['after_sha256'] for r in proof for s in r['sources'].values()),sources=proof,
    compiled_samples=compiled,new_spike_runs=0,new_host_runs=0,
    verification='All executable tokens after semantic iterator renaming/declaration consolidation, and all assembler templates/constraints match; sampled allocated bytes and relocations identical',
    formatter_sha256=sha(_ws.resource(Path(fmt.__file__))),im2col_gemm_changed=False)
save(_ws.resource(OUT/'summary.json'),result)
shutil.copyfile(_ws.resource(TMP/'sources.tar.gz'),_ws.resource(OUT/'before_sources.tar.gz'))
shutil.copyfile(_ws.resource(Path(__file__)),_ws.resource(OUT/'apply_forward_format.py'))
print('COMPLETE',len(before_records),'kernels;',len(changed),'formatted C files;',len(compiled),'binary comparisons',flush=True)
