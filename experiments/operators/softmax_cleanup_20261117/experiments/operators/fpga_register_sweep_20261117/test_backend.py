import copy
import unittest
import backend as b
import sweep as s
class BackendTests(unittest.TestCase):
 def test_register_avl_beyond_immediate(self):
  for n in (32,64,100,128):
   cfg=b.config.fixed_config(1,n,'ta');self.assertIn('vsetvli zero, %0',cfg);self.assertNotIn('vsetivli',cfg)
   tree,sites=b.config.extract('#include <stddef.h>\nvoid kernel(void){'+cfg+'}')
   self.assertEqual(sites[0]['cfg'],(1,n,'ta'))
 def test_dynamic_configuration_is_motion_barrier(self):
  src='void kernel(void){int n=12;'+b.config.fixed_config(1,16,'ta')+b.a.assembly('vsetvli zero, %0, e32, m1, ta, ma',inputs='"r"(n)')+b.config.fixed_config(1,16,'ta')+'}'
  out,_=b.config.configure(src);self.assertEqual(out.count('vsetivli zero, 16'),2)
 def test_pool_no_dead_full_strip_or_self_comparison(self):
  row=next(r for r in s.cases() if r['identity']=='pool2_NCHW_forward')
  source,meta=s.emit(row,512,1,{})
  self.assertNotIn('vsetivli zero, 16',source);self.assertIn('vsetivli zero, 8',source)
  self.assertEqual(source.count('vmflt.vv'),3)
 def test_softmax_ce_retains_max_sum_and_avoids_vector_divide(self):
  row=next(r for r in s.cases() if r['identity']=='softmax_ce_loss')
  for vlen in (512,1024,2048,4096):
   source,meta=s.emit(row,vlen,1,{})
   self.assertNotIn('vfdiv.',source);self.assertNotIn('vfrdiv.',source)
   self.assertNotIn('vid.v',source)
   self.assertIn('vfredmax.vs',source);self.assertIn('vfredosum.vs',source)
   self.assertEqual(len(meta['retained_reductions']),2)
 def test_pool_factorizations_have_equal_register_footprint(self):
  for mode in ('forward','backward'):
   row=next(r for r in s.cases() if r['identity']=='pool1_NCHW_'+mode)
   peaks=[s.emit(row,512,1,f)[1]['peak_registers'] for f in ({'n':3},{'c':3},{'y':3})]
   self.assertEqual(len(set(peaks)),1,peaks)
if __name__=='__main__':unittest.main()
