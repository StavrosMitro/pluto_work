"""Policy checks use an exhaustive, independent small-space maximality oracle."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import itertools
import unittest
from blocking import enumerate_blocks,product,useful_lmul,usage


class BlockingTests(unittest.TestCase):
    def test_useful_grouping_stops_at_full_axis(self):
        self.assertEqual([m for m in (1,2,4,8) if useful_lmul(32,256,m)],[1,2,4])
        self.assertEqual([m for m in (1,2,4,8) if useful_lmul(3,8192,m)],[1])
        self.assertEqual([m for m in (1,2,4,8) if useful_lmul(1088,1024,m)],[1,2,4,8])

    def test_production_does_not_deduplicate_equal_pass_counts(self):
        rows=enumerate_blocks(dict(layout='nhwc',vector_kind='output'),dict(n=32,v=1),1)
        self.assertEqual([r['factors'] for r in rows],[dict(n=30,v=1)])
        self.assertEqual(rows[0]['passes']['n'],2)  # U16 also has 2 passes: execution-only filter.

    def test_maximality_matches_exhaustive_pairwise_oracle(self):
        dims=dict(n=3,h=3,v=4);case=dict(layout='nhwc',vector_kind='output')
        for m in (1,2,4,8):
            mode='db' if 3*m<=32 else 'ld';temps=2 if mode=='db' else 1
            feasible=[t for t in itertools.product(*(range(1,d+1) for d in dims.values())) if (product(t)+temps)*m<=32]
            maximal={t for t in feasible if not any(t!=other and all(x<=y for x,y in zip(t,other)) for other in feasible)}
            actual={tuple(r['factors'].values()) for r in enumerate_blocks(case,dims,m)}
            self.assertEqual(actual,maximal)
        rows=enumerate_blocks(case,dims,1)
        self.assertTrue(any(r['usage']['registers']<28 for r in rows))

    def test_slides_preferred_and_register_limited_fallback(self):
        case=dict(layout='flat',vector_kind='reduction');dims=dict(k=4,c=3,r=3,s=3,v=4)
        for m in (1,2,4):
            rows=enumerate_blocks(case,dims,m)
            self.assertTrue(rows)
            self.assertTrue(all(r['mode']=='sl' and r['factors']['s']>=2 for r in rows))
        rows=enumerate_blocks(case,dims,8)
        self.assertTrue(all(r['mode']=='ld' and r['usage']['registers']==32 for r in rows))

    def test_slide_runs_are_invariant_under_simd_strip_translation(self):
        from unroll_rvv import ir,ca,address_order,expanded
        def ref(offset,channel):
            return ir.Ref('I',(ca.ID('n'),ca.BinaryOp('+',ca.ID('c'),ca.Constant('int',str(channel))),
                          ca.BinaryOp('+',ca.ID('v_origin'),ca.Constant('int',str(offset)))))
        original=[ref(s,c) for c in range(2) for s in range(3)]
        order=sorted(range(6),key=lambda i:address_order(original[i]))
        translated=[ref(s+8,c) for c in range(2) for s in range(3)]
        self.assertEqual(order,sorted(range(6),key=lambda i:address_order(translated[i])))

    def test_output_m8_uses_in_place_slides_with_same_block_budget(self):
        case=dict(layout='flat',vector_kind='output')
        rows=enumerate_blocks(case,dict(n=2,k=3,v=4),8)
        self.assertTrue(rows)
        self.assertTrue(all(r['mode']=='sc' for r in rows))
        self.assertTrue(all(r['usage']['input_groups']==1 for r in rows))
        self.assertTrue(all(r['usage']['registers']<=32 for r in rows))
        self.assertIn(dict(n=1,k=1,v=3),[r['factors'] for r in rows])
        strip3=next(r for r in rows if r['factors']==dict(n=1,k=1,v=3))
        self.assertEqual(strip3['usage']['registers'],32)

    def test_mandatory_double_buffer_has_no_compact_fallback(self):
        for kind in ('output','reduction'):
            case=dict(layout='flat',vector_kind=kind)
            dims=dict(k=3,c=3,r=3,s=3,v=4) if kind=='reduction' else dict(n=3,k=3,v=4)
            for m in (1,2,4,8):
                rows=enumerate_blocks(case,dims,m,True)
                self.assertTrue(rows)
                self.assertTrue(all(r['mode']=='sp' and r['usage']['input_groups']==2 for r in rows))
                self.assertTrue(all(r['usage']['registers']<=32 for r in rows))
            if kind=='reduction':
                self.assertEqual(rows[0]['factors'],dict(k=1,c=1,r=1,s=1,v=1))
                self.assertEqual(rows[0]['usage']['registers'],32)

    def test_double_buffer_maximality_against_pairwise_oracle(self):
        case=dict(layout='flat',vector_kind='reduction');dims=dict(k=3,c=3,s=3,v=3)
        tuples=list(itertools.product(*(range(1,n+1) for n in dims.values())))
        for m in (1,2,4,8):
            valid=[t for t in tuples if (product(t)+t[0]+2)*m<=32]
            expected={t for t in valid if not any(t!=o and all(a<=b for a,b in zip(t,o)) for o in valid)}
            actual={tuple(r['factors'].values()) for r in enumerate_blocks(case,dims,m,True)}
            self.assertEqual(actual,expected)


if __name__=='__main__':unittest.main()
