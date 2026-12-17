"""Diagnostic only: request six TileMind sizes, compare stock Pluto and manual C.

The six requested dimensions are deliberately NOT claimed to be a legal Pluto
band. No upstream source is changed; production adapter behavior is unchanged.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'results/tilemind_flow/tilemind/six_axis_comparison'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import contextlib
import copy
import hashlib
import importlib.util
import io
import itertools
import json
import math
import re
import resource
from workspace_paths import subprocess
import sys
from pathlib import Path

import sympy as sp
from pycparser import c_generator, c_parser

ROOT = _ws.resource(_workspace_root / 'results/tilemind/six_axis_comparison')
CODE = _ws.resource(_workspace_root / 'tools/tilemind')
sys.path.insert(0, str(CODE))
from frontend import evaluate, parameters, policy_ok, read_schedule, reference_optimum, divisors, sha
from kernel import byte_boxes, parse_c, read_kernel
from solve import solve

SOURCE = _ws.resource(_workspace_root / 'results/tilemind/retained_code_checks/nhwc_s2/normalized_input.c')
AXES = ['oj', 'oi', 'r', 's', 'c', 'k']
GENERATED = ['t10', 't12', 't14', 't16', 't18', 't19']
EXTENTS = [7, 7, 3, 3, 256, 512]
BUDGET = 2097152


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def run(command, cwd, log, timeout=90):
    with (cwd/log).open('w') as output:
        result = subprocess.run(command, cwd=cwd, stdout=output, stderr=subprocess.STDOUT,
                                timeout=timeout, preexec_fn=limit)
    if result.returncode:
        raise RuntimeError(str(command) + '\n' + (cwd/log).read_text()[-3000:])


def upstream_boxes(source):
    pin = json.loads((_ws.resource(_workspace_root / 'tools/tilemind/upstream.json')).read_text())
    path = _ws.resource(_ws.resource(Path(pin['repository']))/pin['source_directory']/'benchmark_preprocess.py')
    assert sha(path) == pin['sha256'][path.name]
    spec = importlib.util.spec_from_file_location('original_tilemind_frontend', path)
    module = importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
    output = io.StringIO()
    with contextlib.redirect_stdout(output):
        blocks = module.extract_computation_code(str(SOURCE))
        loops = module.analyze_loop_structure(blocks)
        # Every solver dimension is considered by the upstream footprint. A
        # separate config constraint can then fix reductions to their full size.
        loops['block_tileable_dims'] = {0: dict.fromkeys(loops['loop_vars'], True)}
        latencies = {key: 1.0 for key in ('T_L1', 'T_L2', 'T_add_float',
                     'T_sub_float', 'T_mul_float', 'T_div_float')}
        accesses = module.analyze_array_accesses(blocks, latencies, 'float', loops)
        constraints = module.analyze_array_dimensions(accesses, loops)
    (_ws.resource(_workspace_root / 'results/tss/tilemind/runs/six_axis_comparison/upstream_footprint_generation.log')).write_text(output.getvalue())
    substitutions = {sp.Symbol('data_size'): 4}
    for i, axis in enumerate(GENERATED):
        substitutions[sp.Symbol(axis+'_b0_tile')] = sp.Symbol(f'd{i}_b0_tile')
    boxes = {array: sp.expand(sp.sympify(expression).subs(substitutions))
             for expression, array in constraints['expr_to_array'].items()}
    assert set(boxes) == {'I', 'W', 'O'}
    return boxes


def manual_source(source, tiles):
    names = dict(zip(AXES, tiles)); extents = dict(zip(AXES, EXTENTS))
    lines = ['void conv_kernel(void) {', '#pragma scop']
    indent = 1
    for axis in AXES:
        lines.append('  '*indent + f'for (int {axis}T=0; {axis}T<{extents[axis]}; {axis}T+={names[axis]}) {{')
        indent += 1
    # Output stationary inside each reduction cache tile: one scalar load/store
    # of each partial output. In whole_reductions this is one pass in total.
    for axis in ['oj', 'oi', 'k']:
        if axis == 'k':
            lines.extend(['  '*indent+'#pragma ivdep', '  '*indent+'#pragma vector always'])
        lines.append('  '*indent + f'for (int {axis}={axis}T; {axis}<min({extents[axis]}, {axis}T+{names[axis]}); {axis}++) {{')
        indent += 1
    lines.append('  '*indent + 'float partial = O[0][oj][oi][k];')
    for axis in ['r', 's', 'c']:
        lines.append('  '*indent + f'for (int {axis}={axis}T; {axis}<min({extents[axis]}, {axis}T+{names[axis]}); {axis}++) {{')
        indent += 1
    lines.append('  '*indent + 'partial += W[r][s][c][k] * I[0][2*oj+r][2*oi+s][c];')
    for _ in range(3):
        indent -= 1; lines.append('  '*indent+'}')
    lines.append('  '*indent + 'O[0][oj][oi][k] = partial;')
    for _ in range(9):
        indent -= 1; lines.append('  '*indent+'}')
    lines.extend(['#pragma endscop', '}'])
    body = c_parser.CParser().parse('\n'.join(lines)).ext[0].body
    ast = parse_c(source)
    fn = next(n for n in ast.ext if hasattr(n, 'decl') and n.decl.name == 'conv_kernel')
    fn.body = body
    prefix = re.findall(r'^[ \t]*#[ \t]*(?:include|define)[^\n]*', source, re.M)
    return '\n'.join(prefix+[c_generator.CGenerator().visit(ast)])+'\n'


def build_and_check(directory, filename):
    binary = filename.removesuffix('.c')+'_check'
    run(['gcc', '-O1', '-std=c99', '-ffp-contract=off', '-Wno-unknown-pragmas',
         filename, '-lm', '-o', binary], directory, filename+'.build.log', 45)
    run(['./'+binary], directory, filename+'.check.log', 45)
    text = (_ws.resource(directory/(filename+'.check.log'))).read_text().strip()
    assert text == 'checksum 97.0 reference 97.0', text
    return text


def optimum_tiles(model):
    result = []
    domains = [divisors(model['extents'][axis]) for axis in AXES]
    expression = compile(model['footprint_expression'], '<footprint>', 'eval')
    for tiles in itertools.product(*domains):
        if not policy_ok(model, tiles):
            continue
        cost = math.prod(n//t for n, t in zip(EXTENTS, tiles))
        if cost != model['reference']['minimum_tile_count']:
            continue
        env = {f'd{i}_b0_tile': t for i, t in enumerate(tiles)}
        if eval(expression, {'__builtins__': {}}, env) <= BUDGET:
            result.append(list(tiles))
    return result


def main():
    source = SOURCE.read_text(); kernel = read_kernel(source)
    boxes = {'script_bbox': byte_boxes(kernel, GENERATED), 'tilemind': upstream_boxes(source)}
    base = dict(version=2, function='conv_kernel', band=AXES, extents=dict(zip(AXES, EXTENTS)),
                vector_axis='k', vector_policy='none', vlen=1024, lmul=1, vlmax=32,
                cache_bytes=BUDGET, reserve_fraction=0, budget_bytes=BUDGET,
                candidate_family='upstream_divisors', objective='minimum_tile_count',
                actual_stock_pluto_band=['oj', 'oi', 'r'],
                requested_axes_are_not_a_verified_pluto_band=True,
                source=str(SOURCE), source_sha256=sha(SOURCE))
    records = []
    for scenario, keep in [('free', []), ('whole_reductions', ['r', 's', 'c'])]:
        for name, footprints in boxes.items():
            directory = _ws.resource(_ws.resource(ROOT/scenario)/name); directory.mkdir(parents=True, exist_ok=False)
            model = copy.deepcopy(base)
            model.update(keep_whole=keep, footprint_origin=name,
                         footprints={key: str(value) for key, value in footprints.items()},
                         footprint_expression=str(sp.expand(sum(footprints.values()))))
            model['reference'] = reference_optimum(model, 100000)
            (_ws.resource(directory/'model.json')).write_text(json.dumps(model, indent=2)+'\n')
            params = parameters(model)
            (_ws.resource(directory/'ilp_params.py')).write_text('# Generated by our frontend; upstream TileMind is unchanged.\n'
                + '\n'.join(f'{key} = {value!r}' for key, value in params.items())+'\n')
            solution = solve(directory)
            tiles = solution['tiles']
            print(scenario, name, 'SOLVED', tiles, 'tiles', solution['tile_count'], flush=True)
            # Supply all six values exactly as returned to stock Pluto.
            pluto = _ws.resource(directory/'pluto'); pluto.mkdir()
            (_ws.resource(pluto/'input.c')).write_text(source)
            (_ws.resource(pluto/'tile.sizes')).write_text((_ws.resource(directory/'tile.sizes')).read_text())
            command = [str(_ws.resource(Path.home()/'pluto/polycc')), 'input.c', '--pet', '--tile', '--identity',
                       '--intratileopt', '--prevector', '--noparallel', '--nodiamond-tile',
                       '--nounrolljam', '--debug', '-o', 'out.c']
            (_ws.resource(pluto/'command.json')).write_text(json.dumps(command, indent=2)+'\n')
            run(command, pluto, 'pluto.log')
            log = (_ws.resource(pluto/'pluto.log')).read_text()
            real_band, vector, _ = read_schedule(log, (_ws.resource(pluto/'out.c')).read_text(), kernel)
            tiled_schedule = next(s for s in re.findall(r'^T\(S1\): \((.*)\)$', log, re.M) if '/' in s)
            actual = list(EXTENTS)
            for axis in real_band:
                position = GENERATED.index(axis)
                applied = int(re.search(r'\b'+axis+r'/(\d+)', tiled_schedule)[1])
                actual[position] = applied
            manual = _ws.resource(directory/'manual'); manual.mkdir()
            (_ws.resource(manual/'manual.c')).write_text(manual_source(source, tiles))
            pluto_check = build_and_check(pluto, 'out.c')
            manual_check = build_and_check(manual, 'manual.c')
            cross = {}
            for other, values in boxes.items():
                cross_model = dict(model, footprint_expression=str(sp.expand(sum(values.values()))))
                cross[other] = {'requested_bytes': evaluate(cross_model, tiles)[0],
                                'pluto_applied_bytes': evaluate(cross_model, actual)[0]}
            record = dict(scenario=scenario, footprint=name, order=AXES, requested_tiles=tiles,
                          all_optimal_choices=optimum_tiles(model), pluto_applied_tiles=actual,
                          model_tile_count=solution['tile_count'],
                          pluto_tile_count=math.prod(n//t for n, t in zip(EXTENTS, actual)),
                          all_six_tiles_applied=(actual == tiles), footprints=cross,
                          manual_output_passes_per_point=math.prod(n//t for n, t in zip(EXTENTS[2:5], tiles[2:5])),
                          pluto_native_check=pluto_check, manual_native_check=manual_check,
                          rvv_validated=False, board_run=False)
            (_ws.resource(directory/'comparison.json')).write_text(json.dumps(record, indent=2)+'\n')
            records.append(record)
            print(json.dumps(record), flush=True)
            (_ws.resource(_workspace_root / 'results/tilemind/six_axis_comparison/results.json')).write_text(json.dumps(records, indent=2)+'\n')
    (_ws.resource(_workspace_root / 'results/tilemind/six_axis_comparison/provenance.json')).write_text(json.dumps({'source_sha256':sha(SOURCE),
         'experiment_sha256':sha(_ws.resource(Path(__file__))), 'common_budget_bytes':BUDGET,
         'vector_policy':'none', 'note':'Host integer-valued dataset only; no speed measurement. Free reduction tiling may change FP summation order.'}, indent=2)+'\n')


if __name__ == '__main__':
    main()
