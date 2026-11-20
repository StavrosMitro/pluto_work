"""Conservative LLC-byte adapter for retained multi-phase fusion groups.

No vector-axis selection, fusion search or tool patch. Replay the retained
source order through stock .precut tiling; model the discovered outer band.
Unknown/non-affine access spans use the full declared array dimension.
"""
import copy
import json
import math
from pathlib import Path
import re

import sympy as sp
from pycparser import c_ast, c_generator

from frontend import parameters, reference_optimum, sha
from kernel import affine, integer, parse_c, require
from probe import invoke
from solve import solve

FLAGS = ['--pet', '--lastwriter', '--maxfuse', '--tile', '--nointratileopt',
         '--noprevector', '--noparallel', '--nodiamond-tile', '--nounrolljam', '--debug']
GEN = c_generator.CGenerator()


def affine_parity_guards(text, function):
    """Preserve positive odd-position guards through PET re-extraction.

    (v+1)%2==0 becomes exists q in [0, floor((upper-1)/2)]:
    v==2*q+1. This only handles the observed constant-bound pooling case.
    """
    if '%' not in text:
        return text
    ast = parse_c(text)
    fn = next(n for n in ast.ext if isinstance(n, c_ast.FuncDef) and n.decl.name == function)
    serial = 0
    def transform(node, bounds):
        nonlocal serial
        if isinstance(node, c_ast.For):
            name = node.init.decls[0].name if isinstance(node.init, c_ast.DeclList) else node.init.lvalue.name
            bound = dict(bounds)
            try:
                upper = integer(node.cond.right)-int(node.cond.op=='<')
                low_node = node.init.decls[0].init if isinstance(node.init, c_ast.DeclList) else node.init.rvalue
                lower = integer(low_node)
                bound[name] = (lower, upper)
            except ValueError:
                pass
            node.stmt = transform(node.stmt, bound)
        elif isinstance(node, c_ast.Compound):
            node.block_items = [transform(x, bounds) for x in node.block_items or []]
        elif isinstance(node, c_ast.If):
            cond = node.cond
            if (isinstance(cond, c_ast.BinaryOp) and cond.op=='=='
                    and isinstance(cond.left, c_ast.BinaryOp) and cond.left.op=='%'):
                require(integer(cond.right)==0 and integer(cond.left.right)==2 and node.iffalse is None,
                        'Unsupported modulo guard')
                expr = sp.expand(affine(cond.left.left))
                require(len(expr.free_symbols)==1, 'Expected one pooling parity iterator')
                var = next(iter(expr.free_symbols))
                require(sp.expand(expr-var)==1 and str(var) in bounds and bounds[str(var)][0]>=0,
                        'Only bounded nonnegative odd-position guards are supported')
                upper = bounds[str(var)][1]
                q = 'q'+str(serial); serial += 1
                require(not re.search(r'\b'+q+r'\b', text), 'Auxiliary iterator collision')
                count = (upper+1)//2
                require(count>0, 'Empty parity domain')
                dummy = parse_c(f'void dummy(void) {{for(int {q}=0;{q}<{count};{q}++) if({var}==2*{q}+1) {{}}}}')
                loop = dummy.ext[0].body.block_items[0]
                loop.stmt.iftrue = transform(node.iftrue, bounds)
                return loop
            node.iftrue = transform(node.iftrue, bounds)
            if node.iffalse is not None:
                node.iffalse = transform(node.iffalse, bounds)
        return node
    fn.body = transform(fn.body, {})
    header = '\n'.join(line for line in text.splitlines()
                       if line.lstrip().startswith('#') and not line.lstrip().startswith('#pragma'))
    return header+'\n'+GEN.visit(ast)+'\n'


def inventory(text, name):
    ast = parse_c(text)
    fn = next(n for n in ast.ext if isinstance(n, c_ast.FuncDef) and n.decl.name == name)
    arrays, element_bytes = {}, {}
    arguments = fn.decl.type.args.params if fn.decl.type.args else []
    for decl in ast.ext + arguments:
        if not isinstance(decl, c_ast.Decl) or not isinstance(decl.type, c_ast.ArrayDecl):
            continue
        typ, dims = decl.type, []
        while isinstance(typ, c_ast.ArrayDecl):
            dims.append(integer(typ.dim)); typ = typ.type
        require(isinstance(typ, c_ast.TypeDecl) and typ.type.names in (['float'], ['int']),
                'Fusion adapter supports declared FP32/int32 arrays only')
        arrays[decl.name] = dims
        element_bytes[decl.name] = 4
    statements = []
    refs = {name: [] for name in arrays}
    stack = []
    constants = {}

    def expression(node):
        return sp.expand(affine(node).subs({sp.Symbol(k): v for k, v in constants.items()}))

    def walk(node):
        if isinstance(node, c_ast.For):
            if isinstance(node.init, c_ast.DeclList):
                var, low = node.init.decls[0].name, expression(node.init.decls[0].init)
            else:
                var, low = node.init.lvalue.name, expression(node.init.rvalue)
            require(isinstance(node.cond, c_ast.BinaryOp) and node.cond.op in ('<', '<='),
                    'Only increasing source loops are supported')
            high = expression(node.cond.right) - int(node.cond.op == '<')
            length = sp.expand(high-low+1)
            require(length.is_Integer and length > 0,
                    'Nonrectangular loop extent requires an explicit adapter extension: ' + GEN.visit(node.cond))
            stack.append({'variable': var, 'extent': int(length), 'lower': str(low), 'upper': str(high)})
            saved = constants.pop(var, None)
            walk(node.stmt)
            if saved is not None:
                constants[var] = saved
            stack.pop()
        elif isinstance(node, c_ast.Assignment):
            if isinstance(node.lvalue, c_ast.ID):
                value = expression(node.rvalue)
                if not value.free_symbols:
                    constants[node.lvalue.name] = value
                return
            row = {'loops': copy.deepcopy(stack), 'statement': GEN.visit(node), 'accesses': []}
            class Access(c_ast.NodeVisitor):
                def visit_ArrayRef(self, acc):
                    indexes, base = [], acc
                    while isinstance(base, c_ast.ArrayRef):
                        try:
                            index = str(affine(base.subscript))
                        except ValueError:
                            index = None
                        indexes.insert(0, index); base = base.name
                    require(isinstance(base, c_ast.ID) and base.name in arrays,
                            'Missing declared array')
                    require(len(indexes) == len(arrays[base.name]), 'Array rank mismatch')
                    row['accesses'].append([base.name, indexes])
                    refs[base.name].append(indexes)
            Access().visit(node.lvalue); Access().visit(node.rvalue)
            statements.append(row)
        elif isinstance(node, c_ast.If):
            walk(node.iftrue)
            if node.iffalse:
                walk(node.iffalse)
        else:
            for _, child in node.children():
                walk(child)
    walk(fn.body)
    return arrays, element_bytes, statements, refs


def schedules(log):
    before = log.split('[Pluto] After tiling:', 1)[0]
    result = {}
    for sid, values in re.findall(r'^T\(S(\d+)\): \((.*)\)$', before, re.M):
        result.setdefault(sid, [x.strip() for x in values.split(',')])
    require(result, 'Missing retained identity schedules')
    return result


def model_for(source, log, function, cache_bytes, reserve_fraction, max_combinations=100000):
    arrays, element_bytes, statements, refs = inventory(source, function)
    schedule = schedules(log)
    require(len(schedule) == len(statements),
            'PET statement inventory differs from the source; refusing an unbound footprint')
    section = log.split('[pluto_tile] Outermost tilable bands', 1)[1].split(
        '[pluto_tile] Innermost tilable bands', 1)[0]
    bands = re.findall(r'\(([^\n]*)\) with stmts \{([^}]*)\}', section)
    require(len(bands) == 1, 'This fusion group needs separate modelling of multiple outer bands')
    depths = [int(n)-1 for n in re.findall(r't(\d+)', bands[0][0])]
    members = set(re.findall(r'S(\d+)', bands[0][1]))
    require(members == set(schedule), 'Outer band does not cover the entire fusion group')
    # Band coordinates can represent different source iterators in peeled
    # phases. Model schedule positions, not one global logical iterator.
    band, extents, coordinate_depths, coordinate_ranges = [], {}, {}, {}
    def interval(expr, bounds):
        value = sp.sympify(expr)
        low = high = int(value.subs({v: 0 for v in value.free_symbols}))
        for var in value.free_symbols:
            coefficient = sp.diff(value, var)
            require(coefficient.is_Integer and str(var) in bounds, 'Non-affine band bound')
            first, last = bounds[str(var)]
            low += min(int(coefficient)*first, int(coefficient)*last)
            high += max(int(coefficient)*first, int(coefficient)*last)
        return low, high
    for depth in depths:
        coords = [schedule[sid][depth] for sid in schedule]
        active = set(x for x in coords if not re.fullmatch(r'-?\d+', x))
        if not active:
            continue
        require(all(re.fullmatch(r'[A-Za-z_]\w*', x) for x in active),
                'Affine/skew band coordinate unsupported')
        limits = []
        for sid in schedule:
            coordinate = schedule[sid][depth]
            if re.fullmatch(r'-?\d+', coordinate):
                limits.append((int(coordinate), int(coordinate)))
                continue
            bounds = {}
            for loop in statements[int(sid)-1]['loops']:
                lo = interval(loop['lower'], bounds)[0]
                hi = interval(loop['upper'], bounds)[1]
                bounds[loop['variable']] = (lo, hi)
            require(coordinate in bounds, 'Band iterator is absent from source domain')
            limits.append(bounds[coordinate])
        axis = 'b'+str(len(band))
        low, high = min(x[0] for x in limits), max(x[1] for x in limits)
        band.append(axis); extents[axis] = high-low+1
        coordinate_depths[axis] = depth
        coordinate_ranges[axis] = {'lower': low, 'upper': high,
                                  'source_iterators': sorted(active)}
    require(band, 'No actual loop tile coordinate')
    keep_whole = []
    for axis in band:
        depth = coordinate_depths[axis]
        roles = []
        for sid, statement in enumerate(statements, 1):
            if not re.match(r'^O\[.*\s\+=', statement['statement']):
                continue
            coordinate = schedule[str(sid)][depth]
            if re.fullmatch(r'-?\d+', coordinate):
                continue
            output_indices = statement['accesses'][0][1]
            output_symbols = set().union(*(sp.sympify(x).free_symbols for x in output_indices))
            roles.append('output' if sp.Symbol(coordinate) in output_symbols else 'reduction')
        if roles and set(roles) == {'reduction'}:
            keep_whole.append(axis)
    profile_refs = {name: [] for name in arrays}
    for sid, statement in enumerate(statements, 1):
        bindings = {sp.Symbol(schedule[str(sid)][coordinate_depths[axis]]):
                    sp.Symbol(f'd{i}_b0_tile')
                    for i, axis in enumerate(band)
                    if not re.fullmatch(r'-?\d+', schedule[str(sid)][coordinate_depths[axis]])}
        for name, indices in statement['accesses']:
            profile_refs[name].append((indices, bindings))
    boxes, spans_report = {}, {}
    for name, accesses in profile_refs.items():
        if not accesses:
            continue
        spans, why = [], []
        for dimension, declared in enumerate(arrays[name]):
            signatures, offsets = [], []
            supported = True
            for ref, bindings in accesses:
                if ref[dimension] is None:
                    supported = False; break
                expr = sp.expand(sp.sympify(ref[dimension]))
                coefficients = {tile: sp.Integer(0) for tile in
                                (sp.Symbol(f'd{i}_b0_tile') for i in range(len(band)))}
                remainder = expr
                for var, tile in bindings.items():
                    coefficient = sp.diff(expr, var)
                    coefficients[tile] += coefficient
                    remainder = sp.expand(remainder-coefficient*var)
                coeff = tuple(coefficients.values())
                if not all(c.is_Integer for c in coeff) or remainder.free_symbols or not remainder.is_Integer:
                    supported = False; break
                signatures.append(tuple(int(c) for c in coeff)); offsets.append(int(remainder))
            if supported:
                # Sum projection-cardinality bounds for distinct affine maps.
                # This covers peeled constants plus variable regions without
                # charging the empty address gap between those regions.
                groups = {}
                for signature, offset in zip(signatures, offsets):
                    groups.setdefault(signature, []).append(offset)
                span = 0
                for signature, group_offsets in groups.items():
                    amount = 1 + max(group_offsets)-min(group_offsets)
                    amount += sum(abs(c)*(sp.Symbol(f'd{i}_b0_tile')-1)
                                  for i, c in enumerate(signature))
                    span += amount
                minimum = {sp.Symbol(f'd{i}_b0_tile'): extents[axis] if axis in keep_whole else 1
                           for i, axis in enumerate(band)}
                if span.subs(minimum) >= declared:
                    span = sp.Integer(declared)
                spans.append(span); why.append('sum of affine projection-cardinality bounds, grouped by band coefficients')
            else:
                spans.append(sp.Integer(declared)); why.append('full declared dimension: untiled/mixed/non-affine mapping')
        boxes[name] = sp.expand(element_bytes[name]*math.prod(spans))
        spans_report[name] = {'spans': [str(x) for x in spans], 'reasons': why}
    # Whole reduction coordinates have no solver decision. Substitute them
    # before upstream enumeration; retain them in the applied tile.sizes.
    tiling_band = list(band)
    fixed = {axis: extents[axis] for axis in keep_whole}
    active = [axis for axis in band if axis not in fixed]
    require(active, 'No free cache-tile coordinate remains')
    substitutions = {sp.Symbol(f'd{i}_b0_tile'): sp.Integer(fixed[axis])
                     for i, axis in enumerate(band) if axis in fixed}
    substitutions.update({sp.Symbol(f'd{i}_b0_tile'): sp.Symbol(f'd{active.index(axis)}_b0_tile')
                          for i, axis in enumerate(band) if axis in active})
    boxes = {name: sp.expand(expr.xreplace(substitutions)) for name, expr in boxes.items()}
    model = dict(version=3, function=function, adapter='retained_fusion_groups',
                 band=active, tiling_band=tiling_band, fixed_band_tiles=fixed,
                 extents=extents, keep_whole=[],
                 coordinate_depths=coordinate_depths, coordinate_ranges=coordinate_ranges,
                 schedule=schedule, array_shapes=arrays, array_element_bytes=element_bytes,
                 footprints={name: str(value) for name, value in boxes.items()},
                 footprint_expression=str(sp.expand(sum(boxes.values()))),
                 footprint_spans=spans_report,
                 capacity_model='Conservative union of accessed array byte boxes per outer tile; full dimensions for mixed/untiled/non-affine accesses. No cache residency or DRAM-traffic guarantee.',
                 cache_bytes=cache_bytes, reserve_fraction=reserve_fraction,
                 budget_bytes=math.floor(cache_bytes*(1-reserve_fraction)),
                 vector_axis='phase_specific_unchanged', vector_policy='none',
                 vlen=1024, lmul=1, vlmax=32,
                 objective='minimum_tile_count', candidate_family='upstream_divisors',
                 objective_caveat='Tile count of the conservative schedule-coordinate envelope, not measured cycles or exact executed tile count.',
                 untiled_extents={}, tiling_flags=FLAGS,
                 statement_count=len(statements), outer_band_depths=[d+1 for d in depths],
                 numerical_validation='pending', rvv_validated=False, board_run=False)
    model['reference'] = reference_optimum(model, max_combinations)
    return model


def scop_source(text, function):
    # Retain the actual scalar arithmetic and guards, outside-SCoP declarations.
    require('#pragma scop' not in text, 'Expected a retained scalar function, not another SCoP')
    pattern = r'(void\s+' + re.escape(function) + r'\s*\([^{}]*\)\s*\{)'
    match = re.search(pattern, text)
    require(match, 'Missing fusion function')
    head, body = text[:match.end()], text[match.end():text.rfind('}')]
    # Stock Pluto declares new t*/lbv/ubv locals in the same function scope.
    # Rename retained locals, keeping all loop orders and arithmetic intact.
    body = re.sub(r'\b(t\d+|lbv|ubv)\b',
                  lambda m: 's'+m[0][1:] if m[0].startswith('t') else {'lbv': 'l0', 'ubv': 'u0'}[m[0]], body)
    declarations = re.findall(r'(?m)^[ \t]*(?:register\s+)?int\s+[^;\n]+;[ \t]*$', body)
    body = re.sub(r'(?m)^[ \t]*(?:register\s+)?int\s+[^;\n]+;[ \t]*$', '', body)
    # Old pragmas describe the prior loops, not newly emitted RVV code.
    body = re.sub(r'(?m)^[ \t]*#pragma[^\n]*$', '', body)
    retained = head + '\n' + '\n'.join(declarations) + '\n#pragma scop\n' + body + '\n#pragma endscop\n}\n'
    return affine_parity_guards(retained, function)


def retain_schedule(source, log, function):
    """Encode exactly the retained identity order through upstream .precut.

    On this Pluto build --identity leaves all per-statement hyperplane types
    as H_LOOP. .precut reconstructs H_SCALAR vs H_LOOP from coefficients,
    which is required for phase barriers during real cache tiling.
    """
    _, _, statements, _ = inventory(source, function)
    schedule = schedules(log)
    require(len(statements) == len(schedule), 'Schedule/source statement mismatch')
    missing = {}
    for sid, row in enumerate(statements, 1):
        loops = [loop['variable'] for loop in row['loops']]
        missing[sid] = [name for name in loops if name not in schedule[str(sid)]]
        require(all(re.fullmatch(r'q\d+', name) for name in missing[sid]),
                'Identity schedule omitted a non-auxiliary iterator')
    extra = max(map(len, missing.values()), default=0)
    for sid in missing:
        # These coordinates are uniquely determined by the odd-position
        # equalities. Append them after the original statement order so the
        # full .precut matrix also covers the redundant extraction dimensions.
        schedule[str(sid)] += missing[sid] + ['0']*(extra-len(missing[sid]))
    lines = [str(len(statements)), '1']
    for sid, row in enumerate(statements, 1):
        loops = [loop['variable'] for loop in row['loops']]
        coordinates = schedule[str(sid)]
        lines.append(f'{len(coordinates)} {len(loops)+2}')
        for coordinate in coordinates:
            require(coordinate in loops or re.fullmatch(r'-?\d+', coordinate),
                    'Expected the exact identity permutation, without affine mixtures')
            coefficients = [int(coordinate == name) for name in loops]
            constant = int(coordinate) if re.fullmatch(r'-?\d+', coordinate) else 0
            lines.append(' '.join(map(str, [0, *coefficients, constant])))
        lines.extend(['1', '1'])
    return '\n'.join(lines)+'\n', schedule


def run(spec_path, directory, pluto, cache_bytes=2097152, reserve_fraction=0.0,
        timeout=90, solver_timeout=360, max_combinations=100000):
    spec_path = Path(spec_path).resolve()
    spec = json.loads(spec_path.read_text())
    source = Path(spec['source']).resolve()
    require(sha(source) == spec['source_sha256'], 'Fusion scalar source changed')
    require(cache_bytes > 0 and 0 <= reserve_fraction < 1, 'Invalid LLC budget')
    directory = Path(directory).resolve()
    directory.mkdir(parents=True, exist_ok=False)
    retained = scop_source(source.read_text(), spec['function'])
    extraction = directory/'identity_schedule'; extraction.mkdir()
    (extraction/'input.c').write_text(retained)
    identity_flags = [x for x in FLAGS if x not in ('--maxfuse', '--tile')]+['--identity', '--notile']
    invoke(pluto, extraction, 'out.c', timeout, identity_flags, stderr_filename='pluto.stderr.log')
    precut, original_schedule = retain_schedule(retained, (extraction/'pluto.log').read_text(), spec['function'])
    discovery = directory/'probe'; discovery.mkdir()
    (discovery/'input.c').write_text(retained)
    (discovery/'.precut').write_text(precut)
    # Full-envelope discovery only; the solver selects the actual cache sizes.
    (discovery/'tile.sizes').write_text('1048576\n'*32)
    invoke(pluto, discovery, 'out.c', timeout, FLAGS, stderr_filename='pluto.stderr.log')
    log = (discovery/'pluto.log').read_text()
    require(schedules(log) == original_schedule, 'Typed schedule changed the retained scalar order')
    model = model_for(retained, log, spec['function'], cache_bytes, reserve_fraction, max_combinations)
    model.update(fusion_spec=spec, inputs={'source': {'path': str(source), 'sha256': sha(source)}})
    model['schedule_preservation'] = 'Exact source identity schedule replayed through .precut to restore scalar/loop hyperplane types; no new affine scheduling choice'
    model['precut_sha256'] = sha(discovery/'.precut')
    model['adapter_source_hashes'] = {name: sha(Path(__file__).parent/name)
                                      for name in ['fusion.py', 'flow.py', 'probe.py', 'frontend.py', 'solve.py']}
    solver_dir = directory/'tilemind'; solver_dir.mkdir()
    (solver_dir/'model.json').write_text(json.dumps(model, indent=2)+'\n')
    (solver_dir/'normalized_input.c').write_text(retained)
    (solver_dir/'ilp_params.py').write_text('# Generated by our frontend; upstream TileMind is unchanged.\n'
        + '\n'.join(f'{k} = {v!r}' for k, v in parameters(model).items())+'\n')
    result = solve(solver_dir, solver_timeout)
    chosen = dict(zip(model['band'], result['tiles']))
    chosen.update(model['fixed_band_tiles'])
    applied_sizes = [chosen[axis] for axis in model['tiling_band']]
    final = directory/'pluto'; final.mkdir()
    (final/'input.c').write_text(retained)
    (final/'.precut').write_text(precut)
    (final/'tile.sizes').write_text('\n'.join(map(str, applied_sizes))+'\n')
    invoke(pluto, final, 'out.c', timeout, FLAGS, stderr_filename='pluto.stderr.log')
    final_log = (final/'pluto.log').read_text()
    require(schedules(final_log) == model['schedule'], 'Final tiling changed the retained point schedule')
    applied = dict(re.findall(r'^T\(S(\d+)\): \((.*)\)$', final_log.split('[Pluto] After tiling:', 1)[1], re.M))
    require(set(applied) == set(model['schedule']), 'Missing applied schedules')
    for sid, values in applied.items():
        coords = [x.strip() for x in values.split(',')]
        first = model['outer_band_depths'][0]-1
        count = len(model['outer_band_depths'])
        point = coords[:first] + coords[first+count:]
        point = [re.sub(r'(?:/1)+$', '', v) for v in point]
        require(point == model['schedule'][sid], 'Final point-loop order changed')
        for axis, tile in zip(model['tiling_band'], applied_sizes):
            coordinate = model['schedule'][sid][model['coordinate_depths'][axis]]
            if not re.fullmatch(r'-?\d+', coordinate):
                require(f'{coordinate}/{tile}' in coords, 'Requested tile missing from actual Pluto schedule')
    report = dict(result, source_sha256=sha(source), tiled_source=str(final/'out.c'),
                  output_sha256=sha(final/'out.c'), retained_point_schedule_verified=True,
                  layout=spec['layout'], group=spec['group'],
                  vector_axis_policy='No new vector-axis selection; preserve actual scalar point order',
                  numerical_validation='pending', tiled_c_generated=True,
                  rvv_validated=False, board_run=False)
    report.update(solver_band=result['band'], solver_tiles=result['tiles'],
                  band=model['tiling_band'], tiles=applied_sizes,
                  fixed_band_tiles=model['fixed_band_tiles'])
    (directory/'result.json').write_text(json.dumps(report, indent=2)+'\n')
    return report
