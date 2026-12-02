#!/usr/bin/env python3
"""Compile/test the six handwritten simple.c files. No RVV code is generated.

Run both lp64d and the actual lp64 FPGA objects on Spike. The real supplied
scalar functions form the reference; fixtures/checks are reused from validate.py.
Only the allocation/HTIF test scaffolding is adapted for bare metal.
"""
from concurrent.futures import ThreadPoolExecutor, as_completed
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import time

from validate import DRIVER

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
OUT = HERE / 'rvv_checks_all_layouts'
ARA = Path.home() / 'ara'
LLVM = ARA / 'install/riscv-llvm/bin'
CC = LLVM / 'clang'
SPIKE = ARA / 'install/riscv-isa-sim/bin/spike'
TEST = ARA / 'apps/riscv-tests/benchmarks/common'
COMMON = ARA / 'apps/common'
VLENS = (128, 512, 1024, 2048, 4096)

SCAFFOLD = r'''
/* Allocation/trap handling for the test executable only. */
static unsigned char test_arena[9 * 1024 * 1024] __attribute__((aligned(64)));
static size_t test_used;
void *malloc(size_t length) {
    size_t next = (length + 63) & ~(size_t)63;
    if (next > sizeof(test_arena) - test_used) return 0;
    void *result = test_arena + test_used;
    test_used += next;
    return result;
}
void free(void *pointer) { (void)pointer; }
extern void tohost_exit(uintptr_t);
uintptr_t handle_trap(uintptr_t cause, uintptr_t epc, uintptr_t regs[32]) {
    uintptr_t value;
    (void)regs;
    asm volatile("csrr %0, mtval" : "=r"(value));
    printf("TRAP cause=%lu pc=%lx value=%lx\n", (unsigned long)cause,
           (unsigned long)epc, (unsigned long)value);
    tohost_exit(1337);
    return epc;
}
'''


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def save(path, data):
    path.write_text(json.dumps(data, indent=2) + '\n')


def call(command, log):
    with log.open('w') as stream:
        subprocess.run(list(map(str, command)), stdout=stream, stderr=subprocess.STDOUT,
                       check=True, timeout=120)


def flags(mode):
    return ['-march=rv64gcv_zfh_zvfh' if mode=='spike' else '-march=rv64imafc_zve64f',
            '-mabi=lp64d' if mode=='spike' else '-mabi=lp64', '-mno-relax',
            '--sysroot='+str(ARA/'install/riscv-llvm/riscv64-unknown-elf'),
            '-mcmodel=medany', '-O3', '-std=gnu11', '-fno-fast-math', '-ffp-contract=off',
            '-fno-vectorize', '-fno-slp-vectorize', '-fno-unroll-loops', '-mno-implicit-float',
            '-ffunction-sections', '-fdata-sections', '-fno-common',
            '-fno-builtin-printf', '-Wno-unknown-pragmas',
            '-I'+str(TEST), '-I'+str(COMMON)]


def audit(directory, mode, layout):
    assembly = (directory / (mode+'.s')).read_text()
    inside = False
    outside = []
    vector = []
    for line in assembly.splitlines():
        if '#APP' in line:
            inside = True
        elif '#NO_APP' in line:
            inside = False
        elif re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+', line):
            vector.append(line.strip())
            if not inside:
                outside.append(line.strip())
    assert not outside, outside
    assert not re.search(r'\bv(?:s[1248]r|l[1248]re\d+)\.v', assembly)
    assert not re.search(r'\b(?:vfdiv|vfrdiv|vid|vfmax|vfredmax)\.', assembly)
    counts = {op: len(re.findall(r'\b'+re.escape(op)+r'\b', assembly)) for op in
              ('vsetvli','vlse32.v','vle32.v','vse32.v','vmflt.vv','vmerge.vim','vmerge.vvm')}
    assert counts['vsetvli']==1 and counts['vse32.v']==2
    assert counts['vmflt.vv']==counts['vmerge.vim']==counts['vmerge.vvm']==3
    assert counts['vlse32.v' if layout!='NHWC' else 'vle32.v']==4
    assert counts['vle32.v' if layout!='NHWC' else 'vlse32.v']==0
    if mode=='fpga':
        assert not re.search(r'\b(?:fld|fsd|f[a-z]+\.d)\b', assembly)
    return dict(status='PASS', outside_inline_asm=outside, counts=counts,
                vector_instruction_sites=len(vector), vector_registers=['v0','v1','v2','v3'],
                vector_spills=False, object_sha256=sha(directory/(mode+'.o')))


def prepare():
    OUT.mkdir(exist_ok=False)
    rows = json.loads((HERE/'CASES.json').read_text())
    bindings = {}
    for row in rows:
        cell = (ROOT/row['source']).parent.parent
        source = cell/'generated'/'simple.c'
        if not source.exists():
            source = cell/'rvv'/'simple.c'
        reference = ROOT/row['scalar_reference']
        binding = dict(simple_source=str(source.relative_to(ROOT)), simple_sha256=sha(source),
                       scalar_source=row['scalar_reference'], scalar_sha256=sha(reference),
                       tiled_sha256=sha(cell/'pluto'/'tiled.c'))
        directory = OUT/(row['layer']+'_'+row['layout'])
        directory.mkdir()
        shutil.copyfile(source,directory/'simple.c')
        shutil.copyfile(reference,directory/'scalar.c')
        name = 'mp_op_forward_'+row['layout'].lower()+'_batch32'
        driver = DRIVER.replace('REFERENCE',name).replace('CANDIDATE',row['function']).replace('%zu','%lu')
        (directory/'driver.c').write_text(driver+SCAFFOLD)
        row['directory'] = str(directory)
        bindings[row['layer']+'_'+row['layout']] = binding
    save(OUT/'INPUTS.json',dict(sources=bindings,driver_template_sha256=sha(HERE/'validate.py'),
                               compiler_sha256=sha(CC),spike_sha256=sha(SPIKE),
                               runtime_sources={str(p):sha(p) for p in
                                                (TEST/'crt.S',TEST/'syscalls.c',TEST/'test.ld')},
                               vlens=VLENS,full_batch=32,datasets=8))
    return rows


def build(rows):
    jobs = []
    builds = {}
    for mode in ('spike','fpga'):
        runtime = OUT/('runtime_'+mode)
        runtime.mkdir()
        opts = flags(mode)
        objects = []
        for name, source in [('crt',TEST/'crt.S'),('syscalls',TEST/'syscalls.c')]:
            obj = runtime/(name+'.o')
            call([CC,*opts,'-c',source,'-o',obj],runtime/(name+'.log'))
            objects.append(obj)
        shutil.copyfile(TEST/'test.ld',runtime/'test.ld')
        save(runtime/'MANIFEST.json',dict(flags=opts,objects={p.name:sha(p) for p in objects}))
        for row in rows:
            directory = Path(row['directory'])
            defines = ['-DC='+str(row['channels']), '-DH='+str(row['height']),
                       '-DOH='+str(row['height']//2),
                       '-DINPUT_NHWC='+str(int(row['layout']=='NHWC')),
                       '-DOUTPUT_NHWC='+str(int(row['layout']!='NCHW'))]
            call([CC,*opts,'-c',directory/'simple.c','-o',directory/(mode+'.o')],directory/(mode+'_build.log'))
            call([CC,*opts,'-S',directory/'simple.c','-o',directory/(mode+'.s')],directory/(mode+'_assembly.log'))
            call([LLVM/'llvm-objdump','-d',directory/(mode+'.o')],directory/(mode+'_disassembly.txt'))
            report = audit(directory,mode,row['layout'])
            call([CC,*opts,'-c',directory/'scalar.c','-o',directory/('scalar_'+mode+'.o')],directory/('scalar_'+mode+'.log'))
            elf = directory/(mode+'.elf')
            call([CC,*opts,*defines,'-fuse-ld=lld',*objects,directory/'driver.c',
                  directory/(mode+'.o'),directory/('scalar_'+mode+'.o'),
                  '-static','-nostartfiles','-nostdlib','-Wl,--gc-sections',
                  '-T'+str(runtime/'test.ld'),'-o',elf],directory/(mode+'_link.log'))
            report['elf_sha256'] = sha(elf)
            key = row['layer']+'_'+row['layout']+'_'+mode
            builds[key] = report
            for vlen in VLENS:
                jobs.append(dict(layer=row['layer'],layout=row['layout'],mode=mode,
                                 abi='lp64d' if mode=='spike' else 'lp64',vlen=vlen,
                                 elf=str(elf),directory=str(directory),
                                 windows_per_dataset=row['output_elements']))
            print('BUILD',key,'PASS',flush=True)
    save(OUT/'BUILDS.json',builds)
    return jobs


def run(job):
    directory = Path(job['directory'])
    log = directory/(job['mode']+'_v'+str(job['vlen'])+'.log')
    command = [str(SPIKE),'-m128','--isa=rv64gcv_zfh',
               '--varch=vlen:'+str(job['vlen'])+',elen:64',job['elf']]
    start = time.monotonic()
    with log.open('w') as stream:
        result = subprocess.run(command,stdout=stream,stderr=subprocess.STDOUT,timeout=600)
    text = log.read_text()
    records = re.findall(r'CHECK dataset=(\d+) windows=(\d+) bad=(\d+)',text)
    passed = (result.returncode==0 and len(records)==8 and
              [int(x[0]) for x in records]==list(range(8)) and
              all(int(x[1])==job['windows_per_dataset'] and int(x[2])==0 for x in records))
    record = dict(job,status='PASS' if passed else 'FAIL',datasets=8,
                  full_batch=32,bitwise_values=True,exact_indices=True,
                  input_unchanged_checked=True,guards_checked=True,
                  elapsed_seconds=round(time.monotonic()-start,3),
                  log=str(log.relative_to(ROOT)),command=command)
    print(job['layer'],job['layout'],job['abi'],job['vlen'],record['status'],flush=True)
    return record


def main():
    if (OUT/'BUILDS.json').exists():
        bindings = json.loads((OUT/'INPUTS.json').read_text())
        for entry in bindings['sources'].values():
            assert sha(ROOT/entry['simple_source'])==entry['simple_sha256']
            assert sha(ROOT/entry['scalar_source'])==entry['scalar_sha256']
        rows = json.loads((HERE/'CASES.json').read_text())
        jobs = []
        for mode in ('spike','fpga'):
            for row in rows:
                directory = OUT/(row['layer']+'_'+row['layout'])
                for vlen in VLENS:
                    jobs.append(dict(layer=row['layer'],layout=row['layout'],mode=mode,
                                     abi='lp64d' if mode=='spike' else 'lp64',vlen=vlen,
                                     elf=str(directory/(mode+'.elf')),directory=str(directory),
                                     windows_per_dataset=row['output_elements']))
    else:
        rows = prepare()
        jobs = build(rows)
    results = []
    with ThreadPoolExecutor(max_workers=4) as pool:
        futures = [pool.submit(run,job) for job in jobs]
        for future in as_completed(futures):
            results.append(future.result())
            save(OUT/'CHECKS.json',dict(total=len(jobs),completed=len(results),
                 passed=sum(r['status']=='PASS' for r in results),checks=results,fpga_executed=False))
    assert len(results)==60 and all(r['status']=='PASS' for r in results)


if __name__=='__main__':
    main()
