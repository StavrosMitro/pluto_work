#!/usr/bin/env python3
"""Pluto band discovery -> unchanged TileMind -> stock Pluto tiled C."""
import argparse
import json
import re
import subprocess
from pathlib import Path

from frontend import HERE, prepare_probe, read_schedule, sha, write_run
from kernel import read_kernel, require
from probe import invoke, probe
from solve import solve
from matrix import generate


def tile(directory, model, result, pluto, timeout):
    """Use the discovery input/flags unchanged; check the applied tile coordinates."""
    directory.mkdir()
    source = Path(model['inputs']['source']['path'])
    require(sha(source) == model['inputs']['source']['sha256'], 'Retained C changed after modelling')
    (directory/'input.c').write_text(source.read_text())
    (directory/'tile.sizes').write_text('\n'.join(map(str, result['tiles']))+'\n')
    invoke(pluto, directory, 'out.c', timeout, model['tiling_flags'])
    log, output = (directory/'pluto.log').read_text(), (directory/'out.c').read_text()
    band, vector, schedule = read_schedule(log, output, read_kernel(source.read_text(), model['function']),
                                           model.get('explicit_reduction_axis'))
    require(band == model['band'] and schedule == model['schedule'], 'Final Pluto pass changed input schedule/band')
    require(vector == model['vector_axis'], 'Final Pluto pass changed the vector axis')
    require('[Pluto] After tiling:' in log, 'Missing applied tile schedule')
    section = log.split('[Pluto] After tiling:', 1)[1]
    applied = dict(re.findall(r'^T\(S(\d+)\): \((.*)\)$', section, re.M))
    require(set(applied) == set(schedule), 'Missing/duplicate final statement schedules')
    expected = [f'{v}/{t}' for v, t in zip(band, result['tiles'])]
    for sid, text in applied.items():
        coordinates = [v.strip() for v in text.split(',')]
        tiled = [v for v in coordinates if re.fullmatch(r'[A-Za-z_]\w*/\d+', v)]
        require(tiled == expected, 'Pluto did not apply the requested band tile sizes')
        point = [v.removesuffix('//1') for v in coordinates if v not in tiled]
        require(point == schedule[sid], 'Final Pluto pass changed point-loop order')
    return dict(band=band, tiles=result['tiles'], vector_axis=vector,
                applied_tile_coordinates=expected, input_sha256=sha(directory/'input.c'),
                output_sha256=sha(directory/'out.c'), flags=model['tiling_flags'],
                validation='PASS', tiled_c_generated=True, rvv_validated=False, board_run=False)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    source = p.add_mutually_exclusive_group(required=True)
    source.add_argument('--input', type=Path, help='Create a fresh full-extent Pluto probe')
    source.add_argument('--probe-dir', type=Path, help='Reuse a retained probe and its band_probe log')
    p.add_argument('--out-dir', type=Path, required=True, help='New directory for this flow')
    p.add_argument('--function', help='Function for a fresh --input probe')
    p.add_argument('--pluto', type=Path, default=Path.home()/'pluto/polycc')
    p.add_argument('--cache-bytes', type=int, default=2097152)
    p.add_argument('--reserve-fraction', type=float, default=0.0)
    p.add_argument('--vlen', type=int, help='Single-case VLEN; default 1024')
    p.add_argument('--lmul', type=int, choices=(1, 2, 4, 8), help='Single-case LMUL; default 1')
    p.add_argument('--vector-policy', choices=('none', 'minimum', 'multiple'))
    p.add_argument('--matrix', action='store_true', help='Select/prune VLEN 256..8192 × LMUL 1,2,4,8')
    p.add_argument('--reduction-axis', help='Explicit source axis for custom RVV reduction, not a Pluto vector pragma')
    p.add_argument('--keep-whole', nargs='*', default=[])
    p.add_argument('--max-combinations', type=int, default=100000)
    p.add_argument('--timeout', type=int, default=90, help='Timeout per Pluto invocation')
    p.add_argument('--solver-timeout', type=int, default=360)
    args = p.parse_args()
    try:
        require(not (args.probe_dir and args.function), '--function only applies to --input')
        require(not (args.matrix and (args.vlen is not None or args.lmul is not None)),
                '--matrix supplies all six VLENs and all four LMULs; omit --vlen/--lmul')
        policy = args.vector_policy or ('none' if args.matrix else 'minimum')
        require(not args.matrix or policy == 'none', '--matrix requires --vector-policy none')
        root = args.out_dir.resolve(); root.mkdir(parents=True, exist_ok=False)
        pluto = args.pluto.resolve()
        directory = args.probe_dir
        if directory is None:
            directory = root/'probe'
            probe(args.input, directory, args.function, pluto, args.timeout, args.reduction_axis)
        else:
            require(args.reduction_axis is None, 'Reused probes already record their reduction axis')
        model, params, artifacts = prepare_probe(directory, cache_bytes=args.cache_bytes,
            reserve_fraction=args.reserve_fraction,
            vlen=1024 if args.vlen is None else args.vlen,
            lmul=1 if args.lmul is None else args.lmul,
            vector_policy=policy, keep_whole=args.keep_whole,
            max_combinations=args.max_combinations)
        discovery = json.loads((Path(directory)/'band_probe/command.json').read_text())
        require(Path(discovery[0]).resolve() == pluto, 'Use the same Pluto as the band probe')
        write_run(root/'tilemind', model, params, artifacts)
        result = solve(root/'tilemind', args.solver_timeout, export_candidates=args.matrix)
        if args.matrix:
            report = generate(root, model, pluto, args.timeout, tile)
        else:
            report = tile(root/'pluto', model, result, pluto, args.timeout)
            report.update(band_original_axes=model['band_original_axes'],
                          untiled_extents=model['untiled_extents'],
                          footprint_bytes=result['footprint_bytes'], budget_bytes=result['budget_bytes'],
                          flow_sha256=sha(HERE/'flow.py'))
        report['probe'] = str(Path(directory).resolve())
        (root/'result.json').write_text(json.dumps(report, indent=2)+'\n')
        print(json.dumps({key: value for key, value in report.items() if key != 'variants'}))
    except (ValueError, OSError, subprocess.TimeoutExpired) as exc:
        p.exit(2, f'flow: {exc}\n')


if __name__ == '__main__':
    main()
