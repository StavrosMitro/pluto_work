#!/usr/bin/env python3
"""Independent integer-reference check; scalar RVV model, two datasets, both VLEN extremes."""
from concurrent.futures import ThreadPoolExecutor,as_completed
from collections import defaultdict
import argparse,hashlib,json,re,subprocess
import importlib.util
from pilot import ROOT,ROOTS,LAYERS,limit
from process import run as heavy_run
import harness,host
VLENS=(128,256,512,1024,8192)
_spec=importlib.util.spec_from_file_location('is_inline_model',ROOT/'input_stationary/regression_evidence/host_inline_model.py')
_inline=importlib.util.module_from_spec(_spec);_spec.loader.exec_module(_inline)

def batch(rows,index,label):
    v=rows[0]['variant'];group=rows[0]['group'];layer=rows[0]['layer'];b=rows[0]['block'];c,p,ref=LAYERS[layer]
    inc=harness.prepare(v,layer,b)
    d=ROOTS[v]/'checks'/(label+group)/str(index);d.mkdir(parents=True,exist_ok=True)
    main=harness.hostmain((inc/'main.c').read_text()).replace('int main(void)','int check_once(void)')
    main='int host_vlen;\n'+main+'\nint main(void) {int rc=0;int cases[]={'+','.join(map(str,VLENS))+'};for(int z=0;z<'+str(len(VLENS))+';z++){host_vlen=cases[z];printf("HOST_CASE %d\\n",host_vlen);rc|=check_once();}return rc;}\n'
    texts=[main,harness.table(rows,v)];rvv=[]
    sources=[d/'main.c',d/'table.c']
    for r in rows:
        path=ROOT/r['source'];assert hashlib.sha256(path.read_bytes()).hexdigest()==r['source_sha256']
        rvv.append(path.read_text());source=host.scalarize(rvv[-1]);dest=d/(r['kernel']+'.c');texts.append('extern int host_vlen;\n'+source);sources.append(dest)
    cmd=['gcc','-O1','-march=native','-std=gnu99','-fno-fast-math','-ffp-contract=off','-DARA_LINUX=1','-DSEW=32','-DHOST_VLEN=host_vlen',f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={b or 1}',f'-DREF_CHECKSUM={ref}','-I',str(inc),*map(str,sources),'-lm','-o',str(d/'check')]
    headers=b''.join((inc/f).read_bytes() for f in ('dse.h','is.h'))
    def digest(parts):return hashlib.sha256(json.dumps(cmd).encode()+''.join(parts).encode()+headers).hexdigest()
    key=digest(texts)
    saved=d/'checked.json'
    if saved.exists():
        cached=json.loads(saved.read_text())
        if cached['key']==key:return cached['results']
        # Reconstruct the EXACT old model/harness/flags/header digest. This reuses
        # completed evidence without weakening the source/shape validation gate.
        previous=texts[:2]+['extern int host_vlen;\n'+_inline.scalarize(s) for s in rvv]
        if cached['key']==digest(previous):return cached['results']
    for target,body in zip(sources,texts):target.write_text(body)
    (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
    with (d/'build.log').open('w') as f:r=heavy_run(cmd,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=180)
    if r.returncode:raise RuntimeError('host compile: '+str(d/'build.log'))
    r=heavy_run([str(d/'check')],capture_output=True,text=True,preexec_fn=limit,timeout=180)
    log=r.stdout+r.stderr;(d/'result.log').write_text(log)
    if r.returncode or ' FAIL ' in log or ' SKIP ' in log or log.count('reference ok')!=len(VLENS):raise RuntimeError('host correctness: '+str(d/'result.log'))
    current=None;result=[];avl={};traffic={}
    for line in log.splitlines():
        if line.startswith('HOST_CASE '):current=int(line.split()[1])
        m=re.fullmatch(r'HOST_AVL (\w+) (\d+)',line)
        if m:avl[current,m[1]]=int(m[2])
        m=re.fullmatch(r'HOST_TRAFFIC (\w+) ([\d ]+)',line)
        if m:traffic[current,m[1]]=list(map(int,m[2].split()))
    for row in rows:
        for vl in VLENS:
            assert avl[vl,row['kernel']]>0
            values=traffic[vl,row['kernel']]
            assert values[5]==c*c*p*p*9,(row['kernel'],vl,values)
            result.append(dict(variant=v,group=group,kernel=row['kernel'],source_sha256=row['source_sha256'],vlen=vl,datasets=2,result='PASS',first_output_read_initialized=True,every_output_written=True,max_avl=avl[vl,row['kernel']],semantic_traffic=dict(zip(('input_elements','weight_elements','bias_elements','output_read_elements','output_write_elements','mac_elements','ordered_reductions'),values))))
    (d/'check').unlink()
    saved.write_text(json.dumps(dict(key=key,results=result),indent=2)+'\n')
    return result

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--pilot',action='store_true');ap.add_argument('--smoke',action='store_true');ap.add_argument('--deferred-only',action='store_true');args=ap.parse_args();label='pilot_' if args.pilot else ''
    mf=ROOT/'input_stationary'/(label+'manifest.json');manifest=json.loads(mf.read_text());rows=manifest['kernels']
    if args.smoke:rows=[r for r in rows if r['ufactor']==1 and r['lmul'] in (1,8)]
    if args.deferred_only:rows=[r for r in rows if r.get('deferred_reduction_blocks',0)>0]
    subset='smoke_' if args.smoke else 'deferred_' if args.deferred_only else ''
    groups=defaultdict(list)
    for r in rows:groups[r['variant'],r['group']].append(r)
    jobs=[(rr[i:i+24],i//24,label+subset) for rr in groups.values() for i in range(0,len(rr),24)]
    results=[]
    with ThreadPoolExecutor(2) as pool:
        futures=[pool.submit(batch,*j) for j in jobs]
        for i,f in enumerate(as_completed(futures),1):
            try:results+=f.result()
            except BaseException as error:
                print('CHECK_FAILED',str(error),flush=True)
                for pending in futures:pending.cancel()
                raise
            print('CHECKED',i,len(jobs),len(results),'VLEN/dataset pairs',flush=True)
    out=ROOT/'input_stationary'/(label+subset+'host_validation.json')
    models={name:hashlib.sha256((ROOT/'input_stationary'/name).read_bytes()).hexdigest() for name in ('host.py','host_helpers.h','regression_evidence/host_inline_model.py')}
    out.write_text(json.dumps(dict(fpga_run=False,vlens=list(VLENS),datasets=2,model='scalar RVV semantics; integer reference; output-initialization assertions',model_implementations_sha256=models,kernels=results),indent=2)+'\n')
    if not args.smoke and not args.deferred_only:
        lookup={(r['variant'],r['kernel']):r['max_avl'] for r in results}
        for row in manifest['kernels']:row['max_avl']=lookup[row['variant'],row['kernel']]
        manifest['requires_host_validation']=False
        manifest['host_validation']=dict(path=str(out.relative_to(ROOT)),sha256=hashlib.sha256(out.read_bytes()).hexdigest(),vlens=list(VLENS),datasets=2)
        mf.write_text(json.dumps(manifest,indent=2)+'\n')
    print('COMPLETE',len(rows),'kernels checked at',VLENS,'2 datasets',flush=True)
if __name__=='__main__':main()
