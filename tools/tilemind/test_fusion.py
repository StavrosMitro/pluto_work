"""Semantic and capacity regressions for multi-phase tiling and MAC order."""
import importlib.util
import hashlib
import json
from pathlib import Path
import subprocess
import tempfile
import unittest

import sympy as sp

from fusion import inventory, scop_source, model_for, run as fusion_flow

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('four_fusion_run', ROOT/'experiments/tilemind_flow/fusion/four_variants_20261116/run.py')
four = importlib.util.module_from_spec(spec); spec.loader.exec_module(four)

SOURCE = '''float A[2][8], O[2][8]; int P[2][8];
void f(void) {
 for(int k=0;k<2;k++) {
  O[k][0]=A[k][0];
  for(int j=1;j<8;j++) O[k][j]=A[k][j];
  for(int j=0;j<8;j++) P[k][j]=O[k][j]>0.0f?1:0;
 }
}'''
LOG = '''T(S1): (1, k, 0, 0, 0)
T(S2): (1, k, 1, j, 0)
T(S3): (1, k, 2, j, 0)
[pluto_tile] Outermost tilable bands
(t2, t3, t4, ) with stmts {S1, S2, S3, }
[pluto_tile] Innermost tilable bands
'''


class FusionTests(unittest.TestCase):
    def test_retained_array_arguments_have_declared_footprints(self):
        source = '''void f(const float A[restrict 2][8], float O[restrict 2][8], int P[restrict 2][8]) {
 for(int k=0;k<2;k++) {
  O[k][0]=A[k][0];
  for(int j=1;j<8;j++) O[k][j]=A[k][j];
  for(int j=0;j<8;j++) P[k][j]=O[k][j]>0.0f?1:0;
 }
}'''
        retained = scop_source(source, 'f')
        self.assertEqual(inventory(retained, 'f')[0], {'A':[2,8], 'O':[2,8], 'P':[2,8]})
        args_model = model_for(retained, LOG, 'f', 4096, 0)
        global_model = model_for(SOURCE, LOG, 'f', 4096, 0)
        self.assertEqual(args_model['footprint_expression'], global_model['footprint_expression'])

    def test_peeled_projection_model_bounds_actual_tile_addresses(self):
        model = model_for(SOURCE, LOG, 'f', 4096, 0)
        for tk in [1, 2]:
            for tj in [1, 2, 4, 8]:
                bound = int(sp.sympify(model['footprint_expression']).subs(
                    {'d0_b0_tile': tk, 'd1_b0_tile': tj}))
                for kb in range(0, 2, tk):
                    for jb in range(0, 8, tj):
                        actual = {name: set() for name in ['A', 'O', 'P']}
                        for k in range(kb, kb+tk):
                            if jb == 0:
                                actual['A'].add((k, 0)); actual['O'].add((k, 0))
                            for j in range(max(1, jb), min(8, jb+tj)):
                                actual['A'].add((k, j)); actual['O'].add((k, j))
                            for j in range(jb, min(8, jb+tj)):
                                actual['O'].add((k, j)); actual['P'].add((k, j))
                        self.assertGreaterEqual(bound, 4*sum(map(len, actual.values())))
        self.assertEqual(model['array_element_bytes']['P'], 4)
        self.assertEqual(model['coordinate_ranges']['b1']['upper'], 7)

    def test_statement_inventory_mismatch_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'inventory differs'):
            model_for(SOURCE, LOG.replace('T(S3):', 'ignored:'), 'f', 4096, 0)

    @unittest.skipUnless((Path.home()/'pluto/polycc').exists(), 'stock Pluto required')
    def test_array_arguments_survive_actual_tiling(self):
        source = '''void f(const float A[restrict 2][8], float O[restrict 2][8]) {
 for(int k=0;k<2;k++) {
  O[k][0]=A[k][0];
  for(int j=1;j<8;j++) O[k][j]=A[k][j];
 }
}'''
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp); (p/'scalar.c').write_text(source)
            (p/'spec.json').write_text(json.dumps(dict(source=str(p/'scalar.c'),
                source_sha256=hashlib.sha256(source.encode()).hexdigest(),
                function='f', layout='NCHW', group='args')))
            result = fusion_flow(p/'spec.json', p/'flow', Path.home()/'pluto/polycc', cache_bytes=32)
            driver = '#include "'+result['tiled_source']+'"\n'+source.replace('void f(', 'void reference(')+'''
#include <string.h>
int main(void) {
 float a[2][8],o[2][8],expected[2][8];
 for(int k=0;k<2;k++)for(int j=0;j<8;j++)a[k][j]=(k*8+j-3)*0.125f;
 memset(o,127,sizeof(o));reference(a,expected);f(a,o);
 return memcmp(o,expected,sizeof(o));
}'''
            (p/'check.c').write_text(driver)
            subprocess.run(['gcc','-O2',str(p/'check.c'),'-o',str(p/'check')],check=True,
                           stdout=subprocess.PIPE,stderr=subprocess.PIPE)
            subprocess.run([str(p/'check')],check=True)

    def test_infeasible_budget_does_not_get_default_tiles(self):
        with self.assertRaisesRegex(ValueError, 'No feasible'):
            model_for(SOURCE, LOG, 'f', 1, 0)

    def test_nhwc_is_byte_identical(self):
        self.assertEqual(four.spatial_mac_order(SOURCE, 'NHWC')[0], SOURCE)

    def test_spatial_interchange_preserves_fp_order_and_post_mac_mean(self):
        original = '''float I[2][6],W[2][2],O[1][1][1][4],R[1][1][1][4],bn_sum[1];
void forward_relu_bn_pool(void) {
 bn_sum[0]=0.0f;
 for(int x=0;x<4;x++) {
  O[0][0][0][x]=0.25f;
  for(int c=0;c<2;c++) for(int s=0;s<2;s++)
   O[0][0][0][x]+=I[c][x+s]*W[c][s];
  R[0][0][0][x]=O[0][0][0][x]>0.0f?O[0][0][0][x]:0.0f;
  bn_sum[0]+=R[0][0][0][x];
 }
}'''
        transformed, audit = four.spatial_mac_order(original, 'NCHW')
        self.assertTrue(audit['changed'])
        reference = four.GEN.visit(four.function(four.parse(original))).replace(
            'forward_relu_bn_pool', 'reference')
        driver = transformed + '\n' + reference + '''
#include <string.h>
int main(void) {
 for(int c=0;c<2;c++)for(int x=0;x<6;x++)I[c][x]=(float)((x*3+c*7)%11-5)*0.125f;
 W[0][0]=4.0f;W[0][1]=-8.0f;W[1][0]=0.125f;W[1][1]=2.0f;
 reference();
 float saved_o[4],saved_r[4],saved_sum=bn_sum[0];
 memcpy(saved_o,O,sizeof(O));memcpy(saved_r,R,sizeof(R));
 memset(O,127,sizeof(O));memset(R,127,sizeof(R));bn_sum[0]=12345.0f;
 forward_relu_bn_pool();
 return memcmp(saved_o,O,sizeof(O))||memcmp(saved_r,R,sizeof(R))||memcmp(&saved_sum,bn_sum,4);
}'''
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp); (p/'check.c').write_text(driver)
            subprocess.run(['gcc', '-O2', '-ffp-contract=off', '-fno-fast-math',
                            '-fno-tree-vectorize', '-fsanitize=bounds',
                            str(p/'check.c'), '-o', str(p/'check')], check=True,
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            subprocess.run([str(p/'check')], check=True)

    def test_dependent_reduction_bound_is_rejected(self):
        source = '''float O[1][4],I[4];void forward_relu_bn_pool(void) {
 for(int x=0;x<4;x++)for(int c=0;c<=x;c++) O[0][x]+=I[c];
}'''
        with self.assertRaises(AssertionError):
            four.spatial_mac_order(source, 'FLAT')

    @unittest.skipUnless((Path.home()/'pluto/polycc').exists(), 'stock Pluto required')
    def test_real_tiling_preserves_training_statistics_and_compiles(self):
        source = '''#include <math.h>
float I[4][2], sum[2], mean[2], var[2], Y[4][2];
void f(void) {
 int t1,t2;
 for(t1=0;t1<2;t1++) {
  sum[t1]=0.0f;
  for(t2=0;t2<4;t2++)sum[t1]+=I[t2][t1];
  mean[t1]=sum[t1]*0.25f;
  var[t1]=0.0f;
  for(t2=0;t2<4;t2++)var[t1]+=(I[t2][t1]-mean[t1])*(I[t2][t1]-mean[t1]);
  var[t1]*=0.25f;
  for(t2=0;t2<4;t2++)Y[t2][t1]=(I[t2][t1]-mean[t1])/sqrtf(var[t1]+0.00001);
 }
}'''
        # The deliberate t1/t2 names also catch generated-local collisions.
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp); (p/'scalar.c').write_text(source)
            (p/'spec.json').write_text(json.dumps(dict(source=str(p/'scalar.c'),
                source_sha256=hashlib.sha256(source.encode()).hexdigest(),
                function='f', layout='NHWC', group='B')))
            result = fusion_flow(p/'spec.json', p/'flow', Path.home()/'pluto/polycc', cache_bytes=28)
            reference = four.GEN.visit(four.function(four.parse(source))).replace('void f(', 'void reference(')
            driver = '#include "'+result['tiled_source']+'"\n'+reference+'''
#include <string.h>
int main(void) {
 float values[4][2]={{-3,1},{2,5},{7,-2},{0,9}},expected[4][2],em[2],ev[2];
 memcpy(I,values,sizeof(I));reference();
 memcpy(expected,Y,sizeof(Y));memcpy(em,mean,sizeof(mean));memcpy(ev,var,sizeof(var));
 memset(Y,127,sizeof(Y));memset(mean,127,sizeof(mean));memset(var,127,sizeof(var));f();
 return memcmp(expected,Y,sizeof(Y))||memcmp(em,mean,sizeof(mean))||memcmp(ev,var,sizeof(var));
}'''
            (p/'check.c').write_text(driver)
            subprocess.run(['gcc','-O2','-fno-fast-math','-ffp-contract=off',
                '-fno-tree-vectorize',str(p/'check.c'),'-lm','-o',str(p/'check')],check=True,
                stdout=subprocess.PIPE,stderr=subprocess.PIPE)
            subprocess.run([str(p/'check')],check=True)

    @unittest.skipUnless((Path.home()/'pluto/polycc').exists(), 'stock Pluto required')
    def test_pooling_parity_guards_survive_real_reextraction_and_tiling(self):
        source = '''float R[4][4],Y[4][4],P[2][2];
void f(void) {
 for(int y=0;y<4;y++)for(int x=0;x<4;x++) {
  Y[y][x]=R[y][x];
  if((y+1)%2==0)if((x+1)%2==0)P[(y-1)/2][(x-1)/2]=Y[y][x];
 }
}'''
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp); (p/'scalar.c').write_text(source)
            (p/'spec.json').write_text(json.dumps(dict(source=str(p/'scalar.c'),
                source_sha256=hashlib.sha256(source.encode()).hexdigest(),
                function='f', layout='FLAT', group='BP')))
            result = fusion_flow(p/'spec.json', p/'flow', Path.home()/'pluto/polycc', cache_bytes=256)
            (p/'check.c').write_text('#include "'+result['tiled_source']+'"\n'+'''
int main(void) {
 for(int y=0;y<4;y++)for(int x=0;x<4;x++)R[y][x]=(float)(10*y+x);
 f();return P[0][0]!=11.0f||P[0][1]!=13.0f||P[1][0]!=31.0f||P[1][1]!=33.0f;
}''')
            subprocess.run(['gcc','-O2',str(p/'check.c'),'-o',str(p/'check')],check=True,
                           stdout=subprocess.PIPE,stderr=subprocess.PIPE)
            subprocess.run([str(p/'check')],check=True)


if __name__ == '__main__':
    unittest.main()
