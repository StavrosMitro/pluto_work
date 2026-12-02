"""Numerical regressions for ordered lowering, guarded pooling and unrolling."""
import subprocess
import tempfile
import unittest
from pathlib import Path
import run
import vectorize as v
import unroll

class Numerical(unittest.TestCase):
    def check(self,source,main,layout=None,factor=1):
        tree=run.parse(source)
        if factor!=1:
            notes=unroll.transform(tree,layout,factor)
            self.assertTrue(any(n.get('factor')==factor for n in notes),'Unroll must act, not silently skip')
        lower=v.Lower(tree);code=lower.generate()
        with tempfile.TemporaryDirectory(prefix='fusion_rvv_test_') as d:
            p=Path(d);(p/'test.c').write_text(code+'\n'+main)
            (p/'fusion_rvv.h').write_bytes((Path(__file__).parent/'fusion_rvv.h').read_bytes())
            subprocess.run(['gcc','-O2','-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=3',
                '-fno-fast-math','-ffp-contract=off','-fno-tree-vectorize','-fsanitize=bounds',
                '-fno-sanitize-recover=bounds','test.c','-lm','-o','test'],cwd=p,check=True,capture_output=True)
            r=subprocess.run([str(p/'test')],capture_output=True,universal_newlines=True)
            self.assertEqual(r.returncode,0,r.stdout+r.stderr)
        return lower

    def test_ordered_reduction_seed_and_tail(self):
        source='float I[7],O[1];void forward_relu_bn_pool(void){int c;for(c=0;c<7;c++)O[0]+=I[c];}'
        lower=self.check(source,'''int main(void){
            I[0]=1e20f;I[1]=1.0f;I[2]=-1e20f;I[3]=1.0f;I[4]=2;I[5]=3;I[6]=4;
            O[0]=2;float expected=2;for(int c=0;c<7;c++)expected+=I[c];
            forward_relu_bn_pool();return O[0]!=expected||expected!=10; }''')
        self.assertEqual(sum(x.get('ordered_reductions',0) for x in lower.rows),1)

    def test_flat_parity_pool_after_producer_and_tails(self):
        source='''float I[10],Y[10],P[5];int PoolIdx[5];
        void forward_relu_bn_pool(void){int x;for(x=0;x<10;x++){
          Y[x]=I[x]*2.0f;
          if((x+1)%2==0){P[(x-1)/2]=Y[x-1]>=Y[x]?Y[x-1]:Y[x];
          PoolIdx[(x-1)/2]=Y[x-1]>=Y[x]?0:1;}
        }}'''
        self.check(source,'''int main(void){for(int x=0;x<10;x++)I[x]=(float)(x%3-2);
          forward_relu_bn_pool();for(int x=1;x<10;x+=2){float a=I[x-1]*2,b=I[x]*2;
          if(P[(x-1)/2]!=(a>=b?a:b)||PoolIdx[(x-1)/2]!=(a>=b?0:1))return 1;}return 0;}''')

    def test_unroll_rows_bn_order_and_cleanup(self):
        source='''float I[1][1][5][7],W[1],O[1][1][5][7],R[1][1][5][7],bn_sum[1];
        void forward_relu_bn_pool(void){int y,x,c;
        for(y=0;y<5;y++){
          for(x=0;x<7;x++)O[0][0][y][x]=0.0f;
          for(c=0;c<2;c++)for(x=0;x<7;x++)O[0][0][y][x]+=I[0][0][y][x]*W[c%1];
          for(x=0;x<7;x++){R[0][0][y][x]=O[0][0][y][x];bn_sum[0]+=R[0][0][y][x];}
        }}'''
        main='''int main(void){W[0]=1;float expected=0;
          for(int y=0;y<5;y++)for(int x=0;x<7;x++){
            float a=x%4==0?1e20f:x%4==1?1.0f:x%4==2?-1e20f:1.0f;
            I[0][0][y][x]=a;expected+=a+a;
          }forward_relu_bn_pool();if(bn_sum[0]!=expected)return 1;
          for(int y=0;y<5;y++)for(int x=0;x<7;x++)if(O[0][0][y][x]!=I[0][0][y][x]+I[0][0][y][x])return 2;
          return 0;}'''
        # Avoid modulo in array address: W is invariant, matching real MACs.
        source=source.replace('W[c%1]','W[0]')
        for factor in [2,4]:
            with self.subTest(factor=factor):self.check(source,main,'NCHW',factor)

    def test_nhwc_unroll_keeps_each_ordered_c_seed(self):
        source='''float I[1][1][1][7],W[1][1][7][5],O[1][1][1][5];
        void forward_relu_bn_pool(void){int k,c;for(k=0;k<5;k++){
          O[0][0][0][k]=2.0f;
          for(c=0;c<7;c++)O[0][0][0][k]+=I[0][0][0][c]*W[0][0][c][k];
        }}'''
        main='''int main(void){float x[7]={1e20f,1,-1e20f,1,2,3,4};float expected[5];
          for(int k=0;k<5;k++){expected[k]=2;for(int c=0;c<7;c++){
          I[0][0][0][c]=x[c];W[0][0][c][k]=(float)(k+1);
          float product=x[c]*(float)(k+1);expected[k]+=product;}}
          forward_relu_bn_pool();for(int k=0;k<5;k++)if(O[0][0][0][k]!=expected[k])return 1;
          return 0;}'''
        for factor in [2,4]:
            with self.subTest(factor=factor):
                lower=self.check(source,main,'NHWC',factor)
                self.assertFalse(any('scalar_fallback'in r for r in lower.rows))

if __name__=='__main__':unittest.main()
