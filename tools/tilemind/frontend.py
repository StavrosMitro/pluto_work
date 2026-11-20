#!/usr/bin/env python3
"""Pluto artifacts -> an explicit LLC-byte model -> upstream ilp_params.py."""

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
import hashlib
import itertools
import json
import math
import re
from pathlib import Path

import sympy as sp

from kernel import byte_boxes, read_kernel, require
from input_parser import analyze_upstream, normalize_source

HERE = _ws.resource(_workspace_root / 'tools/tilemind')


def sha(path):
    return hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest()


def divisors(n):
    small = [d for d in range(1, math.isqrt(n)+1) if n % d == 0]
    return sorted(set(small + [n//d for d in small]))


def read_schedule(log, output, kernel, vector_axis=None):
    history = {}
    for sid, values in re.findall(r'^T\(S(\d+)\): \((.*)\)$', log, re.M):
        history.setdefault(int(sid), []).append([x.strip() for x in values.split(',')])
    count = len(kernel['statements'])
    require(set(history) == set(range(1, count+1)), 'Source statements do not match Pluto statement IDs')
    for sid, statement in enumerate(kernel['statements'], 1):
        coordinates = history[sid][0]
        require(all(x in statement['loops'] or re.fullmatch(r'-?\d+', x) for x in coordinates),
                'Only permutation schedules are supported (no skewing or affine mixtures)')
        require(sorted(x for x in coordinates if x in statement['loops']) == sorted(statement['loops']),
                'Schedule does not contain each source iterator exactly once')
    require('[pluto_tile] Outermost tilable bands' in log,
            'Need a Pluto tiling probe log to identify the tilable band')
    section = log.split('[pluto_tile] Outermost tilable bands', 1)[1].split(
        '[pluto_tile] Innermost tilable bands', 1)[0]
    bands = re.findall(r'\(([^\n]*)\) with stmts \{([^}]*)\}', section)
    if not bands and re.search(r'\b0 bands\b', section):
        # Stock Pluto prints "0 bands" for a single-loop nest, but still
        # applies ordinary one-dimensional tiling (i/T,i). Derive only this
        # unambiguous case from the already verified identity schedules.
        loop_lists = [s['loops'] for s in kernel['statements']]
        if loop_lists and all(len(x) == 1 and x == loop_lists[0] for x in loop_lists):
            axis = loop_lists[0][0]
            depths = {history[sid][0].index(axis) + 1 for sid in history}
            if len(depths) == 1:
                bands = [('t' + str(next(iter(depths))), ','.join('S' + str(sid) for sid in history))]
    require(len(bands) == 1, 'Evaluate separate bands/nests in separate input files')
    depths = [int(x)-1 for x in re.findall(r't(\d+)', bands[0][0])]
    require(set(map(int, re.findall(r'S(\d+)', bands[0][1]))) == set(history),
            'The band must cover all statements in the input SCoP')
    band = []
    for depth in depths:
        coords = [history[sid][0][depth] for sid in history]
        if all(re.fullmatch(r'-?\d+', x) for x in coords):
            continue
        axes = set(coords) & set(kernel['ranges'])
        require(len(axes) == 1, 'Fused band needs one iterator per schedule coordinate')
        axis = next(iter(axes))
        require(all(value == axis or
                    (value == '0' and axis not in kernel['statements'][sid-1]['loops'])
                    for sid, value in zip(history, coords)),
                'Fused band has incompatible iterator/constant coordinates')
        band.append(axis)
    require(band and len(set(band)) == len(band), 'Invalid tilable band')
    if vector_axis is not None:
        require(vector_axis in kernel['ranges'], 'Explicit reduction axis is absent from the source')
        return band, vector_axis, {str(sid): values[0] for sid, values in history.items()}
    vectors = set(re.findall(r'#pragma vector always\s+for\s*\(\s*t(\d+)\s*=', output))
    require(len(vectors) == 1, 'Expected one common marked vector-loop depth')
    depth = int(next(iter(vectors)))-1
    require(all(depth < len(history[sid][-1]) for sid in history), 'Invalid vector-loop depth')
    axes = {history[sid][-1][depth] for sid in history}
    require(len(axes) == 1 and next(iter(axes)) in kernel['ranges'],
            'Vector coordinate is not one common source iterator')
    return band, next(iter(axes)), {str(sid): values[0] for sid, values in history.items()}


def policy_ok(model, tiles):
    values = dict(zip(model['band'], tiles))
    if any(values[v] != model['extents'][v] for v in model['keep_whole']):
        return False
    axis = model['vector_axis']
    if axis not in values or model['vector_policy'] == 'none':
        return True
    t, n, vl = values[axis], model['extents'][axis], model['vlmax']
    if model['vector_policy'] == 'minimum':
        return t >= min(n, vl)
    return t == n or t % vl == 0


def evaluate(model, tiles):
    symbols = {sp.Symbol(f'd{i}_b0_tile'): t for i, t in enumerate(tiles)}
    amount = int(sp.sympify(model['footprint_expression']).subs(symbols))
    objective = math.prod(model['extents'][v]//t for v, t in zip(model['band'], tiles))
    return amount, objective


def feasible_candidates(model, domains, limit):
    """Apply our config to a supplied candidate family; do not invent tile sizes."""
    combinations = math.prod(map(len, domains))
    require(combinations <= limit, f'{combinations} combinations exceed limit {limit}')
    cost = compile(model['footprint_expression'], '<footprint>', 'eval')
    feasible = []
    for tiles in itertools.product(*domains):
        if not policy_ok(model, tiles):
            continue
        amount = eval(cost, {'__builtins__': {}}, {f'd{i}_b0_tile': t for i, t in enumerate(tiles)})
        if amount <= model['budget_bytes']:
            objective = math.prod(model['extents'][v]//t for v, t in zip(model['band'], tiles))
            feasible.append(dict(tiles=list(tiles), footprint_bytes=amount, tile_count=objective))
    require(feasible, 'No feasible divisor tiles for this budget/vector/keep-whole policy')
    return feasible


def reference_optimum(model, limit):
    domains = [divisors(model['extents'][v]) for v in model['band']]
    feasible = feasible_candidates(model, domains, limit)
    return {'combinations': math.prod(map(len, domains)), 'feasible': len(feasible),
            'minimum_tile_count': min(row['tile_count'] for row in feasible)}


def parameters(model):
    variables = [f'd{i}_b0' for i in range(len(model['band']))]
    forbidden = []
    for i, axis in enumerate(model['band']):
        tile, extent = variables[i]+'_tile', model['extents'][axis]
        if axis in model['keep_whole']:
            forbidden.append(f'({tile} != {extent})')
        if axis == model['vector_axis']:
            if model['vector_policy'] == 'minimum':
                forbidden.append(f'({tile} < {min(extent, model["vlmax"])})')
            elif model['vector_policy'] == 'multiple':
                forbidden.append(f'({tile} != {extent} and {tile} % {model["vlmax"]} != 0)')
    constraint = model['footprint_expression']
    for term in forbidden:
        constraint += f' + {model["budget_bytes"]+1}*{term}'
    objective = ' * '.join(v+'_blocks' for v in variables)
    params = dict(L1_size=model['budget_bytes'], L2_size=0, cache_line=1,
                  num_threads=1, data_type='float', data_size=4,
                  T_L1=1.0, T_L2=1.0, T_add=1.0, T_mul=1.0, T_op1=1.0,
                  loop_vars=variables, array_column_major_dims={},
                  block_tileable_dims={0: dict.fromkeys(variables, True)},
                  read_only_constraint=constraint, block_0_read_only_constraint=constraint,
                  read_write_constraint=None, block_0_read_write_constraint=None,
                  objective_function=objective, block_0_objective=objective)
    # Omit array-role declarations: prevent the solver's alternate role strategy
    # from bypassing this numeric shared-byte constraint. Every array is in it.
    params.update({v+'_size': model['extents'][axis] for v, axis in zip(variables, model['band'])})
    return params


def prepare(source, log, output, cache_bytes=2097152, reserve_fraction=0.0,
            vlen=1024, lmul=1, vector_policy='minimum', keep_whole=(),
            function=None, max_combinations=100000, artifacts=None, vector_axis=None):
    require(cache_bytes > 0 and 0 <= reserve_fraction < 1, 'Invalid byte budget')
    require(vlen > 0 and vlen % 32 == 0 and lmul in (1, 2, 4, 8), 'Invalid VLEN/LMUL')
    require(vector_policy in ('none', 'minimum', 'multiple'), 'Invalid vector policy')
    normalized = normalize_source(source)
    kernel = read_kernel(normalized, function)
    upstream, upstream_log = analyze_upstream(normalized, kernel)
    if artifacts is not None:
        artifacts.update(normalized_input=normalized, upstream_frontend_log=upstream_log)
    band, axis, schedule = read_schedule(log, output, kernel, vector_axis)
    # A reduction followed by an epilogue can have a padded zero coordinate
    # in the epilogue schedule. Keep that non-common axis whole: no partial
    # reduction tile may be mistaken for a completed gradient by the update.
    partial = [v for v in band if any(v not in s['loops'] for s in kernel['statements'])]
    keep_whole = list(dict.fromkeys(list(keep_whole) + partial))
    require(set(keep_whole) <= set(band), '--keep-whole must name axes in the tilable band')
    boxes = byte_boxes(kernel, band)
    model = dict(version=2, function=kernel['function'], band=band, schedule=schedule,
                 upstream_frontend=upstream,
                 normalized_input_sha256=hashlib.sha256(normalized.encode()).hexdigest(),
                 ranges=kernel['ranges'], array_shapes=kernel['arrays'],
                 vector_axis=axis, extents={v: hi-lo+1 for v, (lo, hi) in kernel['ranges'].items()},
                 footprints={k: str(v) for k, v in boxes.items()},
                 footprint_expression=str(sp.expand(sum(boxes.values()))),
                 cache_bytes=cache_bytes, reserve_fraction=reserve_fraction,
                 budget_bytes=math.floor(cache_bytes*(1-reserve_fraction)),
                 vlen=vlen, lmul=lmul, vlmax=vlen*lmul//32,
                 vector_policy=vector_policy, keep_whole=list(keep_whole),
                 noncommon_band_axes_kept_whole=partial,
                 objective='minimum_tile_count', candidate_family='upstream_divisors')
    # These axes have no solver variable: their full lengths are already
    # substituted into byte_boxes, so they still contribute to LLC capacity.
    model['untiled_extents'] = {v: n for v, n in model['extents'].items() if v not in band}
    model['reference'] = reference_optimum(model, max_combinations)
    return model, parameters(model)


def prepare_probe(directory, **options):
    """Bind the model to the retained C and its own band-discovery artifacts."""
    directory = _ws.resource(_ws.resource(Path(directory)).resolve())
    report = json.loads((_ws.resource(directory/'probe.json')).read_text())
    paths = dict(source=_ws.resource(directory/'normalized_input.c'),
                 pluto_log=_ws.resource(directory/'band_probe/pluto.log'),
                 pluto_output=_ws.resource(directory/'band_probe/out.c'))
    require(sha(paths['source']) == report['normalized_sha256'], 'Retained probe C was modified')
    require(sha(_ws.resource(directory/'band_probe/input.c')) == sha(paths['source']),
            'Band discovery used a different C input')
    command = json.loads((_ws.resource(directory/'band_probe/command.json')).read_text())
    flags = command[2:-2]
    required = {'--tile', '--identity', '--nointratileopt', '--prevector', '--nounrolljam',
                '--noparallel', '--nodiamond-tile', '--debug'}
    require(required <= set(flags) and '--intratileopt' not in flags,
            'Band probe must preserve the retained loop order')
    artifacts = {}
    explicit = next((v for v,a in report['generated_to_original'].items()
                     if a == report.get('explicit_reduction_axis', report.get('explicit_vector_axis'))), None)
    model, params = prepare(*(paths[k].read_text() for k in ('source', 'pluto_log', 'pluto_output')),
                            function=report['function'], artifacts=artifacts, vector_axis=explicit, **options)
    if explicit is not None:
        key = 'explicit_reduction_axis' if report.get('explicit_reduction_axis') else 'explicit_vector_axis'
        model[key] = explicit
        model['vector_axis_kind'] = report['vector_axis_kind']
    require(model['band'] == report['tiling_band'], 'Band differs from probe.json')
    require(report['generated_to_original'].get(model['vector_axis']) == report['vector_axis'],
            'Band probe changed the selected vector axis')
    model['inputs'] = {name: {'path': str(path), 'sha256': sha(path)} for name, path in paths.items()}
    model['probe'] = str(directory)
    model['generated_to_original'] = report['generated_to_original']
    model['band_original_axes'] = [report['generated_to_original'][v] for v in model['band']]
    model['tiling_flags'] = flags
    return model, params, artifacts


def write_run(directory, model, params, artifacts):
    directory = _ws.resource(Path(directory))
    model['frontend_sha256'] = {name: sha(_ws.resource(HERE/name)) for name in
                               ('frontend.py', 'kernel.py', 'input_parser.py')}
    directory.mkdir(parents=True, exist_ok=False)
    (_ws.resource(directory/'normalized_input.c')).write_text(artifacts['normalized_input'])
    (_ws.resource(directory/'upstream_frontend.log')).write_text(artifacts['upstream_frontend_log'])
    (_ws.resource(directory/'model.json')).write_text(json.dumps(model, indent=2)+'\n')
    (_ws.resource(directory/'ilp_params.py')).write_text('# Generated by our frontend; upstream TileMind is unchanged.\n'
        + '\n'.join(f'{k} = {v!r}' for k, v in params.items())+'\n')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--input', type=Path, required=True, help='Preprocessed C used in the Pluto probe')
    p.add_argument('--pluto-log', type=Path, required=True)
    p.add_argument('--pluto-output', type=Path, required=True)
    p.add_argument('--out-dir', type=Path, required=True, help='New, separate run directory')
    p.add_argument('--function')
    p.add_argument('--cache-bytes', type=int, default=2097152)
    p.add_argument('--reserve-fraction', type=float, default=0.0)
    p.add_argument('--vlen', type=int, default=1024)
    p.add_argument('--lmul', type=int, choices=(1, 2, 4, 8), default=1)
    p.add_argument('--vector-policy', choices=('none', 'minimum', 'multiple'), default='minimum')
    p.add_argument('--keep-whole', nargs='*', default=[])
    p.add_argument('--max-combinations', type=int, default=100000)
    args = p.parse_args()
    try:
        artifacts = {}
        model, params = prepare(args.input.read_text(), args.pluto_log.read_text(),
                                args.pluto_output.read_text(), args.cache_bytes,
                                args.reserve_fraction, args.vlen, args.lmul,
                                args.vector_policy, args.keep_whole, args.function,
                                args.max_combinations, artifacts=artifacts)
        model['inputs'] = {name: {'path': str(_ws.resource(path.resolve())), 'sha256': sha(path)}
                           for name, path in [('source', args.input), ('pluto_log', args.pluto_log),
                                              ('pluto_output', args.pluto_output)]}
        write_run(args.out_dir, model, params, artifacts)
        print(json.dumps({'run': str(args.out_dir), 'band': model['band'],
                          'vector_axis': model['vector_axis'], 'budget_bytes': model['budget_bytes'],
                          'reference': model['reference']}))
    except (ValueError, OSError) as exc:
        p.exit(2, f'frontend: {exc}\n')


if __name__ == '__main__':
    main()
