#!/usr/bin/env python3
"""Standalone coroni checks: host semantic model, both RVV ABIs, real Spike.

Prepare locally; execute remotely without pycparser. Native expected data come
from the independently checked H3 tiled source and stay on the remote host.
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import time

HERE = Path(__file__).resolve().parent
ARRAYS = ['O','R','Xnorm','Y','P','PoolIdx','bn_mean','bn_var',
          'bn_running_mean','bn_running_var']
HOST = ['gcc','-O2','-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize',
        '-fno-unroll-loops','-fsanitize=bounds','-fno-sanitize-recover=bounds']

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def write(p,v): Path(p).write_text(json.dumps(v,indent=2)+'\n')

def prepare(stage='simple',layouts=None):
    import run
    checker=run.load_module('rvv_pool_checker',HERE.parent/'pooling_20261116/check.py')
    cases=json.loads((HERE/'cases.json').read_text())
    if stage in ('asm','placement'):
        import asm_flow
        rows=json.loads((HERE/'ASM_SIMPLE.json').read_text())
        if stage=='asm':
            rows+=json.loads((HERE/'ASM_PILOT.json').read_text())
            if (HERE/'ASM_CONTROLS.json').exists():rows+=json.loads((HERE/'ASM_CONTROLS.json').read_text())
    else:rows=json.loads((HERE/('RVV.json' if stage=='simple' else 'UNROLL.json')).read_text())
    if layouts:rows=[r for r in rows if r['layout']in layouts]
    base=HERE/('validation_simple_placement' if stage=='placement' else 'validation_asm' if stage=='asm' else 'validation_rvv' if stage=='simple' else 'validation_unroll');base.mkdir(exist_ok=True)
    arrays=ARRAYS+(['bn_sum','bn_sqsum','bn_invstd'] if stage=='placement' else [])
    for row in rows:
        case=next(c for c in cases if c['layout']==row['layout'] and c['variant']==row['variant'])
        identity=row['layout']+'_'+row['variant']+('_'+Path(row['source']).stem if stage in ('asm','placement') else '_u'+str(row['unroll_factor']) if stage=='unroll' else '')
        job=base/identity;job.mkdir(exist_ok=True)
        source=run.ROOT/row['source']
        shutil.copyfile(source,job/'source.c')
        shutil.copyfile(HERE/'fusion_rvv.h' if stage in ('asm','placement') else source.parent/'fusion_rvv.h',job/'fusion_rvv.h')
        if stage in ('asm','placement'):
            (job/'host_source.c').write_text(asm_flow.host_source(row))
            row['host_source_sha256']=sha(job/'host_source.c')
        driver=checker.harness(case,'host_source.c' if stage in ('asm','placement') else 'source.c')
        (job/'check.c').write_text(driver)
        prefix=driver.split('forward_relu_bn_pool();',1)[0]+'forward_relu_bn_pool();\n'
        # Full observable state, all FP values compared by their 32-bit encoding.
        declarations='extern const unsigned char expected[];\n'
        words='+'.join('sizeof('+a+')' for a in arrays)
        compare='size_t bad=0;const unsigned char *want=expected+(size_t)d*('+words+');\n'
        for a in arrays:
            compare+='for(size_t q=0;q<sizeof('+a+');q++)bad+=((const unsigned char*)'+a+')[q]!=want[q];want+=sizeof('+a+');\n'
        compare+='printf_("RVV_CHECK data=%d bad=%lu\\n",d,(unsigned long)bad);if(bad)return 1;\n}\nprintf_("RVV PASS\\n");return 0;\n}\n'
        spike=prefix.replace('#include "host_source.c"','#include "source.c"').replace('#include <stdio.h>','#include <printf.h>\n'+declarations)+compare
        (job/'spike.c').write_text(spike)
        row.update(identity=job.name,source_sha256=sha(job/'source.c'),
                   header_sha256=sha(job/'fusion_rvv.h'),driver_sha256=sha(job/'check.c'),
                   spike_driver_sha256=sha(job/'spike.c'))
        if row['variant']=='H3':
            ref=base/('reference_'+row['layout']);ref.mkdir(exist_ok=True)
            shutil.copyfile(run.ROOT/case['directory']/'tiled.c',ref/'source.c')
            dump=prefix.replace('#include "host_source.c"','#include "source.c"')+'FILE *f=fopen(d?"expected.bin":"expected.bin",d?"ab":"wb");if(!f)return 2;\n'
            for a in arrays:dump+='if(fwrite('+a+',1,sizeof('+a+'),f)!=sizeof('+a+'))return 3;\n'
            dump+='if(fclose(f))return 4;\n}\nreturn 0;\n}\n'
            (ref/'dump.c').write_text(dump)
            write(ref/'reference.json',dict(source_sha256=sha(ref/'source.c'),
                original=case['directory']+'/tiled.c',independent_validation=case['tiled_numerical_validation'],
                dump_sha256=sha(ref/'dump.c')))
    write(base/'jobs.json',rows)
    return rows

def call(cmd,job,log,timeout=600):
    started=time.time()
    try:
        r=subprocess.run([str(x) for x in cmd],cwd=job,stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,universal_newlines=True,timeout=timeout)
        out,code=r.stdout,r.returncode
    except subprocess.TimeoutExpired as e:
        out=(e.stdout or b'').decode(errors='replace') if isinstance(e.stdout,bytes) else e.stdout or ''
        out+='\nTIMEOUT';code=124
    (job/log).write_text(out)
    return dict(command=[str(x) for x in cmd],exit_code=code,seconds=round(time.time()-started,3),output=out)

def execute(base,jobs,vlens):
    base=Path(base).resolve();rows=json.loads((base/'jobs.json').read_text())
    ara=Path('/home/smitropoulos/ara_alnet')
    os.environ['PATH']=str(ara/'install/riscv-isa-sim/bin')+':'+os.environ.get('PATH','')
    cc=ara/'install/riscv-llvm/bin/clang'
    objdump=ara/'install/riscv-llvm/bin/llvm-objdump'
    fr=Path('/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113/runtime')
    sr=Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime')
    common=['-mno-relax','--sysroot='+str(ara/'install/riscv-llvm/riscv64-unknown-elf'),
        '-fno-vectorize','-fno-slp-vectorize','-mcmodel=medany','-O2','-fno-fast-math',
        '-ffp-contract=off','-fno-common','-fno-builtin-printf','-ffunction-sections',
        '-fdata-sections','-std=gnu99','-I'+str(fr/'include')]
    if any(r.get('placement_review') for r in rows):
        common+=['-mllvm','-scalable-vectorization=off','-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float']
    sf=['-march=rv64gcv_zfh_zvfh','-mabi=lp64d','-DSPIKE=1']+common
    ff=['-march=rv64imafc_zve64f','-mabi=lp64','-DFPGA=1']+common
    # References are generated once per layout, outside the simulator.
    refs={}
    for layout in sorted(set(r['layout'] for r in rows)):
        job=base/('reference_'+layout);meta=json.loads((job/'reference.json').read_text())
        assert meta['independent_validation']=='PASS' and sha(job/'source.c')==meta['source_sha256']
        assert sha(job/'dump.c')==meta['dump_sha256']
        b=call(HOST+['dump.c','-lm','-o','dump'],job,'build.log')
        if b['exit_code']:raise RuntimeError(b['output'])
        d=call([job/'dump'],job,'dump.log')
        if d['exit_code']:raise RuntimeError(d['output'])
        refs[layout]=dict(meta,expected_sha256=sha(job/'expected.bin'),bytes=(job/'expected.bin').stat().st_size)
        print(layout,'native reference ready',flush=True)
    def one(row):
        job=base/row['identity'];assert sha(job/'source.c')==row['source_sha256']
        assert sha(job/'fusion_rvv.h')==row['header_sha256']
        assert sha(job/'check.c')==row['driver_sha256'] and sha(job/'spike.c')==row['spike_driver_sha256']
        if 'host_source_sha256'in row:assert sha(job/'host_source.c')==row['host_source_sha256']
        result=dict(identity=row['identity'],layout=row['layout'],variant=row['variant'],
            source=row['source'],source_sha256=row['source_sha256'],header_sha256=row['header_sha256'],
            host_model={},compile={},spike={},fpga_executed=False)
        if 'host_source_sha256'in row:result['host_source_sha256']=row['host_source_sha256']
        previous=json.loads((job/'CHECK.json').read_text()) if (job/'CHECK.json').exists() else {}
        same=(previous.get('source_sha256')==row['source_sha256'] and
              previous.get('header_sha256')==row['header_sha256'] and
              previous.get('driver_sha256')==row['driver_sha256'] and
              previous.get('host_source_sha256')==row.get('host_source_sha256'))
        result['driver_sha256']=row['driver_sha256']
        if same and previous.get('host_model',{}).get('status')=='PASS':
            h=previous['host_model'];h['reused_matching_pass']=True
        else:
            b=call(HOST+['-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=17','check.c','-lm','-o','host_check'],job,'host_build.log')
            h=call([job/'host_check'],job,'host_result.log') if b['exit_code']==0 else b
        passed=h['exit_code']==0 and h['output'].count('POOL_CHECK data=')==3 and 'bad=0' in h['output']
        result['host_model']=dict(h,status='PASS' if passed else 'FAIL',vlmax=17,actual_rvv_execution=False)
        print(row['identity'],'HOST',result['host_model']['status'],flush=True)
        for mode,flags in [('spike',sf),('fpga',ff)]:
            b=call([cc]+flags+['-c','source.c','-o',mode+'.o'],job,mode+'_build.log')
            audit={}
            if not b['exit_code']:
                a=call([objdump,'-d',mode+'.o'],job,mode+'_asm.txt')
                audit=dict(ordered_reductions=len(re.findall(r'\bvfredosum\.',a['output'])),
                    vector_multiply=len(re.findall(r'\bvfmul\.',a['output'])),
                    vector_fma=len(re.findall(r'\bvfm(?:acc|add|sub)\.',a['output'])),
                    vector_spill_instructions=len(re.findall(r'\bv(?:s[1248]r|l[1248]re\d+)\.v',a['output'])))
            fma_ok=(audit.get('vector_fma',0)>0) if row.get('vector_fma_expected') else audit.get('vector_fma')==0
            result['compile'][mode]=dict(b,status='PASS' if b['exit_code']==0 and fma_ok else 'FAIL',audit=audit)
            if row.get('placement_review') and b['exit_code']==0:
                call([cc]+flags+['-gline-tables-only','-fverbose-asm','-S','source.c','-o',mode+'.s'],job,mode+'_machine_build.log')
        if all(x['status']=='PASS' for x in result['compile'].values()):
            expected=base/('reference_'+row['layout'])/'expected.bin'
            (job/'expected.S').write_text('.section .rodata\n.balign 128\n.global expected\nexpected:\n.incbin "'+str(expected)+'"\n')
            rt=[sr/x for x in ['crt.S.o.spike','syscalls.c.o.spike','util.c.o.spike','printf.c.o.spike','serial.c.o.spike']]
            # Source included by driver; do not link the separate audit object.
            b=call([cc]+sf+['-fuse-ld=lld','spike.c','expected.S']+rt+
                ['-static','-nostartfiles','-nostdlib','-T'+str(sr/'test.ld'),'-Wl,--gc-sections',
                 '-L'+str(ara/'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'),'-lm','-o','spike.elf'],job,'link.log')
            result['link']=b
            if not b['exit_code']:
                for vlen in [row['vlen']] if row.get('assembly_only') else vlens if row['variant']=='H1' else vlens[:1]:
                    s=call([ara/'install/riscv-isa-sim/bin/spike','-m128','--isa=rv64gcv_zfh',
                        '--varch=vlen:'+str(vlen)+',elen:64',job/'spike.elf'],job,'spike_'+str(vlen)+'.log',1800)
                    ok=s['exit_code']==0 and len(re.findall(r'RVV_CHECK data=\d bad=0',s['output']))==3 and 'RVV PASS' in s['output']
                    unsupported='vlen must be <= 4096' in s['output']
                    result['spike'][str(vlen)]=dict(s,status='UNSUPPORTED_VLEN' if unsupported else 'PASS' if ok else 'FAIL',datasets=0 if unsupported else 3)
                    print(row['identity'],'SPIKE',vlen,result['spike'][str(vlen)]['status'],flush=True)
        result['status']='PASS' if (passed and all(x['status']=='PASS' for x in result['compile'].values()) and
            result['spike'] and all(x['status']=='PASS' for x in result['spike'].values())) else 'FAIL'
        if (passed and all(x['status']=='PASS' for x in result['compile'].values()) and result['spike'] and
            all(x['status']=='UNSUPPORTED_VLEN' for x in result['spike'].values())):
            result['status']='HOST_COMPILE_PASS_SPIKE_UNSUPPORTED'
        write(job/'CHECK.json',result);return result
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:checked=list(pool.map(one,rows))
    report=dict(checks=checked,total=len(checked),passed=sum(x['status']=='PASS' for x in checked),
        references=refs,compiler=str(cc),compiler_sha256=sha(cc),fpga_executed=False)
    write(base/'CHECKS.json',report);print(report['passed'],'/',report['total'],flush=True)
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('action',choices=['prepare','execute'])
    p.add_argument('--stage',choices=['simple','unroll','asm','placement'],default='asm')
    p.add_argument('--layouts',nargs='+',choices=['NCHW','FLAT','NHWC'])
    p.add_argument('--directory',type=Path);p.add_argument('--jobs',type=int,default=6)
    p.add_argument('--vlens',nargs='+',type=int,default=[512,2048]);a=p.parse_args()
    assert 1<=a.jobs<=30
    if a.action=='prepare':print(len(prepare(a.stage,a.layouts)),'RVV jobs prepared')
    else:execute(a.directory or HERE/('validation_simple_placement' if a.stage=='placement' else 'validation_asm' if a.stage=='asm' else 'validation_rvv' if a.stage=='simple' else 'validation_unroll'),a.jobs,a.vlens)
