#!/usr/bin/env python3
"""Isolated, resumable Spike correctness and retired-instruction study.

Kernel objects use the same no-D flags as the FPGA build. Spike is functional,
not an Ara timing model; the only ranking metric here is retired instructions.
"""
import argparse, concurrent.futures, hashlib, json, re, subprocess, time, threading
from pathlib import Path
from pilot import ROOT, ROOTS, LAYERS, limit
from process import run
from build import CC, SYSROOT, ARA

OUT=ROOT/'input_stationary/spike'
SPIKE=ARA/'install/riscv-isa-sim/bin/spike'
_locks={}
_lock_guard=threading.Lock()
_audits={r['kernel']:r for r in json.loads((ROOT/'input_stationary/binary_audit.json').read_text())}
FLAGS=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','-fuse-ld=lld',
       f'--sysroot={SYSROOT}',f'-resource-dir={ARA}/install/riscv-llvm-fp16only-rt/resource-dir',
       '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
       '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',
       f'-I{ARA}/apps/common','-O3','-g','-fno-fast-math','-ffp-contract=off',
       '-fno-common','-fno-builtin-printf','-Wno-unused-command-line-argument',
       '-DSPIKE=1','-DNUM_DATA=1','-DSEW=32','-ffunction-sections','-fdata-sections',
       '-std=gnu99','-DPRINTF_DISABLE_SUPPORT_FLOAT','-DPRINTF_DISABLE_SUPPORT_EXPONENTIAL']

def digest(data): return hashlib.sha256(data).hexdigest()
def compile_one(source,target,extra=()):
    cmd=[str(CC),*FLAGS,*extra,'-c',str(source),'-o',str(target)]
    stamp=target.with_suffix('.key');key=digest(source.read_bytes()+json.dumps(cmd).encode())
    if target.exists() and stamp.exists() and stamp.read_text()==key:return target
    target.parent.mkdir(parents=True,exist_ok=True)
    with target.with_suffix('.log').open('w') as f:
        run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=180)
    stamp.write_text(key);return target

def runtime():
    obj=OUT/'runtime';obj.mkdir(parents=True,exist_ok=True)
    srcs=[ROOT/'input_stationary/spike_crt.S',ROOT/'input_stationary/spike_runtime.c',
          ARA/'apps/common/printf.c',ARA/'apps/common/serial.c',ARA/'apps/common/string.c']
    return [compile_one(s,obj/(s.stem+'.o')) for s in srcs]

def driver(rows,variant,main):
    # Reuse the independent reference, padding/packing and poison comparison.
    text=main.read_text()
    # Keep helper routines; replace only the old entry point.
    text=text[:text.index('int main(void)')]
    lines=[text]
    for r in rows:lines.append(f'void dse_{r["kernel"]}(void);')
    lines+=['typedef struct { const char *name; void (*fn)(void); unsigned long min_vl; int lmul; } spike_case;',
            'static const spike_case cases[]={']
    lines += ['{"%s",dse_%s,%d,%d},'%(r['kernel'],r['kernel'],r.get('min_vl',0),r['lmul']) for r in rows]
    lines += ['};',r'''
static inline unsigned long spike_instret(void) {
  unsigned long value;
  asm volatile("fence; csrr %0, instret" : "=r"(value) :: "memory");
  return value;
}
int main(void) {
  unsigned long vl1;
  asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vl1));
  printf("SPIKE_STUDY VLEN=%lu DATASETS=1 metric=retired_instructions\n",vl1*32);
  fill_pluto(); scalar_conv_ref();
''']
    lines += ['load_arrays();' if variant=='nchw' else 'pack();']
    checksum='PLUTO_CHECKSUM' if variant=='nchw' else 'REF_CHECKSUM'
    lines += [f'if (ref_checksum() != {checksum}) {{ printf("REFERENCE WRONG\\n"); return 249; }}']
    compare='compare_with_ref(cases[i].name)' if variant=='nchw' else 'compare_with_ref(cases[i].name,0)'
    lines += ['int fails=0;', 'for (unsigned i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {',
              'if (vl1*cases[i].lmul < cases[i].min_vl) { printf("RESULT %s SKIP 0 0\\n",cases[i].name); continue; }',
              'poison_outputs();',
              'printf("BEGIN %s\\n",cases[i].name);',
              'unsigned long start=spike_instret(); cases[i].fn();',
              'unsigned long count=spike_instret()-start;',
              f'int bad={compare}; fails+=(bad!=0);',
              'printf("RESULT %s %s %lu %d\\n",cases[i].name,bad?"FAIL":"PASS",count,bad);',
              '}', 'printf("COMPLETE %lu kernels %d failures reference ok\\n",',
              '(unsigned long)(sizeof(cases)/sizeof(cases[0])), fails);',
              'return fails>248?248:fails;', '}']
    return '\n'.join(lines)+'\n'

def build_batch(rows,rt):
    r=rows[0];v=r['variant'];group=r['group'];c,p,ref=LAYERS[r['layer']]
    name=v+'_'+group+'_'+digest(json.dumps([x['kernel'] for x in rows]).encode())[:12]
    out=OUT/'build'/name;out.mkdir(parents=True,exist_ok=True)
    layout=r.get('layout',v)
    inc=ROOTS[v]/'harness'/group if v in ROOTS else ROOT/r['harness_main']
    # Header is copied, never mutate the prepared FPGA/native harnesses.
    (out/'dse.h').write_bytes((inc/'dse.h' if v in ROOTS else ROOT/r['harness_header']).read_bytes())
    (out/'is.h').write_text('#include "dse.h"\n')
    extra=[f'-I{out}',f'-DLC={c}',f'-DLK={c}',f'-DLP={p}',f'-DLQ={p}',f'-DBLK={r["block"] or 1}',f'-DREF_CHECKSUM={ref}']
    main=out/'main.c';main.write_text(driver(rows,layout,inc/'main.c' if v in ROOTS else inc))
    objects=[compile_one(main,out/'main.o',extra)]
    for row in rows:
        source=ROOT/row['source'];assert digest(source.read_bytes())==row['source_sha256']
        existing=ROOTS[v]/'obj'/group/(row['kernel']+'.o') if v in ROOTS else None
        # Reuse exact prepared, audited FPGA kernel object where present.
        if existing is not None and existing.exists():
            assert digest(existing.read_bytes())==_audits[row['kernel']]['object_sha256']
            objects.append(existing)
        else:
            if v not in ROOTS:
                staged=out/(row['kernel']+'.c')
                staged.write_text(re.sub(r'#include "(?:\.\./)+dse.h"','#include "dse.h"',source.read_text()))
                source=staged
            objects.append(compile_one(source,out/(row['kernel']+'.o'),extra))
    elf=out/'study.elf'
    cmd=[str(CC),*FLAGS,'-o',str(elf),*map(str,rt+objects),'-static','-nostdlib',
         '-Wl,--gc-sections','-T'+str(ARA/'apps/riscv-tests/benchmarks/common/test.ld')]
    key=digest(json.dumps(cmd).encode()+b''.join(x.read_bytes() for x in rt+objects))
    stamp=out/'link.key'
    if not elf.exists() or not stamp.exists() or stamp.read_text()!=key:
        with (out/'link.log').open('w') as f:run(cmd,stdout=f,stderr=subprocess.STDOUT,check=True,preexec_fn=limit,timeout=120)
        stamp.write_text(key)
    return name,elf

def execute(rows,rt,vlen,timeout):
    batch_key=(rows[0]['variant'],rows[0]['group'],tuple(r['kernel'] for r in rows))
    with _lock_guard:lock=_locks.setdefault(batch_key,threading.Lock())
    with lock:name,elf=build_batch(rows,rt)
    out=OUT/'runs';out.mkdir(parents=True,exist_ok=True)
    record=out/(name+f'_v{vlen}.json');log=record.with_suffix('.log')
    cmd=[str(SPIKE),'-m64','--isa=rv64imafcv','--varch='+f'vlen:{vlen},elen:64',str(elf)]
    key=digest(elf.read_bytes()+SPIKE.read_bytes()+json.dumps(cmd).encode())
    if record.exists():
        old=json.loads(record.read_text())
        if old.get('key')==key and old.get('complete'):return old
    start=time.monotonic();rc=None;timedout=False
    try:
        with log.open('w') as f:
            rc=run(cmd,stdout=f,stderr=subprocess.STDOUT,preexec_fn=limit,timeout=timeout).returncode
    except subprocess.TimeoutExpired:timedout=True
    text=log.read_text();parsed={m[0]:dict(result=m[1],instructions=int(m[2]),mismatches=int(m[3])) for m in re.findall(r'^RESULT (\S+) (PASS|FAIL|SKIP) (\d+) (\d+)$',text,re.M)}
    complete=rc==0 and len(parsed)==len(rows) and bool(re.search(r'^COMPLETE \d+ kernels 0 failures reference ok$',text,re.M)) and all(x['result'] in ('PASS','SKIP') for x in parsed.values())
    result=dict(key=key,command=cmd,elf_sha256=digest(elf.read_bytes()),vlen=vlen,returncode=rc,timeout=timedout,complete=complete,seconds=time.monotonic()-start,
                datasets=1,metric='retired_instructions',log=str(log.relative_to(ROOT)),kernels=[dict(**r,**parsed.get(r['kernel'],dict(result='NOT_COMPLETED'))) for r in rows])
    record.write_text(json.dumps(result,indent=2)+'\n')
    print(name,'VLEN',vlen,'PASS',sum(x['result']=='PASS' for x in parsed.values()),'/',len(rows),'rc',rc,'sec',round(result['seconds'],2),flush=True)
    return result

def baselines():
    rows=[]
    # The frozen previous FPGA NCHW study: 200 conv1_2 + transferred top 100 conv2_2.
    for layer in LAYERS:
        if layer=='conv1_2':
            sources=(ROOT/'fpga/selections/nchw_200/sources.txt').read_text().splitlines()
            tables='\n'.join((ROOT/'fpga/selections/nchw_200'/f).read_text() for f in ('kernels.c','kernels_pluto.c'))
            header='nchw/dse.h';main='nchw/main.c'
        else:
            sources=[str(p.relative_to(ROOT)) for p in (ROOT/'fpga/layers/conv2_2/nchw/kernels').glob('*.c')]
            tables='\n'.join((ROOT/'fpga/layers/conv2_2/nchw'/f).read_text() for f in ('kernels.c','kernels_pluto.c'))
            header='fpga/layers/conv2_2/nchw/dse.h';main='fpga/layers/conv2_2/nchw/main.c'
        for path in sources:
            source=ROOT/path;name=source.stem
            match=re.search(r'\{"'+re.escape(name)+r'",\s*dse_\w+,([^}]+)\}',tables)
            assert match,name
            vals=[int(x.strip()) for x in match[1].split(',') if x.strip()]
            rows.append(dict(variant='os_nchw',layout='nchw',group=layer,layer=layer,block=0,kernel=name,lmul=vals[0],mode='sl' if vals[-2] else 'ld',min_vl=vals[-1],
                             source=path,source_sha256=digest(source.read_bytes()),harness_main=main,harness_header=header,stationarity='previous unrolled output stationary'))
    scheduled=json.loads((ROOT/'nchwc/scheduled/manifest.json').read_text())['kernels']
    for family in ('os_nchwc_scheduled','os_nchwc_rb'):
        sources=[ROOT/'nchwc/scheduled/kernels'/r['group']/(r['kernel']+'.c') for r in scheduled if r['mode']=='db'] if family.endswith('scheduled') else sorted((ROOT/'nchwc/kernels').glob('*/*_db.c'))
        for source in sources:
            name=source.stem;group=source.parent.name;layer=group.rsplit('_B',1)[0];b=int(group.rsplit('_B',1)[1]);lmul=int(re.search(r'_m(\d)_',name)[1])
            rows.append(dict(variant=family,layout='nchwc_output',group=group,layer=layer,block=b,kernel=name,lmul=lmul,mode='db',source=str(source.relative_to(ROOT)),source_sha256=digest(source.read_bytes()),harness_main='nchwc/main.c',harness_header='nchwc/dse.h',stationarity='previous unrolled output stationary'))
    return rows

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--vlens',nargs='+',type=int,default=[256,4096]);ap.add_argument('--limit',type=int);ap.add_argument('--batch',type=int,default=24);ap.add_argument('--timeout',type=int,default=600);ap.add_argument('--baselines',action='store_true');ap.add_argument('--only-baselines',action='store_true');args=ap.parse_args()
    OUT.mkdir(parents=True,exist_ok=True)
    rows=json.loads((ROOT/'input_stationary/manifest.json').read_text())['kernels']
    if args.only_baselines:rows=baselines()
    elif args.baselines:rows+=baselines()
    if args.limit:
        # Pilot: sample every vectorization path, both layers and all LMULs.
        by={}
        for r in rows:by.setdefault((r['variant'],r['layer'],r['lmul']),r)
        rows=list(by.values())[:args.limit]
    groups={}
    for r in rows:groups.setdefault((r['variant'],r['group']),[]).append(r)
    batches=[rr[i:i+args.batch] for rr in groups.values() for i in range(0,len(rr),args.batch)]
    (OUT/('baseline_inventory.json' if args.only_baselines else 'inventory.json')).write_text(json.dumps(rows,indent=2)+'\n')
    rt=runtime();jobs=[(b,v) for v in args.vlens for b in batches]
    results=[]
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        futures=[pool.submit(execute,b,rt,v,args.timeout) for b,v in jobs]
        for future in concurrent.futures.as_completed(futures):
            try:
                r=future.result();results.append(r)
                if not r['complete']:raise RuntimeError('Spike batch failed: '+r['log'])
            except BaseException:
                for pending in futures:pending.cancel()
                raise
    target=OUT/('pilot_summary.json' if args.limit else 'baseline_summary.json' if args.only_baselines else 'summary.json')
    target.write_text(json.dumps(dict(datasets=1,metric='retired_instructions',vlens=args.vlens,complete=True,checks=sum(len(r['kernels']) for r in results),results=results),indent=2)+'\n')
    print('COMPLETE',len(results),'batches',sum(len(r['kernels']) for r in results),'kernel/VLEN checks',flush=True)
if __name__=='__main__':main()
