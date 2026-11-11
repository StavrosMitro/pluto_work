"""Our VLEN/LMUL selection policy over upstream TileMind candidate domains."""
import json
import math
import shutil
from fractions import Fraction

from frontend import HERE, sha
from kernel import require

VLENS = (256, 512, 1024, 2048, 4096, 8192)
LMULS = (1, 2, 4, 8)


def vector_stats(model, candidate, vlen, lmul):
    axis = model['vector_axis']
    width = (candidate['tiles'][model['band'].index(axis)] if axis in model['band']
             else model['extents'][axis])
    vlmax = vlen*lmul//32
    strips = math.ceil(width/vlmax)
    return width, vlmax, strips, Fraction(width, strips)


def select(model, candidates, vlens=VLENS, lmuls=LMULS):
    """Prefer active vector length, then tile count, then a longer vector tile."""
    decisions = []
    for vlen in vlens:
        kept = []
        for lmul in lmuls:
            def rank(candidate):
                width, _, _, active = vector_stats(model, candidate, vlen, lmul)
                return -active, candidate['tile_count'], -width, tuple(-t for t in candidate['tiles'])
            candidate = min(candidates, key=rank)
            width, vlmax, strips, active = vector_stats(model, candidate, vlen, lmul)
            lower = max(kept, key=lambda row: Fraction(row['average_active_elements_exact'])) if kept else None
            skip = lower is not None and active <= Fraction(lower['average_active_elements_exact'])
            row = dict(vlen=vlen, lmul=lmul, vlmax=vlmax, vector_tile=width,
                       tiles=candidate['tiles'], tile_count=candidate['tile_count'],
                       footprint_bytes=candidate['footprint_bytes'], strips_per_vector_tile=strips,
                       average_active_elements=float(active), average_active_elements_exact=str(active),
                       group_capacity_utilization=float(active/vlmax),
                       status='skipped' if skip else 'selected')
            if skip:
                row.update(reason='No increase in average active vector length over a smaller LMUL',
                           dominated_by_lmul=lower['lmul'])
            else:
                kept.append(row)
            decisions.append(row)
    return decisions


def generate(root, model, pluto, timeout, tile):
    require(model['vector_policy'] == 'none', 'Matrix selection needs an unfiltered vector candidate pool')
    pool = json.loads((root/'tilemind/candidates.json').read_text())
    decisions = select(model, pool['candidates'])
    (root/'scalar').mkdir(); (root/'variants').mkdir()
    canonical = {}
    for row in decisions:
        if row['status'] == 'skipped':
            continue
        key = tuple(row['tiles'])
        if key not in canonical:
            directory = root/'scalar'/('tiles_'+'_'.join(map(str, key)))
            report = tile(directory, model, row, pluto, timeout)
            (directory/'result.json').write_text(json.dumps(report, indent=2)+'\n')
            canonical[key] = directory
        directory = root/'variants'/f'v{row["vlen"]}_m{row["lmul"]}'
        directory.mkdir()
        for name in ('out.c', 'tile.sizes'):
            shutil.copyfile(canonical[key]/name, directory/name)
        row.update(scalar_source=str(directory/'out.c'),
                   canonical_source=str(canonical[key]/'out.c'),
                   scalar_sha256=sha(directory/'out.c'),
                   rvv_validated=False, board_run=False)
        (directory/'variant.json').write_text(json.dumps(row, indent=2)+'\n')
    selected = sum(row['status'] == 'selected' for row in decisions)
    return dict(mode='vlen_lmul_matrix', band=model['band'],
                band_original_axes=model['band_original_axes'], vector_axis=model['vector_axis'],
                untiled_extents=model['untiled_extents'], budget_bytes=model['budget_bytes'],
                vlens=list(VLENS), lmuls=list(LMULS), feasible_candidates=len(pool['candidates']),
                candidate_origin=pool['origin'], candidates_sha256=sha(root/'tilemind/candidates.json'),
                selection_policy=['maximum_average_active_vector_length', 'minimum_tile_count',
                                  'maximum_vector_tile', 'lexicographically_largest_tiles'],
                pruning_policy='No active-length increase relative to a selected smaller LMUL at the same VLEN',
                selected=selected, skipped=len(decisions)-selected,
                unique_scalar_sources=len(canonical), variants=decisions,
                validation='PASS', tiled_c_generated=True, rvv_validated=False, board_run=False,
                flow_sha256=sha(HERE/'flow.py'), matrix_sha256=sha(HERE/'matrix.py'))
