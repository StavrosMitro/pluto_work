"""Numerical boundary tests for FC row/strip blocking and partial sums."""
from pathlib import Path
import subprocess
import tempfile
import unittest

from unroll import FlowGen, Unsupported, maximal_blocks


def tree(output='c', operand='b', scalar='a', width=12):
    statement = (output, 't4', 't6', operand, 't5', 't6', scalar, 't4', 't5')
    vector = ('vec', 't6', '0', str(width - 1), statement)
    reduction = ('for', 't5', '6*t2', '6*t2+5', [vector])
    row = ('for', 't4', '0', '4', [reduction])
    return [('for', 't2', '0', '1', [row])]


class FlowUnrollTests(unittest.TestCase):
    def test_maximal_budget_includes_strip_blocks(self):
        self.assertEqual(maximal_blocks(32, 4, 8), [(1, 2), (2, 1)])
        for row, strip in maximal_blocks(32, 8, 1):
            self.assertLessEqual(row * strip + 2, 32)
            self.assertTrue(row == 32 or (row + 1) * strip + 2 > 32)
            self.assertTrue(strip == 8 or row * (strip + 1) + 2 > 32)

    def test_single_strip_source_is_vlen_agnostic(self):
        a = FlowGen(tree(), 'bias', 1, 3, 1, 64)
        b = FlowGen(tree(), 'bias', 1, 3, 1, 128)
        self.assertEqual(a.source('check_kernel', 'int t2,t4,t5,t6;'), b.source('check_kernel', 'int t2,t4,t5,t6;'))

    def test_element_tail_has_one_final_setup(self):
        source = FlowGen(tree(), 'bias', 1, 3, 1, 256).source('check_kernel', 'int t2,t4,t5,t6;')
        self.assertEqual(source.count('vsetvli'), 2)
        self.assertIn('if(element_tail)', source)
        self.assertIn('full_width', source)

    def test_partial_width_single_strip_is_agnostic(self):
        sources = [FlowGen(tree(width=100), 'bias', 1, 3, 1, vlen).source('check_kernel', 'int t2,t4,t5,t6;')
                   for vlen in (512, 1024, 2048, 4096)]
        self.assertTrue(all(source == sources[0] for source in sources))

    def numerical(self, init, width=12, vlen=128, strips=2):
        # Five rows blocked by3; three full strips blocked by2; two reduction tiles.
        gen = FlowGen(tree(width=width), init, 1, 3, strips, vlen, host=True)
        with tempfile.TemporaryDirectory(prefix='fc1_unroll_boundary_') as tmp:
            root = Path(tmp); (root / 'variant').mkdir()
            (root / 'arrays.h').write_text('extern float a[5][12],b[12][%d],c[5][%d],bias[%d];\n' % (width, width, width))
            (root / 'variant/host.c').write_text(gen.source('check_kernel', 'int t2,t4,t5,t6;'))
            seed = 'bias[p]' if init == 'bias' else '0'
            main = '''float a[5][12],b[12][WIDTH],c[5][WIDTH],bias[WIDTH];
void check_kernel(void);
int main(void){
 for(int i=0;i<5;i++)for(int j=0;j<12;j++)a[i][j]=(i*7+j*3)%11-5;
 for(int j=0;j<12;j++)for(int p=0;p<WIDTH;p++)b[j][p]=(j*5+p*3)%13-6;
 for(int p=0;p<WIDTH;p++)bias[p]=p%3-1;
 for(int i=0;i<5;i++)for(int p=0;p<WIDTH;p++)c[i][p]=-99999;
 check_kernel();
 for(int i=0;i<5;i++)for(int p=0;p<WIDTH;p++){
   double ref=SEED;for(int j=0;j<12;j++)ref+=(double)a[i][j]*b[j][p];
   if(c[i][p]!=ref)return 1;
 }return 0;}
'''.replace('SEED', seed).replace('WIDTH', str(width))
            (root / 'main.c').write_text(main)
            subprocess.run(['gcc', '-O2', '-fno-fast-math', '-ffp-contract=off', '-DFC_VLEN=%d' % vlen,
                            str(root / 'main.c'), str(root / 'variant/host.c'), '-o', str(root / 'check')], check=True)
            subprocess.run([str(root / 'check')], check=True)

    def test_bias_row_strip_tails_and_partial_reduction(self):
        self.numerical('bias')

    def test_zero_row_strip_tails_and_partial_reduction(self):
        self.numerical('zero')

    def test_bias_all_cleanup_types_with_partial_element_strip(self):
        self.numerical('bias', width=100, vlen=512, strips=4)

    def test_zero_all_cleanup_types_with_partial_element_strip(self):
        self.numerical('zero', width=100, vlen=512, strips=4)

    def test_single_strip_partial_and_whole_vector(self):
        self.numerical('bias', width=100, vlen=2048, strips=1)
        self.numerical('zero', width=100, vlen=4096, strips=1)


if __name__ == '__main__':
    unittest.main()
