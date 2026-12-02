"""Regression checks for marker provenance and sample-preserving composition."""
from pathlib import Path
import tempfile
import unittest
import workflow as w

backend = w.legacy.oldrun.load_module('reordered_operator_backend', w.HERE / 'vectorize.py')


class WorkflowTests(unittest.TestCase):
    def test_unmarked_loop_stays_scalar_and_real_marker_survives(self):
        tree = w.parse_tree('''float A[16],B[16],C[16];void kernel(void){int i,j;
for(j=0;j<16;j++)C[j]=3.0f;
#pragma vector always
for(i=0;i<16;i++)B[i]=A[i]+1.0f;
}''')
        lower = backend.Lower(tree)
        code, _ = lower.generate()
        self.assertEqual(len(lower.marked), 1)
        self.assertEqual(lower.unmarked_scalar_loops, ['j'])
        self.assertIn('C[j] = 3.0f', code)
        self.assertIn('vle32.v', code)
        self.assertEqual(len(lower.rows), 1)

    def test_softmax_composition_preserves_one_sample_loop_and_labels_reduction(self):
        row = dict(family='softmax', arrays={'E': ('float',[32,100]), 'total': ('float',[32])})
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'sum/tiling/pluto/out.c';path.parent.mkdir(parents=True)
            path.write_text('''float E[32][100],total[32];void kernel(void){int n,i;
for(n=0;n<32;n++)total[n]=0.0f;
for(n=0;n<32;n++)for(i=0;i<100;i++)total[n]+=E[n][i];
}''')
            code = w.compose(row, [path])
        self.assertEqual(code.count('operator_batch++'), 1)
        self.assertEqual(code.count('#pragma tilemind reduction'), 1)
        self.assertNotIn('#pragma vector always', code)
        self.assertIn('E[operator_batch][i]', code)
        self.assertIn('total[operator_batch] = 0.0f', code)

    def test_parser_keeps_vector_marker_but_drops_scop_for_composition(self):
        tree = w.parse_tree('''#include <math.h>
float A[16];void kernel(void){int i;
#pragma scop
#pragma vector always
for(i=0;i<16;i++)A[i]=1.0f;
#pragma endscop
}''')
        code = w.legacy.oldrun.GEN.visit(tree)
        self.assertIn('#pragma vector always', code)
        self.assertNotIn('#pragma scop', code)


if __name__ == '__main__': unittest.main()
