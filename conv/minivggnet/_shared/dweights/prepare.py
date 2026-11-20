#!/usr/bin/env python3
"""Automatic FP32 dW tiling; paired scheduling policies, sampled native checks."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import concurrent.futures
import csv
import datetime
import hashlib
import json
from workspace_paths import os
from pathlib import Path
import re
import resource
from workspace_paths import subprocess
import sys
import time
import tempfile

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')))
from process import run

OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/pluto_v2')
TOOLCHAIN = _ws.resource(_workspace_root / 'toolchains/dinput')
LAYERS = {'conv1_2': dict(C=32, K=32, P=32, Q=32),
          'conv2_2': dict(C=64, K=64, P=16, Q=16)}
LAYOUTS = {'nchw': 0, 'nhwc': 1, 'flat': 2}
CACHE = 2 << 20
# Six cases cover all layouts, both layers/policies and batch 16/64. Every
# selected kernel is compared elementwise; the sampling is of configurations.
SAMPLES = {
    ('free', 'nchw', 'conv1_2', 16),
    ('free', 'nhwc', 'conv1_2', 16),
    ('free', 'flat', 'conv2_2', 64),
    ('identity', 'nchw', 'conv2_2', 16),
    ('identity', 'nhwc', 'conv2_2', 64),
    ('identity', 'flat', 'conv1_2', 16),
}


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def snapshot_sources(directory, sources):
    destination = _ws.resource(directory / 'generation_sources/sha256')
    destination.mkdir(parents=True, exist_ok=True)
    for relative, digest in sources.items():
        data = (_ws.resource(ROOT / relative)).read_bytes()
        if hashlib.sha256(data).hexdigest() != digest:
            raise RuntimeError('Source changed during generation: ' + relative)
        target = _ws.resource(destination / digest)
        if not target.exists():
            with tempfile.NamedTemporaryFile(dir=destination, delete=False) as f:
                f.write(data)
                temporary = _ws.resource(Path(f.name))
            temporary.replace(target)


def event(case, step, **details):
    row = dict(time=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
               case=case, step=step, **details)
    line = json.dumps(row, ensure_ascii=False)
    with (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/events.jsonl')).open('a') as f:
        f.write(line + '\n')
    print(case, step, json.dumps(details, ensure_ascii=False), flush=True)


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def operation(command, directory, log, timeout):
    with log.open('w') as f:
        result = run(command, cwd=directory, stdout=f, stderr=subprocess.STDOUT,
                     preexec_fn=limit, timeout=timeout)
    if result.returncode:
        raise RuntimeError(f'returncode={result.returncode}: see {log}')
    if 'runtime error:' in log.read_text():
        raise RuntimeError(f'UBSan diagnostic: see {log}')


def extract(log):
    # CLooG writes diagnostics to stderr, which can land inside a buffered
    # stdout line when both streams share a log file.
    log = re.sub(r'\[CLooG\][^\n]*\n', '', log)
    schedules = re.findall(r'^T\(S1\): (.*)$', log, re.M)
    if not schedules:
        raise RuntimeError('No S1 schedule in Pluto log')
    coordinates = schedules[0].strip('()').split(', ')
    bands = []
    for match in re.finditer(
            r'Tile sizes for band\s*\n([^\n]+)\n'
            r'((?:TileSize for dimension \d+: \d+\n)+)', log):
        depths = [int(t) - 1 for t in re.findall(r't(\d+)', match[1].split('with stmts')[0])]
        pairs = re.findall(r'TileSize for dimension (\d+): (\d+)', match[2])
        if len(depths) != len(pairs):
            raise RuntimeError('Tile band dimension mismatch')
        tiles = [dict(dimension=int(d), size=int(s),
                      schedule_coordinate=coordinates[depth],
                      scalar_coordinate=bool(re.fullmatch(r'-?\d+', coordinates[depth])))
                 for depth, (d, s) in zip(depths, pairs)]
        bands.append(dict(band=match[1], tiles=tiles))
    if not bands:
        raise RuntimeError('Automatic tile selection absent from Pluto log')
    return schedules, bands


def one(job, tools, *, output_root=None, policy_flags=None, sample_jobs=None,
        driver_path=None):
    policy, layout, layer, batch = job
    name = f'{policy}_{layout}_{layer}_n{batch}'
    directory = (OUT if output_root is None else output_root) / policy / f'{layout}_{layer}_n{batch}'
    directory.mkdir(parents=True, exist_ok=True)
    shape = dict(N=batch, **LAYERS[layer])
    defs = [f'-D{k}={v}' for k, v in dict(**shape, LAYOUT=LAYOUTS[layout]).items()]
    source = _ws.resource(HERE / f'conv_{layout}.c')
    sources = {str(_ws.relative(p, ROOT)): sha(p) for p in
               (source, _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/dweights.h'), _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c'), _ws.resource(Path(__file__)))}
    if driver_path is not None:
        sources[str(_ws.relative(driver_path, ROOT))] = sha(driver_path)
    snapshot_sources(OUT if output_root is None else output_root, sources)
    flags = (['--identity', '--nodiamond-tile'] if policy == 'identity' else []) \
        if policy_flags is None else policy_flags
    command = [str(_ws.resource(_workspace_root / 'toolchains/dinput/polycc')), 'input.c', '--pet', '--noparallel',
               *flags,
               '--tile', '--determine-tile-size', f'--cache-size={CACHE}',
               '--data-element-size=4', '--ufactor=1', '--nounrolljam', '--debug',
               '-o', 'out.c']
    sampled = job in (SAMPLES if sample_jobs is None else sample_jobs)
    provenance = dict(source_sha256=sources, tools=tools, shape=shape,
                      pluto_command=command, sampled=sampled)
    key = hashlib.sha256(json.dumps(provenance, sort_keys=True).encode()).hexdigest()
    metadata = _ws.resource(directory / 'metadata.json')
    if metadata.exists():
        old = json.loads(metadata.read_text())
        if (old.get('key') == key and old.get('complete') and
                all((_ws.resource(ROOT / p)).exists() and sha(_ws.resource(ROOT / p)) == h
                    for p, h in old['file_sha256'].items())):
            event(name, 'REUSE')
            return old
    row = dict(name=name, policy=policy, layout=layout, layer=layer, key=key,
               **provenance, cache_bytes=CACHE, element_bytes=4, complete=False,
               generated=False, rvv_generated=False, fpga_run=False,
               unrolljam=False, rar=False,
               check=dict(result='not_sampled', datasets=0))
    start = time.monotonic()
    try:
        if (_ws.resource(directory / 'tile.sizes')).exists():
            raise RuntimeError('Manual tile.sizes must not enter automatic study')
        pp = ['gcc', '-E', '-P', *defs, str(source), '-o', 'input.c']
        row['preprocess_command'] = pp
        operation(pp, directory, _ws.resource(directory / 'preprocess.log'), 30)
        event(name, 'PLUTO_START')
        operation(command, directory, _ws.resource(directory / 'pluto.log'), 120)
        schedules, bands = extract((_ws.resource(directory / 'pluto.log')).read_text())
        if '--identity' in command:
            coordinates = schedules[0].strip('()').split(', ')
            if not all(re.fullmatch(r'-?\d+|n|c|k|h|w|t|r|s', c) for c in coordinates):
                raise RuntimeError('Identity pre-tiling schedule has mixed coordinates')
        row.update(generated=True, schedules=schedules,
                   pre_tile_schedule=schedules[0], final_schedule=schedules[-1],
                   automatic_tile_bands=bands)
        event(name, 'PLUTO_PASS', schedule=schedules[0])
        if sampled:
            compile_cmd = ['gcc', '-O2', '-std=c99', '-fno-fast-math',
                           '-ffp-contract=off', '-fsanitize=undefined,bounds',
                           '-Wno-unknown-pragmas', *defs, '-I' + str(HERE),
                           'out.c', str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/check.c')), '-o', 'check']
            row['compile_command'] = compile_cmd
            operation(compile_cmd, directory, _ws.resource(directory / 'compile.log'), 120)
            event(name, 'CHECK_START', datasets=1)
            operation([str(_ws.resource(directory / 'check'))], directory, _ws.resource(directory / 'check.log'), 120)
            log = (_ws.resource(directory / 'check.log')).read_text()
            m = re.search(
                r'^RESULT PASS checked=(\d+) mismatches=0 checksum=(-?\d+) '
                r'valid_contributions=(\d+) dense_macs=(\d+) stream_macs=(\d+) datasets=1$',
                log, re.M)
            if not m:
                raise RuntimeError('Reference checker did not emit a valid PASS')
            checked, checksum, valid, dense, stream = map(int, m.groups())
            c, k, p, q = (shape[v] for v in ('C', 'K', 'P', 'Q'))
            if (checked != k * c * 9 or
                    valid != batch * c * k * (3 * p - 2) * (3 * q - 2) or
                    dense != batch * c * k * p * q * 9 or
                    stream != batch * c * k * p * (q + (2 if layout == 'flat' else 0)) * 9):
                raise RuntimeError('Reference checker element/contribution counts mismatch')
            row['check'] = dict(result='PASS', datasets=1, checked_elements=checked,
                                mismatches=0, checksum=checksum,
                                valid_contributions=valid, dense_macs=dense,
                                stream_macs=stream)
            event(name, 'CHECK_PASS', checked_elements=checked)
        row['complete'] = True
    except Exception as error:
        row['error'] = str(error)
        if sampled:
            row['check']['result'] = 'ERROR'
        event(name, 'ERROR', error=str(error))
    row['preparation_seconds_not_benchmark'] = round(time.monotonic() - start, 3)
    row['file_sha256'] = {str(_ws.relative(p, ROOT)): sha(p)
                          for p in _ws.iterdir(directory)
                          if p.is_file() and p.name != 'metadata.json'}
    metadata.write_text(json.dumps(row, indent=2) + '\n')
    return row


def report(rows, pilot):
    rows.sort(key=lambda r: r['name'])
    # Compare checksums only for cases that actually used the same layer/batch.
    for layer in LAYERS:
        for batch in (16, 32, 64):
            values = {r['check']['checksum'] for r in rows
                      if r['layer'] == layer and r['shape']['N'] == batch
                      and r['check']['result'] == 'PASS'}
            if len(values) > 1:
                raise RuntimeError('Cross-layout checksum mismatch')
    data = dict(complete=all(r['complete'] for r in rows), pilot=pilot,
                configurations=len(rows), generated=sum(r['generated'] for r in rows),
                sampled_checks=sum(r['sampled'] for r in rows),
                checks_passed=sum(r['check']['result'] == 'PASS' for r in rows),
                cache_bytes=CACHE, element_bytes=4, rvv_generated=False,
                fpga_run=False, results=rows)
    stem = 'pilot' if pilot else 'summary'
    (_ws.resource(OUT / f'{stem}.json')).write_text(json.dumps(data, indent=2) + '\n')
    lines = ['# dW automatic Pluto tiling', '',
             f"{data['generated']}/{len(rows)} scalar kernels generated; "
             f"{data['checks_passed']}/{data['sampled_checks']} sampled checks PASS.", '',
             'FP32, 2 MiB cache, no manual tile sizes, no unroll-and-jam. '
             'Checks sample configurations, comparing every output weight within each selected case. '
             'Unsampled cases have no numerical validation claim. No RVV/Spike/FPGA runs.', '',
             '| Policy | Layout | Layer | Batch | Pre-tiling schedule | Auto tiles | Check |',
             '|---|---|---|---:|---|---|---|']
    flat = []
    for row in rows:
        tiles = '; '.join(', '.join(f"{t['schedule_coordinate']}={t['size']}"
                                    for t in b['tiles'] if not t['scalar_coordinate'])
                          for b in row.get('automatic_tile_bands', []))
        status = row['check']['result'] if row['complete'] else row.get('error', 'ERROR')
        lines.append(f"| {row['policy']} | {row['layout']} | {row['layer']} | "
                     f"{row['shape']['N']} | `{row.get('pre_tile_schedule', '')}` | "
                     f"`{tiles}` | {status} |")
        flat.append(dict(policy=row['policy'], layout=row['layout'], layer=row['layer'],
                         batch=row['shape']['N'], tiles=tiles,
                         schedule=row.get('pre_tile_schedule', ''), check=status))
    lines += ['', '`free` permits affine scheduling; `identity` uses --identity '
              '--nodiamond-tile. Intra-tile optimization is still enabled in both, '
              'so identity does not promise unchanged final loop order.', '',
              'Tile sizes are transformed-coordinate extents, not VL or unroll factors. '
              'Sizes larger than finite domains may form one tile. Constant coordinates '
              'are omitted from this table. Cache selection is heuristic, not a residency proof.', '',
              'Tool/source hashes, full commands, input.c, out.c and logs are retained per case. '
              'The existing private dInput tile-model patch is reused without rebuilding. '
              'Preparation elapsed seconds are not performance measurements.', '']
    (_ws.resource(OUT / ('PILOT.md' if pilot else 'RESULTS.md'))).write_text('\n'.join(lines))
    with (_ws.resource(OUT / ('pilot_tiles.csv' if pilot else 'tiles.csv'))).open('w', newline='') as f:
        writer = csv.DictWriter(f, list(flat[0]))
        writer.writeheader()
        writer.writerows(flat)
    return data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pilot', action='store_true')
    args = parser.parse_args()
    OUT.mkdir(exist_ok=True)
    build = json.loads((_ws.resource(_workspace_root / 'toolchains/dinput/build_record.json')).read_text())
    if sha(_ws.resource(_workspace_root / 'toolchains/dinput/pluto')) != build['private_binary_sha256']:
        raise RuntimeError('Private Pluto binary differs from recorded build')
    installed = _ws.resource(Path.home() / 'pluto/tool/pluto')
    if sha(installed) != build['inputs'][str(installed)]:
        raise RuntimeError('Installed Pluto differs from recorded build')
    tools = {str(p): sha(p) for p in (_ws.resource(_workspace_root / 'toolchains/dinput/pluto'), _ws.resource(_workspace_root / 'toolchains/dinput/polycc'),
             _ws.resource(_workspace_root / 'toolchains/dinput/build_record.json'), _ws.resource(_workspace_root / 'toolchains/dinput/cache_model.patch'),
             _ws.resource(Path.home() / 'pluto/inscop'))}
    tools['gcc_version'] = subprocess.check_output(['gcc', '--version'], text=True).splitlines()[0]
    jobs = [('free', 'nchw', 'conv1_2', 16)] if args.pilot else [
        (policy, layout, layer, batch) for policy in ('free', 'identity')
        for layout in LAYOUTS for layer in LAYERS for batch in (16, 32, 64)]
    os.environ['UBSAN_OPTIONS'] = 'halt_on_error=1:print_stacktrace=1'
    event('study', 'START', configurations=len(jobs), sampled=sum(j in SAMPLES for j in jobs))
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        rows = list(pool.map(lambda job: one(job, tools), jobs))
    data = report(rows, args.pilot)
    event('study', 'FINISH', generated=data['generated'], checks_passed=data['checks_passed'],
          complete=data['complete'])
    if not data['complete']:
        raise SystemExit(1)


if __name__ == '__main__':
    main()
