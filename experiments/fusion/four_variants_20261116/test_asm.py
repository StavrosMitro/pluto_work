"""Register liveness, multidimensional blocking and ordered BN regressions."""
import itertools
from pathlib import Path
import subprocess
import tempfile
import unittest
import run
import asm_backend as a
import asm_flow

class Assembly(unittest.TestCase):
    def test_renamed_origin_strides(self):
        t=run.parse('float I[1][1][1][64],W[1][1][64][64],O[1];void f(void){}')
        lower=a.Lower(t)
        region=a.Region(lower,run.function(t).body,'c','0',64,'conv',[])
        for expr,expected in [('I[0][0][0][v_origin]',4),('W[0][0][v_origin][3]',256)]:
            n=run.parse('float x;void f(void){x='+expr+';}')
            self.assertEqual(region.stride(run.function(n).body.block_items[0].rvalue),expected)

    def test_all_maximal_tuples_include_nonpowers(self):
        dims={'n':3,'k':3};cap=4
        candidates=list(asm_flow.blocking.tuples(dims,cap))
        kept=[tuple(f[x] for x in dims) for f in candidates if not any(
            f[x]<dims[x] and asm_flow.blocking.product(f.values())//f[x]*(f[x]+1)<=cap for x in dims)]
        self.assertEqual(set(kept),{(1,3),(2,2),(3,1)})

    def test_multi_axis_live_region_and_bn_order(self):
        source='''float I[3][2][7][9],W[5][2][3][3],bias[5],O[3][5][5][7],R[3][5][5][7],bn_sum[5];
        void forward_relu_bn_pool(void){int n,k,h,w,c,r,s;
        for(n=0;n<3;n++)for(k=0;k<5;k++)for(h=0;h<5;h++){
          for(w=0;w<7;w++)O[n][k][h][w]=bias[k];
          for(c=0;c<2;c++)for(r=0;r<3;r++)for(s=0;s<3;s++)for(w=0;w<7;w++)O[n][k][h][w]+=I[n][c][h+r][w+s]*W[k][c][r][s];
          for(w=0;w<7;w++){R[n][k][h][w]=O[n][k][h][w]>0.0f?O[n][k][h][w]:0.0f;bn_sum[k]+=R[n][k][h][w];}
        }}'''
        tree=run.parse(source);tree=a.remove_separate_relu(tree)
        tree,notes=a.unroll_outputs(tree,'NCHW',{'n':2,'k':3,'h':2,'v':1})
        self.assertEqual({n['axis'] for n in notes},{'n','k','h'})
        model=a.Lower(tree,128,1,1,True);code=model.generate()
        self.assertTrue(any(r['kind']=='conv' and r['peak_registers']==14 for r in model.regions))
        main='''int main(void){float ref[5]={0};
          for(int n=0;n<3;n++)for(int c=0;c<2;c++)for(int y=0;y<7;y++)for(int x=0;x<9;x++)I[n][c][y][x]=(float)((n+y*3+x+c)%7-3)*0.25f;
          for(int k=0;k<5;k++){bias[k]=(float)(k-2);for(int c=0;c<2;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=(float)((k+c+r+s)%5-2)*0.125f;}
          forward_relu_bn_pool();
          for(int n=0;n<3;n++)for(int k=0;k<5;k++)for(int h=0;h<5;h++)for(int w=0;w<7;w++){
            float sum=bias[k];for(int c=0;c<2;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)sum=__builtin_fmaf(I[n][c][h+r][w+s],W[k][c][r][s],sum);
            float relu=sum>0.0f?sum:0.0f;if(O[n][k][h][w]!=sum||R[n][k][h][w]!=relu)return 1;ref[k]+=relu;
          }for(int k=0;k<5;k++)if(ref[k]!=bn_sum[k])return 2;
          for(int n=0;n<3;n++)for(int c=0;c<2;c++)for(int y=0;y<7;y++)for(int x=0;x<9;x++)I[n][c][y][x]=1.0f;
          I[1][0][0][0]=100000000.0f;
          for(int k=0;k<5;k++){ref[k]=bn_sum[k]=bias[k]=0;for(int c=0;c<2;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)W[k][c][r][s]=0;W[k][0][0][0]=1;}
          forward_relu_bn_pool();
          for(int n=0;n<3;n++)for(int k=0;k<5;k++)for(int h=0;h<5;h++)for(int w=0;w<7;w++)ref[k]+=I[n][0][h][w];
          for(int k=0;k<5;k++)if(ref[k]!=bn_sum[k]||ref[k]!=100000032.0f)return 3;
          return 0;}'''
        with tempfile.TemporaryDirectory(prefix='fusion_asm_') as d:
            p=Path(d);(p/'test.c').write_text(code+main)
            (p/'fusion_rvv.h').write_bytes((Path(__file__).parent/'fusion_rvv.h').read_bytes())
            b=subprocess.run(['gcc','-O2','-DFUSION_HOST=1','-DFUSION_HOST_VLMAX=3','-fno-fast-math','-ffp-contract=off',
                '-fno-tree-vectorize','-fsanitize=bounds','-fno-sanitize-recover=bounds','test.c','-lm','-o','test'],cwd=p,capture_output=True)
            self.assertEqual(b.returncode,0,b.stderr.decode())
            r=subprocess.run([str(p/'test')],capture_output=True);self.assertEqual(r.returncode,0,r.stderr.decode())

if __name__=='__main__':unittest.main()
