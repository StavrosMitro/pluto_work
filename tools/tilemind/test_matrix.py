"""Focused checks of active-length pruning and retile selection."""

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

import unittest
from fractions import Fraction

from matrix import select, vector_stats


class MatrixTests(unittest.TestCase):
    def test_fixed_128_tile_does_not_benefit_from_m8_at_vlen1024(self):
        model = dict(vector_axis='p', band=['p'], extents={'p': 512})
        candidates = [dict(tiles=[128], footprint_bytes=512, tile_count=4)]
        rows = select(model, candidates, vlens=(1024,))
        self.assertEqual([row['average_active_elements'] for row in rows], [32, 64, 128, 128])
        self.assertEqual(rows[-1]['status'], 'skipped')
        self.assertEqual(rows[-1]['dominated_by_lmul'], 4)
        self.assertEqual(rows[-1]['group_capacity_utilization'], 0.5)
        # Tail-aware average, rather than min(tile,VLMAX).
        self.assertEqual(vector_stats(model, dict(tiles=[100]), 1024, 2)[-1], Fraction(50))

    def test_retile_before_pruning_recovers_m8_and_stops_at_extent(self):
        model = dict(vector_axis='p', band=['i', 'j', 'p'], extents={'i': 32, 'j': 4096, 'p': 512})
        candidates = [dict(tiles=[32, 2048, 128], footprint_bytes=1327104, tile_count=8),
                      dict(tiles=[32, 512, 512], footprint_bytes=1179648, tile_count=8)]
        rows = select(model, candidates)
        self.assertEqual(sum(row['status'] == 'selected' for row in rows), 21)
        self.assertTrue(all(row['vector_tile'] == 512 for row in rows))
        m8 = next(row for row in rows if row['vlen'] == 1024 and row['lmul'] == 8)
        self.assertEqual((m8['status'], m8['average_active_elements']), ('selected', 256))
        self.assertEqual([(row['vlen'], row['lmul']) for row in rows if row['status'] == 'skipped'],
                         [(4096, 8), (8192, 4), (8192, 8)])

    def test_four_bitstream_fc_selection_keeps_full_vector_tile(self):
        model = dict(vector_axis='p', band=['i', 'j', 'p'], extents={'i': 32, 'j': 4096, 'p': 512})
        candidates = [dict(tiles=[32, 2048, 128], footprint_bytes=1327104, tile_count=8),
                      dict(tiles=[32, 512, 512], footprint_bytes=1179648, tile_count=8)]
        rows = select(model, candidates, vlens=(512, 1024, 2048, 4096))
        self.assertEqual(len(rows), 16)
        self.assertEqual(sum(r['status'] == 'selected' for r in rows), 15)
        self.assertTrue(all(r['vector_tile'] == 512 for r in rows))
        self.assertEqual([(r['vlen'], r['lmul']) for r in rows if r['status'] == 'skipped'], [(4096, 8)])


if __name__ == '__main__':
    unittest.main()
