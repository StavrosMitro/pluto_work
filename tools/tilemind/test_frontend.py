"""Regression checks for model soundness and the unmodified solver boundary."""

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

import itertools
import json
import shutil
from workspace_paths import subprocess
import tempfile
import unittest
from pathlib import Path

import sympy as sp

from frontend import parameters, prepare, read_schedule
from kernel import byte_boxes, read_kernel
from input_parser import analyze_upstream, normalize_source
from solve import solve


FUSED = '''float A[12][16], B[12][16], D[12][16];
void kernel(void) { int i,j;
#pragma scop
for(i=0;i<12;i++) for(j=0;j<16;j++) B[i][j]=A[i][j]+1;
for(i=0;i<12;i++) for(j=0;j<16;j++) D[i][j]=B[i][j]*2;
#pragma endscop
}'''
# The essential records from the stock-Pluto maxfuse example, not a fake solver.
LOG = '''T(S1): (i, j, 0)
T(S2): (i, j, 1)
[pluto_tile] Outermost tilable bands
(t1, t2, ) with stmts {S1, S2, }
[pluto_tile] Innermost tilable bands
T(S1): (i/3, j/4, i, j, 0)
T(S2): (i/3, j/4, i, j, 1)
'''
OUTPUT = '#pragma vector always\nfor (t4=lbv;t4<=ubv;t4++) {}'
EXPRESSION_BOUND = '''float A[32*(32+2)], B[32*(32+2)];
void k(void) {int t;
#pragma scop
for(t=0;t<(32*(32+2));t++) B[t]=2*A[t]+1;
#pragma endscop
}
int main(void) {
for(int t=0;t<1088;t++) A[t]=(float)t;
k();
for(int t=0;t<1088;t++) if(B[t]!=(float)(2*t+1)) return 1;
return 0;
}'''


class FrontendTests(unittest.TestCase):
    def test_fixed_array_parameters_and_integer_argmax_footprint(self):
        source = '''void pool(const float input[restrict 8], float output[restrict 4],
int indices[restrict 4]) {
#pragma scop
for(int x=0;x<4;x++) {
output[x]=input[2*x+1]>input[2*x]?input[2*x+1]:input[2*x];
indices[x]=input[2*x+1]>input[2*x]?1:0;
}
#pragma endscop
}'''
        kernel = read_kernel(source)
        self.assertEqual(kernel['arrays'], dict(input=[8], output=[4], indices=[4]))
        boxes = byte_boxes(kernel, ['x'])
        self.assertEqual(sum(boxes.values()), 16*sp.Symbol('d0_b0_tile'))
        normalized = normalize_source(source)
        self.assertEqual(read_kernel(normalized), kernel)
        upstream, _ = analyze_upstream(normalized, kernel)
        self.assertEqual(upstream['arrays'], ['indices', 'input', 'output'])
        for declaration in ('short indices', 'double indices', 'int *indices'):
            with self.assertRaises(ValueError):
                read_kernel(source.replace('int indices[restrict 4]',
                    declaration if '*' in declaration else declaration+'[restrict 4]'))

    def test_single_loop_pluto_zero_band_diagnostic(self):
        source='''float A[100];void kernel(void){int i;
#pragma scop
for(i=0;i<100;i++)A[i]=A[i]/100;
#pragma endscop
}'''
        log='''T(S1): (i)
[pluto_tile] Outermost tilable bands
0 bands
[pluto_tile] Innermost tilable bands
0 bands
[Pluto] After tiling:
T(S1): (i/100,i)
'''
        self.assertEqual(read_schedule(log,'#pragma vector always\nfor(t2=0;t2<100;t2++){}',read_kernel(source))[:2],(['i'],'i'))

    def test_pure_expf_keeps_access_geometry_and_rejects_other_calls(self):
        source = '''float A[4][8], B[4][8], M[4];void kernel(void){
#pragma scop
for(int n=0;n<4;n++)for(int i=0;i<8;i++)B[n][i]=expf(A[n][i]-M[n]);
#pragma endscop
}'''
        actual = read_kernel(source)
        plain = read_kernel(source.replace('expf(A[n][i]-M[n])', '(A[n][i]-M[n])'))
        self.assertEqual(actual, plain)
        self.assertEqual(read_kernel(source.replace('expf(', 'exp(')), plain)
        for expression in ['unknown(A[n][i])', 'expf(A[n][i],M[n])', 'expf()']:
            with self.assertRaisesRegex(ValueError, 'pure unary exp'):
                read_kernel(source.replace('expf(A[n][i]-M[n])', expression))

    def test_reduction_epilogue_band_keeps_noncommon_axis_whole(self):
        source = '''float A[2][4], B[2][8], D[4][8], V[4][8];
void kernel(void) {int k,i,p;
#pragma scop
for(k=0;k<4;k++) for(i=0;i<8;i++) {
for(p=0;p<2;p++) D[k][i]+=A[p][k]*B[p][i];
V[k][i]=D[k][i]+V[k][i];
}
#pragma endscop
}'''
        log = '''T(S1): (k, i, 0, p)
T(S2): (k, i, 1, 0)
[pluto_tile] Outermost tilable bands
(t1, t2, t3, t4, ) with stmts {S1, S2, }
[pluto_tile] Innermost tilable bands
'''
        output = '#pragma vector always\nfor(t2=0;t2<8;t2++) {}'
        model, params = prepare(source, log, output, cache_bytes=1024, vector_policy='none')
        self.assertEqual(model['band'], ['k', 'i', 'p'])
        self.assertEqual(model['noncommon_band_axes_kept_whole'], ['p'])
        self.assertEqual(model['keep_whole'], ['p'])
        self.assertIn('(d2_b0_tile != 2)', params['read_only_constraint'])
        with self.assertRaisesRegex(ValueError, 'incompatible iterator/constant'):
            prepare(source, log.replace('(k, i, 1, 0)', '(k, i, 1, 1)'), output)

    def test_default_budget_uses_the_whole_cache(self):
        model, params = prepare(FUSED, LOG, OUTPUT, cache_bytes=384, vlen=128)
        self.assertEqual(model['reserve_fraction'], 0)
        self.assertEqual(model['budget_bytes'], 384)
        self.assertEqual(params['L1_size'], 384)

    def test_normalized_bound_is_read_correctly_by_original_frontend(self):
        normalized = normalize_source(EXPRESSION_BOUND)
        self.assertIn('float A[1088]', normalized)
        self.assertIn('t < 1088', normalized)
        report, log = analyze_upstream(normalized, read_kernel(normalized))
        self.assertEqual(report['loop_sizes']['t_b0'], 1088)
        self.assertNotIn('Could not calculate', log)

    def test_normalization_is_idempotent_and_folds_index_constants(self):
        source = '#include <stdio.h>\n' + FUSED.replace('A[i][j]+1', 'A[i][j+(2*3-6)]+1')
        normalized = normalize_source(source)
        self.assertEqual(normalize_source(normalized), normalized)
        self.assertNotIn('2 * 3', normalized)

    @unittest.skipUnless(shutil.which('gcc'), 'native compiler not available')
    def test_original_and_normalized_c_pass_the_same_numeric_check(self):
        with tempfile.TemporaryDirectory(prefix='tilemind_parser_numeric_') as tmp:
            for name, text in [('original', EXPRESSION_BOUND),
                               ('normalized', normalize_source(EXPRESSION_BOUND))]:
                source = _ws.resource(Path(tmp))/(name+'.c'); binary = _ws.resource(Path(tmp))/name
                source.write_text(text)
                subprocess.run(['gcc', '-O1', '-Wno-unknown-pragmas', str(source), '-o', str(binary)],
                               capture_output=True, check=True, timeout=30)
                subprocess.run([str(binary)], check=True, timeout=5)

    def model(self, **kwargs):
        return prepare(FUSED, LOG, OUTPUT, cache_bytes=384, reserve_fraction=0,
                       vlen=128, **kwargs)

    def test_fused_array_is_counted_once(self):
        model, _ = self.model()
        self.assertEqual(model['band'], ['i', 'j'])
        self.assertEqual(set(model['footprints']), {'A', 'B', 'D'})
        self.assertEqual(sp.sympify(model['footprint_expression']),
                         12*sp.Symbol('d0_b0_tile')*sp.Symbol('d1_b0_tile'))
        self.assertEqual(model['reference']['minimum_tile_count'], 6)

    def test_only_pluto_band_is_variable_and_other_axes_keep_their_full_footprint(self):
        source = '''float I[2][9], W[3], O[2][4];
void conv(void) {int n,x,r;
#pragma scop
for(n=0;n<2;n++) for(x=0;x<4;x++) for(r=0;r<3;r++)
O[n][x] += I[n][2*x+r]*W[r];
#pragma endscop
}'''
        log = '''T(S1): (n, x, r)
[pluto_tile] Outermost tilable bands
(t1, t2, ) with stmts {S1, }
[pluto_tile] Innermost tilable bands
T(S1): (n/1, x/1, n, x, r)
'''
        model, params = prepare(source, log, OUTPUT, cache_bytes=128, vector_policy='none')
        self.assertEqual(model['band'], ['n', 'x'])
        self.assertEqual(model['untiled_extents'], {'r': 3})
        self.assertEqual(params['loop_vars'], ['d0_b0', 'd1_b0'])
        self.assertEqual(sp.sympify(model['footprints']['W']), 12)
        self.assertEqual(sp.sympify(model['footprints']['I']),
                         sp.expand(4*sp.Symbol('d0_b0_tile')*(2*sp.Symbol('d1_b0_tile')+1)))

    def test_stride_footprint_against_all_actual_tile_addresses(self):
        source = '''float I[2][9], W[3], O[2][4];
void conv(void) {int n,x,r;
#pragma scop
for(n=0;n<2;n++) for(x=0;x<4;x++) for(r=0;r<3;r++)
O[n][x] += I[n][2*x+r]*W[r];
#pragma endscop
}'''
        boxes = byte_boxes(read_kernel(source), ['n', 'x'])
        for tn, tx in itertools.product((1, 2), (1, 2, 4)):
            sizes = {sp.Symbol('d0_b0_tile'): tn, sp.Symbol('d1_b0_tile'): tx}
            for n0, x0 in itertools.product(range(0, 2, tn), range(0, 4, tx)):
                actual = {'I': set(), 'W': set(), 'O': set()}
                for n, x, r in itertools.product(range(n0, n0+tn), range(x0, x0+tx), range(3)):
                    actual['I'].add((n, 2*x+r)); actual['W'].add(r); actual['O'].add((n, x))
                for array, indexes in actual.items():
                    self.assertEqual(int(boxes[array].subs(sizes)), 4*len(indexes))

    def test_different_affine_maps_use_safe_declared_dimension(self):
        source = '''float A[8], B[8]; void k(void) { int i;
#pragma scop
for(i=0;i<8;i++) B[i]=A[i]+A[7-i];
#pragma endscop
}'''
        boxes = byte_boxes(read_kernel(source), ['i'])
        self.assertEqual(boxes['A'], 32)

    def test_config_constraint_matches_policy_and_budget(self):
        model, params = prepare(FUSED, LOG, OUTPUT, cache_bytes=768, reserve_fraction=0,
                                vlen=128, vector_policy='multiple', keep_whole=['i'])
        for i, j in itertools.product((1, 2, 3, 4, 6, 12), (1, 2, 4, 8, 16)):
            value = eval(params['block_0_read_only_constraint'], {'__builtins__': {}},
                         {'d0_b0_tile': i, 'd1_b0_tile': j})
            expected = i == 12 and (j == 16 or j % 4 == 0) and 12*i*j <= 768
            self.assertEqual(value <= 768, expected)
        self.assertNotIn('all_arrays_accessed', params)
        self.assertNotIn('(', params['block_0_objective'])

    def test_infeasible_is_explicit(self):
        with self.assertRaisesRegex(ValueError, 'No feasible'):
            prepare(FUSED, LOG, OUTPUT, cache_bytes=1)

    def test_nonrectangular_and_out_of_bounds_are_rejected(self):
        with self.assertRaisesRegex(ValueError, 'constant integer'):
            read_kernel(FUSED.replace('j<16', 'j<i'))
        with self.assertRaisesRegex(ValueError, 'outside declared'):
            read_kernel(FUSED.replace('A[i][j]+1', 'A[i][j+1]+1'))

    def test_skewed_schedule_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'permutation'):
            prepare(FUSED, LOG.replace('(i, j,', '(i, i+j,'), OUTPUT)

    def test_hidden_side_effect_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Side effects'):
            read_kernel(FUSED.replace('A[i][j]+1', 'A[i][j]+i++'))

    def test_nonzero_origin_is_rejected(self):
        # TileMind's ceil(extent/T) count assumes zero-origin tiles in this adapter.
        with self.assertRaisesRegex(ValueError, 'zero-based'):
            read_kernel(FUSED.replace('i=0', 'i=1'))

    def test_multiple_bands_are_rejected(self):
        log = LOG.replace('(t1, t2, ) with stmts {S1, S2, }',
                          '(t1, t2, ) with stmts {S1, }\n(t1, t2, ) with stmts {S2, }')
        with self.assertRaisesRegex(ValueError, 'separate'):
            prepare(FUSED, log, OUTPUT)

    def test_upstream_solver_imports_our_config_and_validates_solution(self):
        model, params = self.model()
        with tempfile.TemporaryDirectory(prefix='tilemind_frontend_test_') as tmp:
            d = _ws.resource(Path(tmp))
            (_ws.resource(d/'model.json')).write_text(json.dumps(model))
            (_ws.resource(d/'ilp_params.py')).write_text('# Generated by our frontend; upstream TileMind is unchanged.\n'
                + '\n'.join(f'{k} = {v!r}' for k, v in params.items())+'\n')
            result = solve(d, timeout=30)
            self.assertEqual(result['tile_count'], 6)
            self.assertLessEqual(result['footprint_bytes'], 384)
            self.assertTrue((_ws.resource(d/'tile.sizes')).is_file())
            self.assertEqual((_ws.resource(d/'tilemind.log')).read_text().count('Status: Optimal'), 1)

    def test_modified_config_does_not_produce_tiles(self):
        model, _ = self.model()
        with tempfile.TemporaryDirectory(prefix='tilemind_frontend_test_') as tmp:
            d = _ws.resource(Path(tmp))
            (_ws.resource(d/'model.json')).write_text(json.dumps(model))
            (_ws.resource(d/'ilp_params.py')).write_text('L1_size = 1000000\n')
            with self.assertRaisesRegex(ValueError, 'differs'):
                solve(d)
            self.assertFalse((_ws.resource(d/'tile.sizes')).exists())


if __name__ == '__main__':
    unittest.main()
