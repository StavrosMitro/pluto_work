#!/usr/bin/env python3
"""Prepare locally; compile the exact objects and run Spike on coroni."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import time

HERE = Path(__file__).resolve().parent


def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()


def write(p, x): p.write_text(json.dumps(x, indent=2) + '\n')


def prepare():
    import suite as s
    import check
    rows = json.loads((HERE / 'cases.json').read_text())
    base = HERE / 'validation_rvv'
    base.mkdir(exist_ok=True)
    grouped = {}
    for row in rows: grouped.setdefault(row['simple_sha256'], []).append(row)
    jobs = []
    for digest, aliases in grouped.items():
        row = aliases[0]
        target = base / digest; target.mkdir(exist_ok=True)
        shutil.copyfile(s.ROOT / row['directory'] / 'simple.c', target / 'source.c')
        header = '\n'.join('extern ' + t + ' ' + a + ''.join('[' + str(v) + ']' for v in shape) + ';'
            for a, (t, shape) in row['arrays'].items()) + '\nvoid kernel(void);\n'
        (target / 'source.h').write_text(header)
        driver = check.driver(row, Path('source.h'))
        # All stdio-dependent native oracle code is excluded by RVV_EXECUTION.
        driver = driver.replace('#include <stdio.h>', '#include <printf.h>\n#define printf printf_')
        if row['family'] == 'softmax':
            # Feed byte-identical native inputs, including precomputed Y for
            # backward. Host and target libm expf implementations may differ.
            load = 'extern const unsigned char input_data[];static size_t input_offset;\n'
            load += 'static void load_inputs(void){\n'
            for name in row['arrays']:
                load += f'memcpy({name},input_data+input_offset,sizeof({name}));input_offset+=sizeof({name});\n'
            load += '}\n'
            driver = driver.replace('int main(int argc,char **argv)', load + 'int main(int argc,char **argv)')
            driver = driver.replace('initialize(data);', 'load_inputs();')
        (target / 'driver.c').write_text(driver)
        expected = HERE / 'validation' / row['identity'] / 'tiled' / 'expected.bin'
        valid = json.loads(expected.with_name('CHECK.json').read_text())
        assert valid['status'] == 'PASS' and valid['source_sha256'] == row['tiled_sha256']
        shutil.copyfile(expected, target / 'expected.bin')
        (target / 'expected.S').write_text('.section .rodata.expected,"a",@progbits\n.balign 8\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n')
        if row['family'] == 'softmax':
            shutil.copyfile(expected.with_name('inputs.bin'), target / 'inputs.bin')
            with (target / 'expected.S').open('a') as f:
                f.write('.balign 8\n.global input_data\ninput_data:\n.incbin "inputs.bin"\n')
        jobs.append(dict(identity=row['identity'], aliases=[r['identity'] for r in aliases],
            source_sha256=digest, expected_sha256=sha(expected),
            driver_sha256=sha(target / 'driver.c'), approximate_exp=row['approximate_exp']))
    write(base / 'jobs.json', jobs)
    print(len(rows), 'case sources ->', len(jobs), 'byte-unique RVV programs')


def machine_audit(text):
    inline = False; outside = []; count = 0
    for line in text.splitlines():
        if '#APP' in line: inline = True; continue
        if '#NO_APP' in line: inline = False; continue
        if re.match(r'\s*v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+', line):
            count += 1
            if not inline: outside.append(line.strip())
    return dict(vector_instruction_sites=count, compiler_vector_instructions_outside_asm=outside)


def execute(jobs_count, only):
    base = HERE / 'validation_rvv'
    jobs = json.loads((base / 'jobs.json').read_text())
    if only: jobs = [r for r in jobs if only in r['identity']]
    ara = Path('/home/smitropoulos/ara_alnet')
    cc = ara / 'install/riscv-llvm/bin/clang'
    objdump = cc.parent / 'llvm-objdump'
    spike = ara / 'install/riscv-isa-sim/bin/spike'
    root = HERE.parents[2]
    runtime = root / 'conv/tilemind_prepared_20261113/runtime'
    rt = Path('/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime')
    common = ['-mno-relax', '--sysroot=' + str(ara / 'install/riscv-llvm/riscv64-unknown-elf'),
        '-mcmodel=medany', '-O2', '-fno-fast-math', '-ffp-contract=off', '-fno-vectorize', '-fno-slp-vectorize',
        '-mllvm', '-scalable-vectorization=off', '-mllvm', '-riscv-v-vector-bits-min=0', '-mno-implicit-float',
        '-fno-common', '-ffunction-sections', '-fdata-sections', '-std=gnu99', '-I' + str(runtime / 'include')]
    def call(command, folder, log, timeout=600):
        start = time.time()
        try:
            r = subprocess.run([str(x) for x in command], cwd=folder, stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT, universal_newlines=True, timeout=timeout,
                env=dict(os.environ, PATH=str(spike.parent) + ':' + os.environ.get('PATH', '')))
            out, code = r.stdout, r.returncode
        except subprocess.TimeoutExpired: out, code = 'TIMEOUT', -1
        (folder / log).write_text(out)
        return dict(command=[str(x) for x in command], exit_code=code, output=out, seconds=round(time.time() - start, 3))
    def one(row):
        folder = base / row['source_sha256']
        assert sha(folder / 'source.c') == row['source_sha256']
        assert sha(folder / 'expected.bin') == row['expected_sha256']
        prior = folder / 'CHECK.json'
        if prior.exists():
            previous = json.loads(prior.read_text())
            if previous.get('status') == 'PASS' and previous.get('driver_sha256') == row['driver_sha256']:
                print(row['identity'], 'cached PASS', flush=True); return previous
        result = dict(row, compile={}, status='FAIL', compiler_sha256=sha(cc))
        for mode in ['spike', 'fpga']:
            flags = ['-march=rv64gcv_zfh_zvfh', '-mabi=lp64d'] if mode == 'spike' else ['-march=rv64imafc_zve64f', '-mabi=lp64']
            cmd = [str(cc)] + flags + common
            b = call(cmd + ['-c', 'source.c', '-o', mode + '.o'], folder, mode + '_build.log')
            if b['exit_code']: result['compile'][mode] = b; break
            asm = call(cmd + ['-gline-tables-only', '-S', 'source.c', '-o', mode + '.s'], folder, mode + '_asm_build.log')
            if asm['exit_code']: result['compile'][mode] = asm; break
            audit = machine_audit((folder / (mode + '.s')).read_text())
            dump = call([objdump, '-d', mode + '.o'], folder, mode + '_asm.txt')
            audit['whole_vector_spills'] = len(re.findall(r'\bv(?:s[1248]r|l[1248]re\d+)\.v', dump['output']))
            b.update(audit=audit, binary_sha256=sha(folder / (mode + '.o')),
                assembly_sha256=sha(folder / (mode + '.s')),
                status='PASS' if audit['vector_instruction_sites'] and not audit['compiler_vector_instructions_outside_asm'] and not audit['whole_vector_spills'] else 'FAIL')
            result['compile'][mode] = b
        if len(result['compile']) == 2 and all(c.get('status') == 'PASS' for c in result['compile'].values()):
            flags = ['-march=rv64gcv_zfh_zvfh', '-mabi=lp64d', '-DSPIKE=1', '-DRVV_EXECUTION=1', '-DAPPROX_EXP=1']
            cmd = [str(cc)] + flags + common + ['-fuse-ld=lld', 'driver.c', 'spike.o', 'expected.S']
            cmd += [str(rt / (name + '.o.spike')) for name in ['crt.S', 'syscalls.c', 'util.c', 'printf.c', 'serial.c']]
            cmd += ['-static', '-nostartfiles', '-nostdlib', '-T' + str(rt / 'test.ld'), '-Wl,--gc-sections',
                    '-L' + str(ara / 'install/riscv-llvm/riscv64-unknown-elf/lib/rv64imafdc/lp64d'), '-lm', '-o', 'spike.elf']
            result['link'] = call(cmd, folder, 'link.log')
            if result['link']['exit_code'] == 0:
                result['spike'] = call([spike, '-m128', '--isa=rv64gcv_zfh', '--varch=vlen:512,elen:64', folder / 'spike.elf'], folder, 'spike.log')
                result['status'] = 'PASS' if result['spike']['exit_code'] == 0 and len(re.findall(r'CHECK data=\d bad=0', result['spike']['output'])) == 3 and 'OPERATORS PASS' in result['spike']['output'] else 'FAIL'
                result['elf_sha256'] = sha(folder / 'spike.elf')
        write(prior, result)
        failure = next((x['output'][-1200:] for x in result['compile'].values() if x.get('status') != 'PASS'), '')
        if result.get('link', {}).get('exit_code', 0): failure = result['link']['output'][-1200:]
        if 'spike' in result and result['status'] != 'PASS': failure = result['spike']['output'][-1200:]
        print(row['identity'], result['status'], failure, flush=True)
        return result
    with ThreadPoolExecutor(max_workers=jobs_count) as pool: checks = list(pool.map(one, jobs))
    write(base / ('CHECKS' + ('_' + only if only else '') + '.json'), dict(checks=checks,
        total=len(checks), passed=sum(c['status'] == 'PASS' for c in checks), vlen=512, datasets=3, fpga_executed=False))


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('stage', choices=['prepare', 'execute'])
    p.add_argument('--jobs', type=int, default=4)
    p.add_argument('--only')
    args = p.parse_args()
    prepare() if args.stage == 'prepare' else execute(args.jobs, args.only)
