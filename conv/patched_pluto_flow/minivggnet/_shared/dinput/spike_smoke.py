#!/usr/bin/env python3
"""Shared local Spike runtime/driver helpers; no FPGA access."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
import json
import re
import time
from pathlib import Path
import prepare as base
import custom_rvv as gen

ARA=_ws.resource(Path.home()/'ara')
CC=_ws.resource(ARA/'install/riscv-llvm/bin/clang')
SPIKE=_ws.resource(ARA/'install/riscv-isa-sim/bin/spike')
SYSROOT=_ws.resource(ARA/'install/riscv-llvm/riscv64-unknown-elf')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation/spike')
FLAGS=['-march=rv64imafc_zve64f','-mabi=lp64','-mno-relax','-fuse-ld=lld',
       f'--sysroot={SYSROOT}',f'-resource-dir={ARA}/install/riscv-llvm-fp16only-rt/resource-dir',
       '-fno-vectorize','-fno-slp-vectorize','-mllvm','-scalable-vectorization=off',
       '-mllvm','-riscv-v-vector-bits-min=0','-mno-implicit-float','-mcmodel=medany',
       f'-I{ARA}/apps/common','-O3','-g','-fno-fast-math','-ffp-contract=off',
       '-fno-common','-fno-builtin-printf','-Wno-unused-command-line-argument',
       '-DSPIKE=1','-ffunction-sections','-fdata-sections','-std=gnu99',
       '-DPRINTF_DISABLE_SUPPORT_FLOAT','-DPRINTF_DISABLE_SUPPORT_EXPONENTIAL']

def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()

def compile_one(source,target,extra=()):
    cmd=[str(CC),*FLAGS,*extra,'-c',str(source),'-o',str(target)]
    key=hashlib.sha256(source.read_bytes()+json.dumps(cmd).encode()).hexdigest()
    stamp=_ws.resource(target.with_suffix('.key'))
    if not target.exists() or not stamp.exists() or stamp.read_text()!=key:
        assert base.operation(cmd,target.parent,_ws.resource(target.with_suffix('.compile.log')),180)==0,str(target)
        stamp.write_text(key)
    return target

def runtime():
    directory=_ws.resource(OUT/'runtime');directory.mkdir(parents=True,exist_ok=True)
    sources=[_ws.resource(base.ROOT/'input_stationary/spike_crt.S'),_ws.resource(base.ROOT/'input_stationary/spike_runtime.c'),*[_ws.resource(_ws.resource(ARA/'apps/common')/p) for p in ('printf.c','serial.c','string.c')]]
    return [compile_one(s,_ws.resource(directory/(s.stem+'.o'))) for s in sources]

def reference(group,rows):
    row=rows[0];directory=_ws.resource(OUT/group);layout=row['layout'];flat=layout=='flat'
    checker=_ws.resource(base.HERE/('scalar/flat/check_flat.c' if flat else 'validation/check.c'))
    text=checker.read_text().replace('#include "../scalar/dinput.h"','#include "dinput.h"')
    dump='''
  FILE *dump=fopen("reference.bin","wb"); if(!dump)return 4;
  for(size_t z=0;z<size;z++) { float v=(float)ref[z]; if(fwrite(&v,sizeof(v),1,dump)!=1)return 5; }
  if(fclose(dump))return 6;
'''
    text=text.replace('  dinput();',dump+'\n  dinput();')
    source=_ws.resource(directory/'reference.c');source.write_text(text)
    baseline=_ws.resource(Path(row['baseline_source'])).parent if row.get('baseline_source') else _ws.resource(base.TILED/group)
    defs=[f'-D{k}={v}' for k,v in dict(N=row['batch'],**base.LAYERS[row['layer']],NHWC=int(layout=='nhwc')).items()]
    command=['gcc','-O2','-std=c99',*defs,'-I'+str(_ws.resource(base.HERE/('scalar/flat' if flat else 'scalar'))),str(_ws.resource(baseline/'out.c')),'reference.c','-o','reference.check']
    assert base.operation(command,directory,_ws.resource(directory/'reference.build.log'),120)==0
    assert base.operation([str(_ws.resource(directory/'reference.check'))],directory,_ws.resource(directory/'reference.check.log'),180)==0
    assert 'RESULT PASS' in (_ws.resource(directory/'reference.check.log')).read_text()
    assert (_ws.resource(directory/'reference.bin')).stat().st_size==row['batch']*base.LAYERS[row['layer']]['C']*base.LAYERS[row['layer']]['P']*base.LAYERS[row['layer']]['Q']*4
    assembly=_ws.resource(directory/'reference.S')
    assembly.write_text('.section .rodata\n.balign 4\n.global di_expected\ndi_expected:\n.incbin "'+str(_ws.resource(directory/'reference.bin'))+'"\n')
    return compile_one(assembly,_ws.resource(directory/'reference.o')),defs,_ws.resource(base.HERE/('scalar/flat' if flat else 'scalar'))

def driver(rows):
    row=rows[0];layout=row['layout'];flat=layout=='flat'
    baseline=_ws.resource(Path(row['baseline_source'])) if row.get('baseline_source') else _ws.resource(_ws.resource(base.TILED/row['group'])/'out.c')
    declarations='\n'.join(line for line in baseline.read_text().splitlines() if re.match(r'^float [IWO]\[',line))
    lines=['#include <stdint.h>','#include <stddef.h>','#include "printf.h"',f'#include "{"flat.h" if flat else "dinput.h"}"',declarations,'extern const float di_expected[];']
    for r in rows:lines.append(f'void {r["function"]}(void);')
    lines+=['typedef struct {const char *name;void (*fn)(void);} di_case;','static const di_case cases[]={']
    lines += ['{"'+r['name']+'",'+r['function']+'},' for r in rows]
    lines += ['};',r'''
static inline unsigned long instret(void) { unsigned long x; asm volatile("fence; csrr %0, instret" : "=r"(x) :: "memory");return x; }
static int dy(int n,int k,int h,int w) {return n-31+(k*5+h*3+w)%7-3;}
static int fw(int k,int c,int r,int s) {return (k*3+c*5+r*7+s*11)%13-6;}
int main(void) {
  for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P+2;h++)for(int w=0;w<Q+2;w++)
    INPUT(n,k,h,w)=(h>0&&h<=P&&w>0&&w<=Q)?dy(n,k,h-1,w-1):0;
  for(int c=0;c<C;c++)for(int k=0;k<K;k++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
    WEIGHT(c,k,r,s)=fw(k,c,2-r,2-s);
  unsigned failures=0;
  for(unsigned test=0;test<sizeof(cases)/sizeof(cases[0]);test++) {
    for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)OUTPUT(n,c,h,w)=1234567.0f;
''']
    if flat:lines.append('for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=Q;w<WP;w++)O[n][c][h*WP+w]=1234567.0f;')
    lines += [r'''
    unsigned long before=instret();cases[test].fn();unsigned long elapsed=instret()-before;
    size_t checked=0,bad=0;
    for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++) {
      size_t index=(((size_t)n*C+c)*P+h)*Q+w;
      if(OUTPUT(n,c,h,w)!=di_expected[index]) {if(bad<3)printf("BAD n=%d c=%d h=%d w=%d\n",n,c,h,w);bad++;}
      checked++;
    }
''']
    if flat:lines.append('for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=Q;w<WP;w++)if(O[n][c][h*WP+w]==1234567.0f)bad++;')
    lines += [r'''
    printf("CASE %s %s checked=%lu bad=%lu instret=%lu\n",cases[test].name,bad?"FAIL":"PASS",(unsigned long)checked,(unsigned long)bad,elapsed);
    failures+=(bad!=0);
  }
  printf("COMPLETE %u kernels failures=%u datasets=1\n",(unsigned)(sizeof(cases)/sizeof(cases[0])),failures);
  return failures;
}
''']
    return '\n'.join(lines)

def group_check(job,rt,vlens=(256,4096)):
    group,rows=job;directory=_ws.resource(OUT/group)
    result=dict(group=group,complete=False,checks=[])
    try:
        ref,defs,inc=reference(group,rows)
        source=_ws.resource(directory/'main.c');source.write_text(driver(rows))
        objects=[compile_one(source,_ws.resource(directory/'main.o'),[*defs,'-I'+str(inc)]),ref]
        audits=[]
        for row in rows:
            d=_ws.resource(Path(row['directory']));obj=_ws.resource(Path(row['object_path'])) if row.get('object_path') else compile_one(_ws.resource(d/'rvv.c'),_ws.resource(d/'rvv.o'));objects.append(obj)
            dis=base.run([str(_ws.resource(CC.with_name('llvm-objdump'))),'--mattr=+v,+d','-d',str(obj)],capture_output=True,text=True,preexec_fn=base.limit,timeout=60)
            assert dis.returncode==0
            (_ws.resource(d/'disassembly.txt')).write_text(dis.stdout)
            assert not re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+)\s',dis.stdout),'Unexpected double instruction'
            assert not re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s',dis.stdout),'Unexpected whole-register spill'
            audits.append(dict(name=row['name'],sha256=sha(obj),registers_reserved=row['lowering']['registers_reserved'],no_double_instructions=True,no_whole_register_spills=True))
        elf=_ws.resource(directory/'study.elf')
        command=[str(CC),*FLAGS,'-o',str(elf),*map(str,rt+objects),'-static','-nostdlib','-Wl,--gc-sections','-T'+str(_ws.resource(ARA/'apps/riscv-tests/benchmarks/common/test.ld'))]
        assert base.operation(command,directory,_ws.resource(directory/'link.log'),120)==0
        result.update(object_audits=audits,elf_sha256=sha(elf),reference_sha256=sha(_ws.resource(directory/'reference.bin')),link_command=command)
        for vlen in vlens:
            command=[str(SPIKE),'-m64','--isa=rv64imafcv',f'--varch=vlen:{vlen},elen:64',str(elf)]
            log=_ws.resource(directory/f'spike_v{vlen}.log');start=time.monotonic()
            rc=base.operation(command,directory,log,180)
            text=log.read_text();found=re.findall(r'^CASE (\S+) PASS checked=(\d+) bad=0 instret=(\d+)$',text,re.M)
            assert rc==0 and len(found)==len(rows) and 'SPIKE_TRAP' not in text,(rc,text[-1000:])
            assert {name for name,_,_ in found}=={r['name'] for r in rows}
            for name,checked,instructions in found:
                result['checks'].append(dict(name=name,vlen=vlen,result='PASS',checked_elements=int(checked),retired_instructions=int(instructions)))
            base.event(group,'SPIKE_SMOKE_PASS',vlen=vlen,kernels=len(rows),seconds=round(time.monotonic()-start,2))
        result['complete']=True
    except Exception as exc:
        result['error']=repr(exc);base.event(group,'SPIKE_SMOKE_ERROR',error=repr(exc))
    (_ws.resource(directory/'spike.json')).write_text(json.dumps(result,indent=2)+'\n')
    return result
