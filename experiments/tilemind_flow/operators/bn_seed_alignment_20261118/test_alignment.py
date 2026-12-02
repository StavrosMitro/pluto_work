"""Regression tests for the Ara reduction seed alignment contract."""
from pathlib import Path
import importlib.util,json,re,unittest
ROOT=Path(__file__).resolve().parents[4]
def module(name,path):
 spec=importlib.util.spec_from_file_location(name,ROOT/path);obj=importlib.util.module_from_spec(spec);spec.loader.exec_module(obj);return obj
forward=module('forward_unroll','experiments/tilemind_flow/operators/batchnorm_training_20261118/unroll.py')
backward=module('backward_unroll','experiments/tilemind_flow/operators/batchnorm_full_20261118/unroll.py')
def verify(text):
 m=1
 for block in re.findall(r'asm volatile\((.*?)\);',text,re.S):
  for ins in re.findall(r'"([^"\n]*)"',block):
   if ins.startswith('vsetvli'):m=int(re.search(r'e32, m(\d)',ins)[1])
   if ins.startswith('vfredosum'):
    dst,src,seed=map(int,re.findall(r'v(\d+)',ins))
    assert dst%m==src%m==seed%m==0,(m,ins)
class AlignmentTests(unittest.TestCase):
 def test_forward_seed_groups(self):
  for m,expected in [(1,31),(2,30),(4,28),(8,24)]:
   self.assertEqual(32-m,expected)
   code=forward.packet('sum',4,m,dict(src='input'),'c')
   verify(f'asm volatile("vsetvli a0,a1,e32, m{m},ta,ma");\n'+code)
   self.assertIn(f'vfredosum.vs v{expected}',code)
 def test_backward_four_distinct_groups(self):
  for m in (1,2,4):
   seeds=backward.seed_registers(m);self.assertEqual(len(set(seeds)),4)
   self.assertTrue(all(s%m==0 for s in seeds));self.assertEqual(seeds[-1]+m,32)
  with self.assertRaises(AssertionError):backward.seed_registers(8)
 def test_backward_buffer_budget_fallback(self):
  self.assertEqual(backward.red_group(1024,1024,8),2)
  self.assertEqual(backward.red_group(256,2048,4),4)
  for span in (256,1024):
   for vlen in (1024,2048,4096):
    for requested in (1,2,4,8):
     m=backward.red_group(span,vlen,requested);q=span//min(span,vlen*m//32)
     self.assertLessEqual((4+(3 if q==1 else 5))*m,32)
 def test_every_generated_source(self):
  for suite in ('batchnorm_training_20261118','batchnorm_full_20261118'):
   rows=json.loads((ROOT/'experiments/tilemind_flow/operators'/suite/'UNROLL_CATALOGUE.json').read_text())
   for row in rows:
    with self.subTest(source=row['source']):verify((ROOT/row['source']).read_text())
 def test_original_trap_sources_are_rejected(self):
  paths=[('batchnorm_training_20261118','operators/tilemind_flow/minivggnet/history/batchnorm/training_20261118/bn1_bn2/unrolls/v1024_m2/kernel.c'),('batchnorm_full_20261118','operators/tilemind_flow/minivggnet/history/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/unrolls/v1024_m4/kernel.c')]
  for suite,source in paths:
   old=ROOT/'experiments/tilemind_flow/operators'/suite/'history_before_seed_alignment/sources'/source
   with self.assertRaises(AssertionError):verify(old.read_text())
if __name__=='__main__':unittest.main()
