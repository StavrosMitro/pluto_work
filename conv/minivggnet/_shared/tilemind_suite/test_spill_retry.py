"""Checks that prologue saves do not trigger unroll retries."""
import unittest
from spill_retry import scan,reduce_largest,measurement_queue


class SpillTests(unittest.TestCase):
    def test_only_repeated_scalar_spills_trigger_retry(self):
        result=scan('''kernel:
 sd ra, 8(sp) # 8-byte Folded Spill
.LBB0_1: # =>This Inner Loop Header: Depth=2
 ld a1, 24(sp) # 8-byte Folded Reload
 flw fa0, 40(sp) # 4-byte Folded Reload
 vfmacc.vf v0, fa0, v1
 vs1r.v v2, (sp) # 16-byte Folded Spill
# %bb.2:
 ld ra, 8(sp) # 8-byte Folded Reload
''')
        self.assertEqual(result['scalar_spill_sites'],4)
        self.assertEqual(result['loop_scalar_spill_sites'],2)
        self.assertEqual(result['inner_mac_scalar_spill_sites'],2)
        self.assertEqual(result['fp_spill_sites'],1)

    def test_parent_comment_is_not_current_depth(self):
        result=scan('''.LBB0_4: # Parent Loop BB0_1 Depth=1
# => This Loop Header: Depth=3
 ld a1, 0(sp) # 8-byte Folded Reload
# %bb.5: # in Loop: Header=BB0_4 Depth=3
 sd a1, 8(sp) # 8-byte Folded Spill
''')
        self.assertEqual([b['depth'] for b in result['affected_blocks']],[3,3])

    def test_absent_loop_annotations_are_unknown(self):
        self.assertFalse(scan('ld a0, 0(sp) # 8-byte Folded Reload')['loop_annotations_present'])

    def test_decrement_largest_and_keep_stable_ties(self):
        factors=dict(n=2,h=7,w=7,v=3)
        self.assertEqual(reduce_largest(factors),('h',dict(n=2,h=6,w=7,v=3)))
        self.assertEqual(factors['h'],7)
        self.assertEqual(reduce_largest(dict(n=1,v=4)),('v',dict(n=1,v=3)))
        self.assertIsNone(reduce_largest(dict(n=1,v=1)))

    def test_fpga_queue_preserves_original_with_spills(self):
        result=dict(case='test',variant='large',needs_remeasure=True,vlen=512,lmul=1,
                    tiles=[8],source='/tmp/large/rvv.c',rvv_sha256='original',baseline_factors=dict(n=3),
                    retry=dict(directory='/tmp/small',factors=dict(n=2),rvv_sha256='retry'))
        queue=measurement_queue([result])
        self.assertEqual([r['role'] for r in queue],['original','reduced'])
        self.assertEqual(queue[0]['comparison_group'],queue[1]['comparison_group'])
        self.assertTrue(all(r['selection_criterion']=='measured_fpga_total_cycles' for r in queue))


if __name__=='__main__':unittest.main()
