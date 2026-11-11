"""Keep the marked Pluto C and verify safe normalization of generated bounds."""
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from input_parser import analyze_upstream, normalize_source
from frontend import prepare
from kernel import read_kernel
from probe import probe


GENERATED = '''#define min(x,y) ((x)<(y)?(x):(y))
float A[4][8], B[4][8];
void k(void) {int t1,t2; register int lbv,ubv;
for(t1=0;t1<4;t1++) for(t2=0;t2<8;t2++) B[t1][t2]=0;
for(t1=0;t1<=3;t1++) {
lbv=0; ubv=7;
#pragma ivdep
#pragma vector always
for(t2=lbv;t2<=ubv;t2++) B[t1][t2]+=A[t1][t2];
}
}
int main(void) {
for(int i=0;i<4;i++) for(int j=0;j<8;j++) A[i][j]=(float)(i*8+j);
k();
for(int i=0;i<4;i++) for(int j=0;j<8;j++) if(B[i][j]!=(float)(i*8+j)) return 1;
return 0;
}'''

FUSED_NEST = '''float A[4][8], B[4][8], D[4][8];
void kernel(void) {int i,j;
#pragma scop
for(i=0;i<4;i++) for(j=0;j<8;j++) {
B[i][j]=A[i][j]+1;
D[i][j]=B[i][j]*2;
}
#pragma endscop
}
int main(void) {
for(int i=0;i<4;i++) for(int j=0;j<8;j++) A[i][j]=(float)(i*8+j);
kernel();
for(int i=0;i<4;i++) for(int j=0;j<8;j++) {
if(B[i][j]!=(float)(i*8+j+1)) return 1;
if(D[i][j]!=2.0f*(float)(i*8+j+1)) return 1;
}
return 0;
}'''


def numeric_check(directory, name, source):
    path = directory/(name+'.c'); binary = directory/name
    path.write_text(source)
    subprocess.run(['gcc', '-O1', '-Wno-unknown-pragmas', str(path), '-o', str(binary)],
                   capture_output=True, check=True, timeout=30)
    subprocess.run([str(binary)], check=True, timeout=5)


class ProbeTests(unittest.TestCase):
    def test_pluto_bound_temporaries_are_resolved_and_pragma_is_kept(self):
        normalized = normalize_source(GENERATED, pluto_output=True)
        kernel = read_kernel(normalized)
        self.assertEqual(kernel['ranges'], {'t1': [0, 3], 't2': [0, 7]})
        self.assertEqual(len(kernel['statements']), 1)  # initialization stays outside
        self.assertIn('#pragma vector always', normalized)
        self.assertIn('t2 = 0; t2 <= 7', normalized)
        self.assertNotIn('lbv =', normalized)
        report, _ = analyze_upstream(normalized, kernel)
        self.assertEqual(report['loop_sizes'], {'t1_b0': 4, 't2_b0': 8})

    def test_directly_marked_outer_loop_is_supported(self):
        source = '''float A[8], B[8]; void k(void) { int t1,lbv,ubv;
lbv=0; ubv=7;
#pragma vector always
for(t1=lbv;t1<=ubv;t1++) B[t1]=A[t1];
}'''
        normalized = normalize_source(source, pluto_output=True)
        self.assertEqual(read_kernel(normalized)['ranges'], {'t1': [0, 7]})

    def test_active_tiling_bounds_are_rejected(self):
        with self.assertRaisesRegex(ValueError, 'full-extent probe'):
            normalize_source(GENERATED.replace('ubv=7', 'ubv=2*t1+1'), pluto_output=True)

    def test_bound_temp_used_in_statement_is_not_silently_removed(self):
        with self.assertRaisesRegex(ValueError, 'outside supported'):
            normalize_source(GENERATED.replace('A[t1][t2];', 'A[t1][lbv];'), pluto_output=True)

    @unittest.skipUnless(shutil.which('gcc'), 'native compiler not available')
    def test_normalized_generated_c_preserves_initialization_and_result(self):
        with tempfile.TemporaryDirectory(prefix='tilemind_bound_numeric_') as tmp:
            numeric_check(Path(tmp), 'raw', GENERATED)
            numeric_check(Path(tmp), 'normalized', normalize_source(GENERATED, pluto_output=True))

    @unittest.skipUnless((Path.home()/'pluto/polycc').exists() and shutil.which('gcc'),
                         'stock Pluto or native compiler not available')
    def test_stock_full_extent_probe_is_retained_and_numerically_correct(self):
        with tempfile.TemporaryDirectory(prefix='tilemind_probe_test_') as tmp:
            root = Path(tmp); source = root/'original.c'; source.write_text(FUSED_NEST)
            result = probe(source, root/'probe')
            self.assertTrue(result['effectively_untiled'])
            self.assertFalse(result['automatic_fusion'])
            self.assertEqual(result['probe_tile_sizes'], [4, 8])
            self.assertEqual(result['original_axis_order'], [['i', 'j'], ['i', 'j']])
            retained = (root/'probe/normalized_input.c').read_text()
            band_probe = root/'probe/band_probe'
            model, _ = prepare(retained, (band_probe/'pluto.log').read_text(),
                               (band_probe/'out.c').read_text(), cache_bytes=192,
                               reserve_fraction=0, vlen=128)
            self.assertEqual(model['band'], result['tiling_band'])
            for name, text in [('original', FUSED_NEST),
                               ('raw', (root/'probe/scheduled.c').read_text()),
                               ('normalized', retained),
                               ('second_pluto', (band_probe/'out.c').read_text())]:
                numeric_check(root, name, text)


if __name__ == '__main__':
    unittest.main()
