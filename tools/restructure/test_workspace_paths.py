"""Checks for split collections and canonical references, with old aliases absent."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'lib'))
import workspace_paths as paths


class WorkspacePathsTests(unittest.TestCase):
    def test_real_source_location(self):
        p = ROOT / 'conv/minivggnet/_shared/dinput/prepare.py'
        real = ROOT / 'conv/patched_pluto_flow/minivggnet/_shared/dinput/prepare.py'
        self.assertEqual(paths.resource(p), real)
        self.assertTrue(real.is_file())
        self.assertIs(type(paths.resource(p)), type(Path()))

    def test_retained_manifest_reference(self):
        self.assertEqual(paths.resource(ROOT / 'conv/dinput/prepare.py'),
                         ROOT / 'conv/patched_pluto_flow/minivggnet/_shared/dinput/prepare.py')

    def test_shared_helper_is_resolved_without_a_link(self):
        self.assertEqual(paths.resource(ROOT / 'conv/minivggnet/_shared/input_stationary/ir.py'),
                         ROOT / 'lib/conv/ir.py')

    def test_archived_coroni_checkout_prefix(self):
        archived = Path('/home/remote/build/project/conv/dinput/prepare.py')
        self.assertEqual(paths.resource(archived),
                         ROOT / 'conv/patched_pluto_flow/minivggnet/_shared/dinput/prepare.py')

    def test_collection_case(self):
        requested = ROOT / 'conv/minivggnet/_shared/dinput/scalar/nchw_conv1_2_n32/input.c'
        expected = ROOT / 'conv/patched_pluto_flow/minivggnet/conv1_2/dInput/NCHW/scalar/input.c'
        self.assertEqual(paths.resource(requested), expected)
        self.assertTrue(expected.is_file())

    def test_binary_root_is_separate(self):
        self.assertEqual(paths.resource(ROOT / 'tools/fpga/bin'), ROOT / 'artifacts/conv/fpga/bin')

    def test_new_cross_root_metadata_is_readable(self):
        source = ROOT / 'tools/conv/batch_tiling.py'
        scope = ROOT / 'conv/minivggnet/_shared'
        ref = paths.relative(source, scope)
        self.assertEqual(paths.resource(scope / ref), source)

    def test_external_paths_and_numbers_are_unchanged(self):
        self.assertEqual(paths.resource(Path('/tmp/unrelated-input.c')), Path('/tmp/unrelated-input.c'))
        self.assertEqual(paths.resource(1.25), 1.25)

    def test_command_resolution_preserves_output(self):
        out = paths.subprocess.check_output([sys.executable, '-c', 'print("ok")'], text=True)
        self.assertEqual(out, 'ok\n')

    def test_collections_can_be_enumerated(self):
        base = ROOT / 'conv/pluto_unroll_flow/minivggnet'
        groups = [p for p in base.glob('conv*/fwd/NCHWc/history/register_blocked/B*') if p.is_dir()]
        self.assertEqual(len(groups), 7)
        self.assertTrue(all('history/register_blocked/B' in str(p) for p in groups))

    def test_old_directories_are_absent(self):
        for name in ['.compat','conv/dinput','conv/dweights','conv/fpga','tss','measurements']:
            self.assertFalse((ROOT / name).exists(), name)


if __name__ == '__main__':
    unittest.main()
