#!/usr/bin/env python3
"""Keep an effectively untiled, vector-marked Pluto permutation probe."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/tilemind'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import contextlib
import json
from workspace_paths import os
import re
import resource
import signal
from workspace_paths import subprocess
from pathlib import Path

from frontend import HERE, read_schedule, sha
from input_parser import analyze_upstream, normalize_source
from kernel import read_kernel, require

FLAGS = ['--pet', '--tile', '--identity', '--intratileopt', '--prevector',
         '--noparallel', '--nodiamond-tile', '--nounrolljam', '--debug']


def invoke(pluto, directory, output, timeout, flags=None, stderr_filename='pluto.stderr.log'):
    command = [str(pluto), 'input.c', *(FLAGS if flags is None else flags), '-o', output]
    (_ws.resource(directory/'command.json')).write_text(json.dumps(command, indent=2)+'\n')

    def limit():
        resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))

    with contextlib.ExitStack() as stack:
        log = stack.enter_context((_ws.resource(directory/'pluto.log')).open('w'))
        errors = (stack.enter_context((_ws.resource(directory/stderr_filename)).open('w'))
                  if stderr_filename else subprocess.STDOUT)
        with subprocess.Popen(command, cwd=directory, stdout=log, stderr=errors,
                              preexec_fn=limit, start_new_session=True) as process:
            try:
                returncode = process.wait(timeout=timeout)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
                raise
    require(returncode == 0, 'Pluto failed; see ' + str(_ws.resource(directory/'pluto.log')))


def probe(source, directory, function=None, pluto=None, timeout=90, reduction_axis=None,
          vector_axis=None):
    source, directory = _ws.resource(_ws.resource(Path(source)).resolve()), _ws.resource(_ws.resource(Path(directory)).resolve())
    pluto = _ws.resource(_ws.resource(Path(pluto or _ws.resource(Path.home()/'pluto/polycc'))).resolve())
    original = normalize_source(source.read_text())
    kernel = read_kernel(original, function)
    require(not (reduction_axis and vector_axis), 'Choose one explicit axis kind')
    explicit_axis = reduction_axis or vector_axis
    if vector_axis:
        require(all(vector_axis in s['loops'] for s in kernel['statements']),
                'Explicit vector axis must be present in every statement')
    flags = [('--nointratileopt' if flag == '--intratileopt' and explicit_axis else flag)
             for flag in FLAGS]
    directory.mkdir(parents=True, exist_ok=False)
    discovery = _ws.resource(directory/'discovery'); discovery.mkdir()
    (_ws.resource(discovery/'input.c')).write_text(original)
    # Stock Pluto exposes band membership only in a tiling probe. This first
    # pass discovers the band; its default sizes are never the retained result.
    invoke(pluto, discovery, 'out.c', timeout, flags)
    band, _, _ = read_schedule((_ws.resource(discovery/'pluto.log')).read_text(),
                               (_ws.resource(discovery/'out.c')).read_text(), kernel, explicit_axis)
    sizes = [kernel['ranges'][axis][1]+1 for axis in band]
    (_ws.resource(directory/'input.c')).write_text(original)
    (_ws.resource(directory/'tile.sizes')).write_text('\n'.join(map(str, sizes))+'\n')
    invoke(pluto, directory, 'scheduled.c', timeout, flags)
    raw = (_ws.resource(directory/'scheduled.c')).read_text()
    log = (_ws.resource(directory/'pluto.log')).read_text()
    final_band, vector, _ = read_schedule(log, raw, kernel, explicit_axis)
    require(final_band == band, 'Full-extent probe changed band membership')
    schedules = {}
    for sid, text in re.findall(r'^T\(S(\d+)\): \((.*)\)$', log, re.M):
        schedules[int(sid)] = [x.strip() for x in text.split(',')]
    prepared = raw
    if explicit_axis:
        depths = {values.index(explicit_axis)+1 for values in schedules.values()}
        require(len(depths) == 1, 'Reduction axis has different schedule depths')
        name = 't'+str(next(iter(depths)))
        marker = 'reduction' if reduction_axis else 'vector'
        prepared, count = re.subn(r'(?m)^(\s*)(for\s*\(\s*'+name+r'\s*=)',
                                 r'\1#pragma tilemind '+marker+r'\n\1\2', prepared)
        require(count == 1, 'Expected one explicit reduction loop')
    normalized = normalize_source(prepared, kernel['function'], pluto_output=True)
    retained = read_kernel(normalized, kernel['function'])
    require(len(retained['statements']) == len(kernel['statements']), 'Probe changed statement count')
    mapping = {}
    for sid, statement in enumerate(retained['statements'], 1):
        mapped = []
        for name in statement['loops']:
            match = re.fullmatch(r't(\d+)', name)
            require(match, 'Unexpected generated loop name')
            axis = schedules[sid][int(match[1])-1]
            require(axis in kernel['ranges'], 'Active tile/skew loop remains in retained C')
            require(retained['ranges'][name] == kernel['ranges'][axis], 'Probe changed loop extent')
            require(name not in mapping or mapping[name] == axis, 'Ambiguous generated loop mapping')
            mapping[name] = axis; mapped.append(axis)
        require(sorted(mapped) == sorted(kernel['statements'][sid-1]['loops']),
                'Probe lost or duplicated original iterators')
    require(explicit_axis or normalized.count('#pragma vector always') == raw.count('#pragma vector always') > 0,
            'Vector pragma was lost')
    upstream, upstream_log = analyze_upstream(normalized, retained)
    (_ws.resource(directory/'normalized_input.c')).write_text(normalized)
    (_ws.resource(directory/'upstream_frontend.log')).write_text(upstream_log)
    # Tiling bands must be rediscovered on the retained order. Reusing the
    # original band's axes after moving the vector loop could tile the wrong nest.
    band_probe = _ws.resource(directory/'band_probe'); band_probe.mkdir()
    (_ws.resource(band_probe/'input.c')).write_text(normalized)
    band_flags = ['--nointratileopt' if flag == '--intratileopt' else flag for flag in flags]
    invoke(pluto, band_probe, 'out.c', timeout, band_flags)
    explicit = next((v for v,a in mapping.items() if a == explicit_axis), None)
    tiling_band, marked_axis, _ = read_schedule((_ws.resource(band_probe/'pluto.log')).read_text(),
                                               (_ws.resource(band_probe/'out.c')).read_text(), retained, explicit)
    require(mapping.get(marked_axis) == vector, 'Band discovery changed the selected vector axis')
    report = dict(source=str(source), source_sha256=sha(source), function=kernel['function'],
                  band=band, probe_tile_sizes=sizes, vector_axis=vector,
                  generated_to_original=mapping,
                  tiling_band=tiling_band,
                  tiling_band_original_axes=[mapping[v] for v in tiling_band],
                  generated_loop_order=[s['loops'] for s in retained['statements']],
                  original_axis_order=[[mapping[v] for v in s['loops']] for s in retained['statements']],
                  effectively_untiled=True, automatic_fusion=False,
                  scheduled_sha256=sha(_ws.resource(directory/'scheduled.c')),
                  normalized_sha256=sha(_ws.resource(directory/'normalized_input.c')),
                  upstream_frontend=upstream, flags=FLAGS,
                  code_sha256={name: sha(_ws.resource(HERE/name)) for name in
                               ('probe.py', 'input_parser.py', 'kernel.py', 'frontend.py')},
                  rvv_validated=False, board_run=False)
    report['flags'] = flags
    if reduction_axis:
        report['explicit_reduction_axis'] = reduction_axis
        report['vector_axis_kind'] = 'reduction'
    if vector_axis:
        report['explicit_vector_axis'] = vector_axis
        report['vector_axis_kind'] = 'declared_parallel'
    (_ws.resource(directory/'probe.json')).write_text(json.dumps(report, indent=2)+'\n')
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--input', type=Path, required=True, help='Preprocessed affine C with an explicit SCoP')
    p.add_argument('--out-dir', type=Path, required=True)
    p.add_argument('--function')
    p.add_argument('--pluto', type=Path, default=_ws.resource(Path.home()/'pluto/polycc'))
    p.add_argument('--timeout', type=int, default=90)
    p.add_argument('--reduction-axis', help='Explicit custom RVV reduction axis; not a Pluto SIMD pragma')
    args = p.parse_args()
    try:
        result = probe(args.input, args.out_dir, args.function, args.pluto, args.timeout, args.reduction_axis)
        print(json.dumps({key: result[key] for key in
                          ('band', 'probe_tile_sizes', 'vector_axis', 'original_axis_order',
                           'effectively_untiled', 'automatic_fusion')}))
    except (ValueError, OSError, subprocess.TimeoutExpired) as exc:
        p.exit(2, f'probe: {exc}\n')


if __name__ == '__main__':
    main()
