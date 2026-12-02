#!/usr/bin/env python3
"""Native, bitwise FP32 oracle and bounds checks of the new Pluto outputs."""
from pathlib import Path
import argparse
import concurrent.futures
import hashlib
import importlib.util
import json
import re
import subprocess

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out-dir', type=Path, required=True)
    p.add_argument('--jobs', type=int, default=4)
    p.add_argument('--experiment-dir', type=Path, default=HERE)
    p.add_argument('--include-fusion-input', action='store_true')
    p.add_argument('--case-file', type=Path)
    p.add_argument('--sources', type=Path, nargs='+')
    a = p.parse_args()
    assert 1 <= a.jobs <= 30
    a.out_dir.mkdir(parents=True, exist_ok=True)
    spec = importlib.util.spec_from_file_location(
        'bn_check', HERE.parent / 'minivggnet_forward_relu_bn_20261115/check.py')
    bn = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(bn)
    case_data = json.loads((a.case_file or HERE.parent / 'tiling_before_bn_20261115/cases_bn.json').read_text())
    case = case_data[0] if isinstance(case_data, list) else case_data
    experiment = a.experiment_dir.resolve()
    sources = [src.resolve() for src in a.sources] if a.sources else sorted(experiment.rglob('out.c'))
    if a.include_fusion_input:
        sources.insert(0, experiment / 'fusion/input.c')
    assert sources

    def check(src):
        name = '_'.join(src.relative_to(experiment).parts).replace('.c', '')
        out = a.out_dir / name
        out.mkdir(exist_ok=True)
        driver = out / 'check.c'
        driver.write_text(bn.harness(case, str(src)))
        cmd = ['gcc', '-O2', '-fno-fast-math', '-ffp-contract=off',
               '-fno-tree-vectorize', '-fno-unroll-loops', '-fsanitize=bounds',
               '-fno-sanitize-recover=bounds', '-Wno-unknown-pragmas',
               str(driver), '-lm', '-o', str(out / 'check')]
        build = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                               universal_newlines=True, timeout=90)
        (out / 'build.log').write_text(build.stdout)
        assert build.returncode == 0, (src, build.stdout)
        result = subprocess.run([str((out / 'check').resolve())], stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, universal_newlines=True, timeout=300)
        (out / 'result.log').write_text(result.stdout)
        passed = result.returncode == 0
        for pattern in [r'^FUSION_CHECK data=\d outputs=\d+ bad=0 ',
                        r'^BN_CHECK data=\d outputs=\d+ bad=0$']:
            passed &= len(re.findall(pattern, result.stdout, re.M)) == 3
        row = dict(source=str(src.relative_to(ROOT)),
                   source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),
                   status='PASS' if passed else 'FAIL', datasets=3,
                   comparison='bitwise O/R/Xnorm/Y/mean/variance/running statistics',
                   bounds_sanitizer=True, exit_code=result.returncode,
                   result=result.stdout, command=cmd)
        (out / 'CHECK.json').write_text(json.dumps(row, indent=2) + '\n')
        print(name, row['status'], flush=True)
        return row

    with concurrent.futures.ThreadPoolExecutor(max_workers=a.jobs) as pool:
        rows = list(pool.map(check, sources))
    (a.out_dir / 'CHECKS.json').write_text(json.dumps(dict(
        checks=rows, total=len(rows), passed=sum(r['status'] == 'PASS' for r in rows),
        fpga_executed=False, rvv_generated=False), indent=2) + '\n')


if __name__ == '__main__':
    main()
