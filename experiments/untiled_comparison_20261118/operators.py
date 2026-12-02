"""Matched untiled operator sources; preserve selected RVV packets verbatim."""
from pathlib import Path
import re,json,hashlib,importlib.util
ROOT=Path(__file__).resolve().parents[2];HERE=Path(__file__).resolve().parent
SWEEP=ROOT/'experiments/tilemind_flow/operators/fpga_register_sweep_20261117'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def load(name,path):
 spec=importlib.util.spec_from_file_location(name,path);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m);return m
def endbrace(s,start):
 depth=0;quoted=False;escape=False
 for i in range(start,len(s)):
  c=s[i]
  if quoted:
   if escape:escape=False
   elif c=='\\':escape=True
   elif c=='"':quoted=False
   continue
  if c=='"':quoted=True
  elif c=='{':depth+=1
  elif c=='}':
   depth-=1
   if depth==0:return i
 raise ValueError('Unclosed block')
def remove_loop(s,pattern):
 match=re.search(pattern,s);assert match,pattern
 opening=s.index('{',match.start());end=endbrace(s,opening)
 return s[:match.start()]+s[opening+1:end]+s[end+1:]
def untile(s,case):
 changes=[]
 if case.startswith('pool'):
  mat=re.search(r'for\s*\(int tile_n = 0; tile_n < (\d+); tile_n\+\+\)\s*\{',s);assert mat
  tile=32//int(mat[1]);s=remove_loop(s,r'for\s*\(int tile_n = 0; tile_n < \d+; tile_n\+\+\)\s*\{')
  if re.search(r'for \(int n =',s):
   s,count=re.subn(r'for \(int n = [^;]+; n < [^;]+; n\+\+\)', 'for (int n = 0; n < 32; n++)',s);assert count==1
  else:
   # Preserve point unroll and cleanup from generator; extend just the n domain.
   s=re.sub(r'\btile_n\b','0',s)
   # Generated n_base loops use a compile-time full bound and optionally cleanup.
   factor=int(re.search(r'for \(int n_base = 0; n_base < \d+; n_base \+= (\d+)\)',s)[1])
   full=32//factor*factor;oldfull=tile//factor*factor
   s=s.replace(f'n_base < {oldfull}; n_base += {factor}',f'n_base < {full}; n_base += {factor}')
   if tile%factor:
    # The generator emits a separate smaller packet for the remainder.
    # Retain its packet width but cannot repeat arbitrary smaller packets safely.
    raise ValueError('Regenerate pooling remainder via emitter rather than text edit')
  changes=['Removed batch cache loop; batch point domain 0..31; same RVV packets']
 elif case.startswith('bn1_bn2_NCHW_training'):
  s=remove_loop(s,r'for \(int t4 = 0; t4 <= 7; t4\+\+\)\s*\{')
  s=s.replace('size_t t7 = 128 * t4','size_t t7 = 0').replace('t7 < 128 * t4 + 128','t7 < 1024').replace('<= 128 * t4 + 128','<= 1024')
  assert not re.search(r'\bt4\b',s)
  changes=['Removed first-sample spatial cache loop; preserved register packet/VL']
 elif case.startswith('bn3_bn4_NCHW_training'):
  s=remove_loop(s,r'for \(int t2 = 0; t2 <= 31; t2\+\+\)\s*\{')
  s=s.replace('int t5 = 2 * t2; t5 <= 2 * t2 + 1','int t5 = 0; t5 <= 63')
  assert not re.search(r'\bt2\b',s)
  changes=['Removed channel cache loop; full channel domain for each retained phase']
 elif 'NCHW_backward' in case:
  mat=re.search(r'for \(int tile_c = 0; tile_c < (\d+); tile_c \+= (\d+)\)',s);assert mat;C=int(mat[1]);T=int(mat[2])
  s=remove_loop(s,r'for \(int tile_c = 0; tile_c < \d+; tile_c \+= \d+\)\s*\{')
  s=s.replace(f'int c = tile_c; c < tile_c + {T}',f'int c = 0; c < {C}')
  assert 'tile_c' not in s
  changes=['Removed channel cache loop; all-channel reductions/inverse/d_input phases']
 elif case.startswith('bn5_'):changes=['Already full-extent, no cache tile loop; source unchanged']
 else:raise ValueError(case)
 return s,changes

def main():
 selected=json.loads((HERE/'SELECTION.json').read_text());alljobs=[]
 for file in ['jobs_maxpool_forward.json','jobs_maxpool_backward.json','jobs_bn_seed_aligned.json']:
  p=SWEEP/'inputs'/file
  if p.exists():alljobs+=json.loads(p.read_text())
 # Forward catalogue was split into simple/grouped manifests in this revision.
 for p in (SWEEP/'inputs').glob('jobs*pool*.json'):
  if p.name not in ['jobs_maxpool_forward.json','jobs_maxpool_backward.json']:alljobs+=json.loads(p.read_text())
 bysource={a['source']:job for job in alljobs for a in job['aliases']}
 forward=load('untiled_pool_forward',ROOT/'experiments/tilemind_flow/operators/maxpool_forward_20261117/unroll.py')
 backward=load('untiled_pool_backward',ROOT/'experiments/tilemind_flow/operators/maxpool_backward_20261118/unroll.py')
 catalogues={}
 for family,suite in [('pool_forward','maxpool_forward_20261117'),('pool_backward','maxpool_backward_20261118')]:
  catalogues[family]={r['source']:r for r in json.loads((ROOT/'experiments/tilemind_flow/operators'/suite/'UNROLL_CATALOGUE.json').read_text())}
 plans=[];jobs=[];seen={}
 for x in selected:
  if x['family'] not in ('pool_forward','pool_backward','bn'):continue
  source=ROOT/x['source'];original=source.read_text();case=x['case'];vlen=int(x['architecture'].split('_V')[1]);old=bysource[x['source']]
  if x['family'].startswith('pool_') and 'unrolls/' in x['source']:
   cat=catalogues[x['family']][x['source']];module=forward if x['family']=='pool_forward' else backward
   emitter=module.Emitter(cat,cat['factors'],vlen,cat['lmul']);emitter.tile=32;emitter.limits['n']=32
   code=emitter.emit();code=remove_loop(code,r'for \(int tile_n\s*=\s*0;\s*tile_n\s*<\s*\d+;\s*tile_n\+\+\)\s*\{');code=re.sub(r'\btile_n\b','0',code)
   changes=['Same emitter, LMUL, factors and packet algorithm; n extent 32; removed batch cache loop']
  else:code,changes=untile(original,case)
  label=f'{case}/{x["architecture"]}';d=HERE/'sources'/label;d.mkdir(parents=True,exist_ok=True)
  target=d/'kernel.c';target.write_text(code)
  newsource=str(target.relative_to(ROOT));newhash=sha(target)
  record=dict(x,untiled_source=newsource,untiled_sha256=newhash,tiled_sha256=sha(source),changes=changes,already_untiled=code==original)
  plans.append(record)
  if record['already_untiled']:continue
  h=dict(old['input_hashes']);h['kernel.c']=newhash
  key=hashlib.sha256(json.dumps(h,sort_keys=True).encode()).hexdigest();stage=HERE/'remote_inputs'/key;stage.mkdir(parents=True,exist_ok=True);(stage/'kernel.c').write_text(code)
  alias=dict(case=case,source=newsource,source_sha256=newhash,vlen=vlen,lmul=x['row']['lmul'],factors=x['row'].get('factors',{}),kind='matched_untiled')
  if key in seen:seen[key]['aliases'].append(alias);continue
  job=dict(old,identity='untiled_ops_'+str(x['comparison_id']),image_key=key,aliases=[alias],vlen=vlen,input_hashes=h,clone_from=old['image_key'])
  jobs.append(job);seen[key]=job
 (HERE/'OPERATOR_PLAN.json').write_text(json.dumps(plans,indent=2)+'\n');(HERE/'jobs_operators.json').write_text(json.dumps(jobs,indent=2)+'\n')
 print('Selected',len(plans),'new images',len(jobs),'already untiled',sum(p['already_untiled'] for p in plans))
if __name__=='__main__':main()
