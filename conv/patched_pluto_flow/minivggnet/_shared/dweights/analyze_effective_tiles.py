#!/usr/bin/env python3
"""Report finite-domain tile splits; do not confuse model sizes with blocking.

Read-only analysis of generated kernels/metadata. No generation or numerical
tests. Counts on original axes are per-axis, not total tile tasks, particularly
when transformed-coordinate bounds couple multiple axes.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')


def main():
    manifest = json.loads((_ws.resource(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights/dataflows/summary.json')).read_text())
    rows = []
    for case in manifest['results']:
        shape = case['shape']
        extents = dict(k=shape['K'], c=shape['C'], r=3, s=3, n=shape['N'],
                       h=shape['P'], w=shape['Q'], t=shape['P']*(shape['Q']+2))
        axes = []
        transformed = []
        for band in case['automatic_tile_bands']:
            for tile in band['tiles']:
                if tile['scalar_coordinate']:
                    continue
                coordinate = tile['schedule_coordinate']
                if coordinate not in extents:
                    transformed.append(dict(coordinate=coordinate, size=tile['size']))
                    continue
                extent = extents[coordinate]
                size = tile['size']
                axes.append(dict(axis=coordinate, extent=extent, selected_size=size,
                                 blocks=(extent+size-1)//size))
        split_axes = {a['axis']: a['blocks'] for a in axes if a['blocks'] > 1}
        # All unknown coordinates here are already observed nontrivial batch/row
        # skew tiles. Record them separately; never multiply their counts as if
        # they were independent rectangular axes.
        row = dict(name=case['name'], layout=case['layout'], layer=case['layer'],
                   batch=shape['N'], original_axes=axes, original_axis_splits=split_axes,
                   transformed_tiles=transformed,
                   no_effective_split=not split_axes and not transformed,
                   spatial_axis='t' if case['layout'] == 'flat' else 'w',
                   spatial_axis_directly_tiled=any(a['axis'] == ('t' if case['layout'] == 'flat' else 'w') for a in axes))
        rows.append(row)
    unsplit = [r['name'] for r in rows if r['no_effective_split']]
    result = dict(configurations=len(rows), no_effective_split=unsplit,
                  method='Original-axis finite extents vs selected sizes; transformed axes recorded separately.',
                  new_kernel_runs=False, results=rows)
    (_ws.resource(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights/dataflows/effective_tiles.json')).write_text(json.dumps(result, indent=2)+'\n')
    lines = ['# Effective blocking in selected dW scalar schedules', '',
             f'{len(unsplit)}/{len(rows)} cases have no effective split after clipping to finite domains.', '',
             '| Case | Original-axis splits (blocks per axis) | Additional transformed tiles |',
             '|---|---|---|']
    for row in rows:
        splits = ', '.join(f'{k}: {v}' for k, v in row['original_axis_splits'].items()) or 'none'
        transformed = ', '.join(f"{t['coordinate']}={t['size']}" for t in row['transformed_tiles']) or 'none'
        lines.append(f"| {row['name']} | {splits} | {transformed} |")
    lines += ['', 'The three Flat conv1_2 cases select k32,c47,r47,s47,n94 against '
              'K32,C32,R3,S3,N<=64. Every selected coordinate has one tile, which '
              'code generation simplifies away. t is outside the selected tile band. '
              'These cases are scalar reduction bases with no effective cache blocking.', '',
              'Counts are per original axis, not total tasks. Skewed coordinates couple '
              'bounds and are recorded separately. Automatic tiling does not guarantee '
              'a nontrivial split or measured cache residency. This report ran no kernels.', '']
    (_ws.resource(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights/dataflows/EFFECTIVE_TILING.md')).write_text('\n'.join(lines))
    print(json.dumps(dict(configurations=len(rows), no_effective_split=unsplit), indent=2))


if __name__ == '__main__':
    main()
