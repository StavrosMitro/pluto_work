#!/usr/bin/env python3
"""Pluto artifacts -> an explicit LLC-byte model -> upstream ilp_params.py."""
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

HERE = Path(__file__).resolve().parent


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def divisors(n):
    small = [d for d in range(1, math.isqrt(n)+1) if n % d == 0]
    return sorted(set(small + [n//d for d in small]))


def read_schedule(log, output, kernel):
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
    require(len(bands) == 1, 'Evaluate separate bands/nests in separate input files')
    depths = [int(x)-1 for x in re.findall(r't(\d+)', bands[0][0])]
    require(set(map(int, re.findall(r'S(\d+)', bands[0][1]))) == set(history),
            'The band must cover all statements in the input SCoP')
    band = []
    for depth in depths:
        coords = [history[sid][0][depth] for sid in history]
        if all(re.fullmatch(r'-?\d+', x) for x in coords):
            continue
        require(len(set(coords)) == 1 and coords[0] in kernel['ranges'],
                'Fused band needs matching iterators/domains across statements')
        band.append(coords[0])
    require(band and len(set(band)) == len(band), 'Invalid tilable band')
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


def reference_optimum(model, limit):
    domains = [divisors(model['extents'][v]) for v in model['band']]
    combinations = math.prod(map(len, domains))
    require(combinations <= limit, f'{combinations} combinations exceed limit {limit}')
    # A compiled arithmetic expression keeps the independent diagnostic inexpensive.
    cost = compile(model['footprint_expression'], '<footprint>', 'eval')
    feasible, optimum = 0, None
    for tiles in itertools.product(*domains):
        if not policy_ok(model, tiles):
            continue
        amount = eval(cost, {'__builtins__': {}}, {f'd{i}_b0_tile': t for i, t in enumerate(tiles)})
        if amount <= model['budget_bytes']:
            feasible += 1
            objective = math.prod(model['extents'][v]//t for v, t in zip(model['band'], tiles))
            optimum = objective if optimum is None else min(optimum, objective)
    require(feasible, 'No feasible divisor tiles for this budget/vector/keep-whole policy')
    return {'combinations': combinations, 'feasible': feasible, 'minimum_tile_count': optimum}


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


def prepare(source, log, output, cache_bytes=2097152, reserve_fraction=0.125,
            vlen=1024, lmul=1, vector_policy='minimum', keep_whole=(),
            function=None, max_combinations=100000, artifacts=None):
    require(cache_bytes > 0 and 0 <= reserve_fraction < 1, 'Invalid byte budget')
    require(vlen > 0 and vlen % 32 == 0 and lmul in (1, 2, 4, 8), 'Invalid VLEN/LMUL')
    require(vector_policy in ('none', 'minimum', 'multiple'), 'Invalid vector policy')
    normalized = normalize_source(source)
    kernel = read_kernel(normalized, function)
    upstream, upstream_log = analyze_upstream(normalized, kernel)
    if artifacts is not None:
        artifacts.update(normalized_input=normalized, upstream_frontend_log=upstream_log)
    band, axis, schedule = read_schedule(log, output, kernel)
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
                 objective='minimum_tile_count', candidate_family='upstream_divisors')
    model['reference'] = reference_optimum(model, max_combinations)
    return model, parameters(model)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--input', type=Path, required=True, help='Preprocessed C used in the Pluto probe')
    p.add_argument('--pluto-log', type=Path, required=True)
    p.add_argument('--pluto-output', type=Path, required=True)
    p.add_argument('--out-dir', type=Path, required=True, help='New, separate run directory')
    p.add_argument('--function')
    p.add_argument('--cache-bytes', type=int, default=2097152)
    p.add_argument('--reserve-fraction', type=float, default=0.125)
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
        model['inputs'] = {name: {'path': str(path.resolve()), 'sha256': sha(path)}
                           for name, path in [('source', args.input), ('pluto_log', args.pluto_log),
                                              ('pluto_output', args.pluto_output)]}
        model['frontend_sha256'] = {name: sha(HERE/name) for name in
                                   ('frontend.py', 'kernel.py', 'input_parser.py')}
        args.out_dir.mkdir(parents=True, exist_ok=False)
        (args.out_dir/'normalized_input.c').write_text(artifacts['normalized_input'])
        (args.out_dir/'upstream_frontend.log').write_text(artifacts['upstream_frontend_log'])
        (args.out_dir/'model.json').write_text(json.dumps(model, indent=2)+'\n')
        (args.out_dir/'ilp_params.py').write_text('# Generated by our frontend; upstream TileMind is unchanged.\n'
            + '\n'.join(f'{k} = {v!r}' for k, v in params.items())+'\n')
        print(json.dumps({'run': str(args.out_dir), 'band': model['band'],
                          'vector_axis': model['vector_axis'], 'budget_bytes': model['budget_bytes'],
                          'reference': model['reference']}))
    except (ValueError, OSError) as exc:
        p.exit(2, f'frontend: {exc}\n')


if __name__ == '__main__':
    main()
