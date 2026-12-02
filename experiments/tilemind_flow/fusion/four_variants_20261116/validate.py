#!/usr/bin/env python3
"""Prepare standalone validation jobs; run them on coroni, retain small reports."""
import argparse
import concurrent.futures
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess

HERE = Path(__file__).resolve().parent
FLAGS = ['gcc', '-O2', '-fno-fast-math', '-ffp-contract=off', '-fno-tree-vectorize',
         '-fno-unroll-loops', '-fsanitize=bounds', '-fno-sanitize-recover=bounds',
         '-Wno-unknown-pragmas', 'check.c', '-lm', '-o', 'check']


def prepare(stage):
    import run
    checker = run.load_module('four_pool_checker', HERE.parent/'pooling_20261116/check.py')
    cases = json.loads((HERE/'cases.json').read_text())
    base = HERE/('validation_'+stage)
    base.mkdir(exist_ok=True)
    rows, hashes = [], {}
    for case in cases:
        if case['status'] != 'generated':
            continue
        directory = run.ROOT/case['directory']
        names = ['scalar.c', 'pluto.c'] if stage == 'scalar' else ['tiled.c']
        if stage == 'tiled' and case.get('tiling') != 'generated':
            continue
        if stage == 'scalar' and case['variant'] == 'H1':
            names.insert(0, 'input.c')
        for name in names:
            source = directory/name
            if not source.exists():
                continue
            digest = run.sha(source)
            identity = '_'.join([case['layout'], case['variant'], name.replace('.c', '')])
            row = dict(layout=case['layout'], variant=case['variant'], source=str(source.relative_to(run.ROOT)),
                       source_sha256=digest, identity=identity)
            if digest in hashes:
                row['same_bytes_as'] = hashes[digest]
            else:
                job = base/identity; job.mkdir(exist_ok=True)
                shutil.copyfile(source, job/'source.c')
                driver = checker.harness(case, 'source.c')
                (job/'check.c').write_text(driver)
                row['driver_sha256'] = run.sha(job/'check.c')
                hashes[digest] = identity
            rows.append(row)
    run.write(base/'jobs.json', rows)
    return rows


def execute(base, jobs):
    base = Path(base).resolve()
    rows = json.loads((base/'jobs.json').read_text())
    def one(row):
        job = base/row['identity']
        digest = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
        assert digest(job/'source.c') == row['source_sha256']
        assert digest(job/'check.c') == row['driver_sha256']
        previous = job/'CHECK.json'
        if previous.exists():
            saved = json.loads(previous.read_text())
            if (saved['validation']=='PASS' and saved['source_sha256']==row['source_sha256']
                    and saved.get('driver_sha256')==row['driver_sha256'] and saved.get('command')==FLAGS):
                saved['reused_matching_native_pass'] = True
                print(row['identity'], 'REUSED PASS', flush=True)
                return saved
        built = subprocess.run(FLAGS, cwd=job, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True, timeout=120)
        (job/'build.log').write_text(built.stdout)
        output, code = built.stdout, built.returncode
        if code == 0:
            result = subprocess.run([str(job/'check')], cwd=job, stdout=subprocess.PIPE,
                                    stderr=subprocess.STDOUT, universal_newlines=True, timeout=300)
            output, code = result.stdout, result.returncode
        (job/'result.log').write_text(output)
        passed = code == 0
        for pattern in [r'^FUSION_CHECK data=\d outputs=\d+ bad=0 ',
                        r'^BN_CHECK data=\d outputs=\d+ bad=0',
                        r'^POOL_CHECK data=\d outputs=131072 bad=0 ties=\d+$']:
            passed &= len(re.findall(pattern, output, re.M)) == 3
        result = dict(row, validation='PASS' if passed else 'FAIL', exit_code=code, result=output,
                      command=FLAGS, datasets=3, bounds_sanitizer=True,
                      binary_sha256=digest(job/'check') if (job/'check').exists() else None)
        (job/'CHECK.json').write_text(json.dumps(result, indent=2)+'\n')
        print(row['identity'], result['validation'], flush=True)
        return result
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        checked = list(pool.map(one, [r for r in rows if 'same_bytes_as' not in r]))
    by_id = {r['identity']: r for r in checked}
    for row in rows:
        if 'same_bytes_as' in row:
            previous = by_id[row['same_bytes_as']]
            checked.append(dict(row, validation=previous['validation'],
                                inherited_identical_bytes=True, datasets=previous['datasets']))
    report = dict(checks=checked, passed=sum(r['validation']=='PASS' for r in checked), total=len(checked),
                  native_executables=len(by_id), comparison='bitwise O/R/Xnorm/Y/statistics and exact pooling values/argmax',
                  fpga_executed=False, rvv_generated=False)
    (base/'CHECKS.json').write_text(json.dumps(report, indent=2)+'\n')
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('action', choices=['prepare', 'execute'])
    p.add_argument('--stage', choices=['scalar', 'tiled'], default='scalar')
    p.add_argument('--directory', type=Path)
    p.add_argument('--jobs', type=int, default=12)
    args = p.parse_args()
    if args.action == 'prepare':
        print(len(prepare(args.stage)), 'validation records prepared')
    else:
        result = execute(args.directory or HERE/('validation_'+args.stage), args.jobs)
        print(json.dumps({k: result[k] for k in ['passed', 'total', 'native_executables']}))


if __name__ == '__main__':
    main()
