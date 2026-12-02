#!/usr/bin/env python3
"""Independent source checks and exact-object Spike job preparation."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import shutil
import subprocess
import workflow as w

oldcheck = w.legacy.oldrun.load_module('original_operator_checker', w.PREVIOUS / 'check.py')


def one(job):
    row, stage = job
    folder = w.ROOT / row['directory']
    source = folder / {'original': 'original.c', 'scalar': 'scalar.c', 'reordered': 'reordered.c',
                       'tiled': 'tiled.c', 'host': 'host_model.c'}[stage]
    target = w.HERE / 'validation' / row['identity'] / stage
    target.mkdir(parents=True, exist_ok=True)
    (target / 'check.c').write_text(oldcheck.driver(row, source))
    command = ['gcc', '-O2', '-fno-fast-math', '-ffp-contract=off', '-fno-tree-vectorize',
        '-fsanitize=bounds', '-fno-sanitize-recover=bounds', '-std=gnu99']
    if stage == 'host': command += ['-DFUSION_HOST=1', '-DFUSION_HOST_VLMAX=16', '-DAPPROX_EXP=1', '-I' + str(w.legacy.OLD)]
    command += ['check.c', '-lm', '-o', 'check']
    built = subprocess.run(command, cwd=target, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    (target / 'build.log').write_text(built.stdout)
    out = built.stdout; code = built.returncode
    if not code:
        run = subprocess.run([str(target / 'check'), str(target / 'expected.bin'), str(target / 'inputs.bin')],
            cwd=target, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120)
        out, code = run.stdout, run.returncode
    result = dict(identity=row['identity'], stage=stage, source=str(source.relative_to(w.ROOT)),
        source_sha256=w.sha(source), command=command, status='PASS' if not code else 'FAIL', output=out,
        expected_sha256=w.sha(target / 'expected.bin') if not code else None)
    w.write(target / 'CHECK.json', result)
    print(row['identity'], stage, result['status'], out[-600:] if code else '', flush=True)
    return result


def native(stages, jobs, only=None):
    rows = json.loads((w.HERE / 'cases.json').read_text())
    if only: rows = [r for r in rows if only in r['identity']]
    tasks = [(r, stage) for r in rows for stage in stages]
    with ThreadPoolExecutor(max_workers=jobs) as pool: checks = list(pool.map(one, tasks))
    for stage in stages:
        selected = [r for r in checks if r['stage'] == stage]
        destination = w.RESULTS / (stage.upper() + '_CHECKS.json')
        if only and destination.exists():
            replaced = {r['identity'] for r in selected}
            selected = [r for r in json.loads(destination.read_text())['checks'] if r['identity'] not in replaced] + selected
        w.write(destination,
                dict(checks=selected, total=len(selected), passed=sum(r['status'] == 'PASS' for r in selected), datasets=3))


def rvv_prepare():
    rows = json.loads((w.HERE / 'cases.json').read_text())
    jobs = []
    base = w.HERE / 'validation_rvv'; base.mkdir(exist_ok=True)
    for row in rows:
        digest = row['simple_sha256']
        target = base / digest; target.mkdir(exist_ok=True)
        shutil.copyfile(w.ROOT / row['directory'] / 'simple.c', target / 'source.c')
        (target / 'source.h').write_text(w.declarations(row, extern=True) + '\nvoid kernel(void);\n')
        driver = oldcheck.driver(row, Path('source.h'))
        driver = driver.replace('#include <stdio.h>', '#include <printf.h>\n#define printf printf_')
        expected = w.HERE / 'validation' / row['identity'] / 'tiled' / 'expected.bin'
        check = json.loads(expected.with_name('CHECK.json').read_text())
        assert check['status'] == 'PASS' and check['source_sha256'] == row['tiled_sha256']
        if row['family'] == 'softmax':
            load = 'extern const unsigned char input_data[];static size_t input_offset;\nstatic void load_inputs(void){\n'
            for name in row['arrays']:
                load += f'memcpy({name},input_data+input_offset,sizeof({name}));input_offset+=sizeof({name});\n'
            load += '}\n'
            driver = driver.replace('int main(int argc,char **argv)', load + 'int main(int argc,char **argv)')
            driver = driver.replace('initialize(data);', 'load_inputs();')
            shutil.copyfile(expected.with_name('inputs.bin'), target / 'inputs.bin')
        (target / 'driver.c').write_text(driver)
        shutil.copyfile(expected, target / 'expected.bin')
        text = '.section .rodata.expected,"a",@progbits\n.balign 8\n.global expected_data\nexpected_data:\n.incbin "expected.bin"\n'
        if row['family'] == 'softmax': text += '.balign 8\n.global input_data\ninput_data:\n.incbin "inputs.bin"\n'
        (target / 'expected.S').write_text(text)
        jobs.append(dict(identity=row['identity'], aliases=[row['identity']], source_sha256=digest,
            expected_sha256=w.sha(expected), driver_sha256=w.sha(target / 'driver.c'), approximate_exp=row['approximate_exp']))
    assert len({r['source_sha256'] for r in jobs}) == len(jobs)
    w.write(base / 'jobs.json', jobs)
    print('Prepared', len(jobs), 'exact-object Spike programs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('stage', choices=['native', 'rvv-prepare'])
    parser.add_argument('--stages', nargs='+', default=['original', 'scalar', 'reordered', 'tiled'])
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--only')
    args = parser.parse_args()
    native(args.stages, args.jobs, args.only) if args.stage == 'native' else rvv_prepare()
