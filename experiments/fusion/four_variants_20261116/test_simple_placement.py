"""Safety regressions for VL motion and retained producer/consumer memory."""
import unittest
from pathlib import Path
import subprocess
import tempfile
import asm_backend as a
import rvv_code
import run
import simple_placement as p
import vectorize as v

class Placement(unittest.TestCase):
    def test_tail_policy_is_part_of_the_configuration(self):
        code='float A[16];void f(void){'+a.setvl('a','16')+a.assembly('vle32.v v1, (%0)',inputs='"r"(A)',writes=[(1,1)])+\
            a.assembly('vsetivli zero, 16, e32, m1, tu, ma')+a.assembly('vfredosum.vs v2, v1, v2',writes=[(2,1)])+\
            a.assembly('vsetivli zero, 16, e32, m1, ta, ma')+a.assembly('vse32.v v2, (%0)',inputs='"r"(A)')+'}'
        new,_=rvv_code.configure(code)
        self.assertEqual(rvv_code.Census(new).run()['vset'],3)

    def test_scalar_output_relu_defines_and_preserves_all_active_lanes(self):
        source='''float I[1][3][3][64],W[3][3][64][2],bias[2],O[1][1][1][2],R[1][1][1][2];
        void forward_relu_bn_pool(void){int k,r,s,c;for(k=0;k<2;k++){
          O[0][0][0][k]=bias[k];
          for(r=0;r<3;r++)for(s=0;s<3;s++)for(c=0;c<64;c++)O[0][0][0][k]+=I[0][r][s][c]*W[r][s][c][k];
          R[0][0][0][k]=O[0][0][0][k]>0.0f?O[0][0][0][k]:0.0f;
        }}'''
        code,meta=p.generate(source)
        self.assertIn('e32, m1, tu, ma',code)
        self.assertIn('vfmv.v.f v0',code)
        self.assertNotIn('vsetivli zero, 1,',code)
        self.assertTrue(all(r['initialized_relu_lanes']==16 for r in meta['regions'] if r['kind']=='conv'))

    def test_fused_mean_uses_live_relu_and_keeps_exact_outputs(self):
        source='''float I[2][1][4][7],W[1][1][3][3],bias[1],O[2][1][2][5],R[2][1][2][5],bn_sum[1];
        void forward_relu_bn_pool(void){int n,k,h,w,c,r,s;
        for(n=0;n<2;n++)for(k=0;k<1;k++)for(h=0;h<2;h++){
          for(w=0;w<5;w++)O[n][k][h][w]=bias[k];
          for(c=0;c<1;c++)for(r=0;r<3;r++)for(s=0;s<3;s++)for(w=0;w<5;w++)O[n][k][h][w]+=I[n][c][h+r][w+s]*W[k][c][r][s];
          for(w=0;w<5;w++){R[n][k][h][w]=O[n][k][h][w]>0.0f?O[n][k][h][w]:0.0f;bn_sum[k]+=R[n][k][h][w];}
        }}'''
        code,meta=p.generate(source)
        self.assertTrue(any(r['mean_reuses_relu_register'] for r in meta['regions']))
        _,sites=rvv_code.extract(code)
        self.assertFalse(any(s['ins'].startswith(('vle','vlse')) and '"r"(&R['in s['raw'] for s in sites))
        host,_=p.generate(source,host=True)
        main='''int main(void){bias[0]=-1;float expected=0;
          for(int n=0;n<2;n++)for(int y=0;y<4;y++)for(int x=0;x<7;x++)I[n][0][y][x]=(float)((n+y+x)%5-2);
          for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[0][0][r][s]=0.25f;
          forward_relu_bn_pool();
          for(int n=0;n<2;n++)for(int h=0;h<2;h++)for(int w=0;w<5;w++){
            float sum=-1;for(int r=0;r<3;r++)for(int s=0;s<3;s++)sum=__builtin_fmaf(I[n][0][h+r][w+s],W[0][0][r][s],sum);
            float relu=sum>0?sum:0;if(O[n][0][h][w]!=sum||R[n][0][h][w]!=relu)return 1;expected+=relu;
          }return bn_sum[0]!=expected;}'''
        with tempfile.TemporaryDirectory(prefix='fusion_placement_test_') as d:
            folder=Path(d);(folder/'test.c').write_text(host+main)
            (folder/'fusion_rvv.h').write_bytes((Path(__file__).parent/'fusion_rvv.h').read_bytes())
            b=subprocess.run(['gcc','-O2','-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=17','-ffp-contract=off',
                '-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds','test.c','-lm','-o','test'],cwd=folder,capture_output=True)
            self.assertEqual(b.returncode,0,b.stderr.decode())
            r=subprocess.run([str(folder/'test')],capture_output=True);self.assertEqual(r.returncode,0,r.stderr.decode())
    def test_cfg_zero_trip_and_multiple_iterations(self):
        for trips in [0,3]:
            code='''float A[16];void forward_relu_bn_pool(void){int i;size_t vl;
            '''+a.setvl('init_vl','2')+'''
            for(i=0;i<'''+str(trips)+''';i++){
              '''+a.setvl('body_vl','4')+a.assembly('vle32.v v1, (%0)',inputs='"r"(A)',writes=[(1,1)])+'''
            }
            '''+a.assembly('vse32.v v1, (%0)',inputs='"r"(A)')+'}'
            new,_=rvv_code.configure(code)
            before=rvv_code.Census(code).run();after=rvv_code.Census(new).run()
            self.assertEqual(before['vector_memory_bytes'],after['vector_memory_bytes'])
            self.assertEqual(before.get('vle32.v',0),after.get('vle32.v',0))
            self.assertLessEqual(after['vset'],before['vset'])

    def test_different_vl_and_call_barriers(self):
        code='''float A[16];void forward_relu_bn_pool(void){int i;
        for(i=0;i<3;i++){
        '''+a.setvl('v1','16')+a.assembly('vle32.v v1, (%0)',inputs='"r"(A)',writes=[(1,1)])+'''
        A[0]=sqrtf(A[0]);
        '''+a.setvl('v2','8')+a.assembly('vse32.v v1, (%0)',inputs='"r"(A)')+'}}'
        new,_=rvv_code.configure(code)
        before=rvv_code.Census(code).run();after=rvv_code.Census(new).run()
        self.assertEqual(before,after)

    def test_pool_sources_survive_unrelated_index_store(self):
        tree=run.parse('''float Y[2][16],P[8];int PoolIdx[8];void forward_relu_bn_pool(void){int x;
          for(x=0;x<8;x++){
            PoolIdx[x]=Y[0][2*x]>=Y[1][2*x]?0:2;
            P[x]=Y[0][2*x]>=Y[1][2*x]?Y[0][2*x]:Y[1][2*x];
          }}''')
        # A minimal owner supplies shapes/name allocation without a Conv region.
        owner=v.Lower(tree);packet=p.CachedPacket(owner,'x',1,'vl')
        for stmt in run.function(tree).body.block_items[-1].stmt.block_items:packet.assignment(stmt)
        self.assertEqual(sum('=f_load(' in line for line in packet.lines),2)

    def test_write_invalidates_cached_array_and_expressions(self):
        tree=run.parse('''float Y[16],P[16];void f(void){int x;
          P[x]=Y[x]*2.0f;Y[x]=Y[x]+1.0f;P[x]=Y[x]*2.0f;}''')
        owner=v.Lower(tree);packet=p.CachedPacket(owner,'x',1,'vl')
        ss=run.function(tree).body.block_items[1:]
        packet.assignment(ss[0]);first=packet.cache.get(('Y[x] * 2.0f','f'))
        packet.assignment(ss[1]);self.assertNotIn(('Y[x] * 2.0f','f'),packet.cache)
        packet.assignment(ss[2]);self.assertNotEqual(first,packet.cache.get(('Y[x] * 2.0f','f')))

if __name__=='__main__':unittest.main()
