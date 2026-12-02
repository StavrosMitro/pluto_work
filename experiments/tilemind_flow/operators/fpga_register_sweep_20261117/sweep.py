#!/usr/bin/env python3
"""Versioned tiled operator candidates, validation and FPGA source catalogue."""
import argparse
import copy
from concurrent.futures import ThreadPoolExecutor
import hashlib
import itertools
import json
import math
from pathlib import Path
import re
import shutil
import subprocess
import backend as b
HERE=b.HERE;ROOT=b.ROOT
DEST=ROOT/'operators/tilemind_flow/minivggnet/history/register_sweep_20261117'  # cases with no operator cell (inference, backward_input) stay here
OPS=ROOT/'operators/tilemind_flow/minivggnet'
def publish_root(identity):
 m=re.match(r'(bn[1-5])_(NCHW|NHWC|NC)_(training|backward_full)$',identity)
 if not m:
  m=re.match(r'(pool[12])_(NCHW|NHWC)_(forward|backward)$',identity)
  if m:return OPS/m[1]/('fwd' if m[3]=='forward' else 'bwd')/m[2]/'generated'/identity
  return DEST/identity
 layer={'bn1':'bn1_bn2','bn2':'bn1_bn2','bn3':'bn3_bn4','bn4':'bn3_bn4','bn5':'bn5'}[m[1]]
 return OPS/layer/('fwd' if m[3]=='training' else 'bwd')/m[2]/'generated'/identity
def history_dir(d):return d if d.startswith('operators/tilemind_flow/minivggnet/history/') else d.replace('operators/tilemind_flow/minivggnet/','operators/tilemind_flow/minivggnet/history/',1)
RESULTS=ROOT/'results/tilemind_flow/operators/fpga_register_sweep_20261117'
TAGS=['L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V4096']
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def save(p,x):
 p=Path(p);p.parent.mkdir(parents=True,exist_ok=True);tmp=p.with_suffix(p.suffix+'.tmp');tmp.write_text(json.dumps(x,indent=2)+'\n');tmp.replace(p)
def cases():
 rows=[]
 for folder,family in [('vggnet_20261116','batchnorm'),('pool_softmax_reorder_20261117','maxpool')]:
  for r in json.loads((HERE.parent/folder/'cases.json').read_text()):
   if family and r['family']!=family:continue
   r=dict(r,suite=folder);rows.append(r)
 return rows

def tree(row):
 source=ROOT/history_dir(row['directory'])/'tiled.c';assert sha(source)==row['tiled_sha256']
 return b.clean(b.original.f.parse_tree(source.read_text()))

TREE_CACHE={}
META_CACHE={}

def emit(row,vlen,lmul,factors,host=False,metadata_only=False):
 if row['family'].startswith('softmax'):raise ValueError('Softmax RVV must be written manually (reference: operators/handwritten/minivggnet/softmax/fwd/NC/rvv/manual.c)')
 key=row['tiled_sha256']
 if key not in TREE_CACHE:TREE_CACHE[key]=tree(row)
 t=copy.deepcopy(TREE_CACHE[key]);t,notes=b.unroll(t,row,factors)
 lower=b.Lower(t,vlen,lmul,factors.get('v',1),host=host,markers=row['family']!='batchnorm')
 if metadata_only:source=lower.statement(b.run.function(t).body);motion={}
 else:source,motion=lower.generate()
 return source,dict(peak_registers=lower.packet_peak,config_motion=motion,retained_reductions=lower.retained,
                   blocking_loops=notes,packets=lower.rows)

def probe(row,vlen,m,f):
 key=(row['tiled_sha256'],vlen,m,tuple(sorted(f.items())))
 if key not in META_CACHE:
  try:META_CACHE[key]=emit(row,vlen,m,f,metadata_only=True)[1]
  except b.v.Unsupported:META_CACHE[key]=None
 return META_CACHE[key]

def publish(row,vlen,lmul,factors,kind):
 stem='simple' if kind=='simple' else 'unroll_'+'_'.join(k+str(v) for k,v in sorted(factors.items()) if v>1)
 folder=publish_root(row['identity'])/('v'+str(vlen)+'_m'+str(lmul))/stem;folder.mkdir(parents=True,exist_ok=True)
 source,meta=emit(row,vlen,lmul,factors)
 (folder/'simple.c' if kind=='simple' else folder/'kernel.c').write_text(source)
 model,_=emit(row,vlen,lmul,factors,host=True);(folder/'host_model.c').write_text(model)
 name='simple.c' if kind=='simple' else 'kernel.c'
 entry=dict(case=row['identity'],source=str((folder/name).relative_to(ROOT)),source_sha256=sha(folder/name),
  host=str((folder/'host_model.c').relative_to(ROOT)),host_sha256=sha(folder/'host_model.c'),
  vlen=vlen,lmul=lmul,factors=factors,kind=kind,suite=row['suite'],
  family=row['family'],mode=row['mode'],overcomputation=False,**meta)
 save(folder/'provenance.json',dict(entry,original_tiled=history_dir(row['directory'])+'/tiled.c',tiled_sha256=row['tiled_sha256']))
 return entry

def generate_simple(only=None):
 entries=[]
 for row in cases():
  if only and only not in row['identity']:continue
  for vlen in (512,1024,2048,4096):
   entries.append(publish(row,vlen,1,{},'simple'))
  print('SIMPLE',row['identity'],flush=True)
 old=[]
 path=HERE/'candidates.json'
 if path.exists():old=[e for e in json.loads(path.read_text()) if e['kind']!='simple' or (only and only not in e['case'])]
 save(path,old+entries)

# Local typed-SSA register use is the feasibility oracle. No 28-register floor,
# no tile modification, no time-based selection and no reduction-axis unroll.
def generate_unrolls(only=None):
 entries=[];catalogue=[]
 unique={}
 for row in cases():
  if only and only not in row['identity']:continue
  if row['tiled_sha256'] in unique:
   for e in unique[row['tiled_sha256']]:entries.append(dict(e,case=row['identity'],suite=row['suite']))
   print('UNROLL_ALIAS',row['identity'],len(unique[row['tiled_sha256']]),flush=True)
   continue
  case_begin=len(entries)
  for vlen in (512,1024,2048,4096):
   t=tree(row);_,ext=b.axes(t,row)
   simd=b.marked(t)
   leaves=[x for x in b.v.nodes(t,b.ca.For) if not b.v.nodes(x.stmt,b.ca.For)
           and (row['family']=='batchnorm' or id(x) in simd)
           and not any(c.name.name in ('sqrtf','logf') for c in b.v.nodes(x.stmt,b.ca.FuncCall))]
   spans=[b.extent(x) or 1 for x in leaves]
   for m in (1,2,4,8):
    if m>1 and max(spans)<=vlen*(m//2)//32:continue
    capacity=vlen*m//32
    strips=max([max(1,s//capacity) for s in spans]+[1]);limits=dict(ext,v=strips)
    # BN pruning: search three monotone structural rays. Reduction indices
    # stay untouched. On the balanced ray, grow channel then fastest output.
    if row['family']=='batchnorm':
     point=[k for k in ('x','y','n') if k in limits]
     fastest=point[0] if point else 'v'
     rays=[('channels',['c']),('points',[fastest,'v']),('balanced',['c',fastest,'v'])]
     proposals=[]
     for label,axes in rays:
      axes=list(dict.fromkeys(k for k in axes if limits.get(k,1)>1))
      if not axes:continue
      best=None;lo=2;hi=31//m
      while lo<=hi:
       amount=(lo+hi)//2
       f={k:min(limits[k],amount) for k in axes}
       meta=probe(row,vlen,m,f)
       if meta is None:hi=amount-1
       else:best=(f,meta);lo=amount+1
      if best:proposals.append((label,*best))
    else:
     # Frontier by product of simultaneous independent streams. A local SSA
     # trial with each tuple is authoritative, including masks and exp scratch.
     axes=list(limits);feasible={};failed=set();by_product={}
     def visit(i,f,p):
      if i==len(axes):
       if p<=1:return
       key=tuple(f[k] for k in axes)
       # Componentwise monotonicity: adding held results cannot free a live
       # register. A failed predecessor prunes its successors.
       if any(tuple(key[j]-int(j==k) for j in range(len(key))) in failed for k in range(len(key)) if key[k]>1):
        failed.add(key);return
       if row['family']=='maxpool' and p in by_product:meta=by_product[p]
       else:
        meta=probe(row,vlen,m,f)
        if row['family']=='maxpool':by_product[p]=meta
       if meta is None:failed.add(key);return
       feasible[key]=dict(meta);return
      k=axes[i]
      for value in range(1,min(limits[k],31//m//p)+1):
       f[k]=value;visit(i+1,f,p*value)
     visit(0,{},1)
     proposals=[]
     for key,meta in feasible.items():
      if any(tuple(x+int(j==i) for j,x in enumerate(key)) in feasible for i in range(len(key))):continue
      proposals.append(('maximal',dict(zip(axes,key)),meta))
    seen=set()
    for label,f,meta in proposals:
     key=tuple(sorted(f.items()))
     if key in seen:continue
     seen.add(key)
     entry=publish(row,vlen,m,f,'unroll');entry['selection']=label;entries.append(entry)
     catalogue.append(dict(case=row['identity'],vlen=vlen,lmul=m,rule=label,factors=f,peak=meta['peak_registers']))
    print('UNROLL',row['identity'],vlen,m,len(seen),flush=True)
  unique[row['tiled_sha256']]=entries[case_begin:]
  path=HERE/'candidates.json';old=json.loads(path.read_text()) if path.exists() else []
  replaced={e['case'] for e in entries}
  old=[e for e in old if e['kind']!='unroll' or e['case'] not in replaced]
  save(path,old+entries)
 path=HERE/'candidates.json';old=json.loads(path.read_text()) if path.exists() else []
 old=[e for e in old if e['kind']!='unroll' or (only and only not in e['case'])]
 save(path,old+entries);save(HERE/'unroll_catalogue.json',catalogue)

def driver(row,candidate):
 checker=b.load('sweep_operator_checker',HERE.parent/'vggnet_20261116/check.py')
 return checker.driver(row,candidate)

def validate(jobs=4,only=None):
 rows={r['identity']:r for r in cases()}
 candidates=json.loads((HERE/'candidates.json').read_text())
 if only:candidates=[e for e in candidates if only in e['case']]
 grouped={}
 for e in candidates:grouped.setdefault(e['host_sha256'],e)
 def one(e):
  row=rows[e['case']];folder=HERE/'validation'/e['host_sha256'];folder.mkdir(parents=True,exist_ok=True)
  (folder/'check.c').write_text(driver(row,ROOT/e['host']))
  cmd=['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds','-DFUSION_HOST=1',
       '-DFUSION_HOST_VLMAX='+str(e['vlen']*e['lmul']//32),'-DAPPROX_EXP=1','-I'+str(b.prior.s.OLD),str(folder/'check.c'),'-lm','-o',str(folder/'check')]
  check=folder/'CHECK.json'
  if check.exists():
   old=json.loads(check.read_text())
   if old.get('host_sha256')==e['host_sha256'] and old['status']=='PASS':return old
  r=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True);(folder/'build.log').write_text(r.stdout)
  out=r.stdout;code=r.returncode
  if not code:
   r=subprocess.run([str(folder/'check')],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=180);out=r.stdout;code=r.returncode
  result=dict(case=e['case'],host_sha256=e['host_sha256'],status='PASS' if not code else 'FAIL',output=out)
  save(check,result);print('HOST',e['case'],e['vlen'],e['lmul'],e['factors'],result['status'],out[-600:] if code else '',flush=True);return result
 with ThreadPoolExecutor(max_workers=jobs) as pool:checks=list(pool.map(one,grouped.values()))
 save(RESULTS/('HOST_CHECKS'+('_'+only if only else '')+'.json'),dict(total=len(checks),passed=sum(r['status']=='PASS' for r in checks),checks=checks,datasets=3))
 if any(r['status']!='PASS' for r in checks):raise RuntimeError('Native host validation failed')

if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('stage',choices=['simple','unroll','validate']);p.add_argument('--only');p.add_argument('--jobs',type=int,default=4);a=p.parse_args()
 if a.stage=='validate':validate(a.jobs,a.only)
 else:(generate_simple if a.stage=='simple' else generate_unrolls)(a.only)
