#!/usr/bin/env python3
"""Pass validated scalar groups through the integrated TileMind/Pluto flow."""
import argparse
import concurrent.futures
import json
from pathlib import Path
import subprocess

import run

HERE = Path(__file__).resolve().parent
CHECKS = run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116/scalar/CHECKS.json'


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--jobs', type=int, default=2)
    p.add_argument('--timeout', type=int, default=180)
    p.add_argument('--cache-bytes', type=int, default=2097152)
    p.add_argument('--force', action='store_true', help='Retain another attempt even if a cached result passes')
    p.add_argument('--only', nargs='+', help='Regenerate selected LAYOUT:GROUP entries; retain the other artifacts')
    args = p.parse_args()
    cases = json.loads((HERE/'cases.json').read_text())
    checks = json.loads(CHECKS.read_text())
    verified = {r['source_sha256'] for r in checks['checks'] if r['validation']=='PASS'}
    for case in cases:
        assert run.sha(run.ROOT/case['directory']/'scalar.c') in verified
        assert (run.ROOT/case['directory']/'scalar.c').read_text() == run.compose(
            case['layout'], case['variant'], 'ordered.c'), 'A component changed after scalar validation'
    tasks = list(dict.fromkeys((c['layout'], g) for c in cases for g in c['groups']))

    def one(task):
        layout, group = task
        base = run.DEST/layout/'groups'/group
        source = base/'ordered.c'
        spec = dict(source=str(source), source_sha256=run.sha(source),
                    function='forward_relu_bn_pool', layout=layout, group=group,
                    scalar_validation_report=str(CHECKS), scalar_validation_report_sha256=run.sha(CHECKS))
        run.write(base/'fusion_spec.json', spec)
        retained = base/'TILING.json'
        if args.only and layout+':'+group not in args.only:
            row = json.loads(retained.read_text())
            assert row['status']=='PASS' and row['source_sha256']==run.sha(source)
            return row
        if retained.exists():
            row = json.loads(retained.read_text())
            if (not args.force and row['status']=='PASS' and row['source_sha256']==run.sha(source)
                    and row.get('adapter_sha256')==run.sha(run.ROOT/'tools/tilemind/fusion.py')):
                return row
        parent = base/'tiling'; parent.mkdir(exist_ok=True)
        index = 0
        while (parent/f'attempt_{index:02d}').exists():
            index += 1
        output = parent/f'attempt_{index:02d}'
        command = [str(Path.home()/'.venvs/tilemind/bin/python'), '-B',
                   str(run.ROOT/'tools/tilemind/flow.py'), '--fusion-spec', str(base/'fusion_spec.json'),
                   '--out-dir', str(output), '--cache-bytes', str(args.cache_bytes),
                   '--timeout', str(args.timeout), '--max-combinations', '1000000']
        adapter_digest = run.sha(run.ROOT/'tools/tilemind/fusion.py')
        process = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                 text=True, timeout=args.timeout*2+420)
        (parent/f'attempt_{index:02d}.log').write_text(process.stdout)
        row = dict(layout=layout, group=group, source_sha256=run.sha(source),
                   adapter_sha256=adapter_digest,
                   directory=str(output.relative_to(run.ROOT)), command=command,
                   status='PASS' if process.returncode==0 else 'FAIL', exit_code=process.returncode)
        if process.returncode==0:
            row['result'] = json.loads((output/'result.json').read_text())
        else:
            row['error'] = process.stdout[-1800:]
        run.write(retained, row)
        print(layout, group, row['status'], row.get('error',''), flush=True)
        return row

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        groups = list(pool.map(one, tasks))
    lookup = {(r['layout'], r['group']): r for r in groups}
    for case in cases:
        selected = [lookup[(case['layout'], g)] for g in case['groups']]
        if all(g['status']=='PASS' for g in selected):
            head, _ = run.canonical(case['layout'])
            body = []
            for g in selected:
                _, region = run.split(Path(g['result']['tiled_source']).read_text())
                body.append('/* '+g['group']+' */\n{\n'+region+'\n}\n')
            target = run.ROOT/case['directory']/'tiled.c'
            target.write_text(head+'void forward_relu_bn_pool(void) {\n'+''.join(body)+'}\n')
            case.update(tiling='generated', tiled_sha256=run.sha(target), tiling_groups=selected,
                        tiled_numerical_validation='pending')
        else:
            case.update(tiling='FAIL', tiling_groups=selected)
        case['numerical_validation'] = 'PASS'
        case['numeric_report'] = str(CHECKS.relative_to(run.ROOT))
        run.write(run.ROOT/case['directory']/'provenance.json', case)
    run.write(HERE/'cases.json', cases)
    run.write(HERE/'TILING.json', dict(groups=groups, cases=cases))


if __name__ == '__main__':
    main()
