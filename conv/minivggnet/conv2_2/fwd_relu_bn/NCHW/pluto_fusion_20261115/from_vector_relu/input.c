/* Actual prior fused forward+ReLU output, then training BN in one SCoP.
 * FC1 uses BN5 over batch only, S=1; convolutions use spatial BN.
 * No tiling, unrolling or RVV generation. All intermediate outputs retained.
 */
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][18][18],W[64][64][3][3],bias[64],O[32][64][16][16],R[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_bn(void) {

  int orig_t1, orig_t2, orig_t3, orig_t4, orig_t5, orig_t6, orig_t7, orig_t8, orig_t9, orig_t10, orig_t11, orig_t12, orig_t13, orig_t14, orig_t15, orig_t16, orig_t17, orig_t18, orig_t19, orig_t20, orig_t21, orig_t22, orig_t23, orig_t24, orig_t25, orig_t26, orig_t27, orig_t28;
 register int orig_lbv, orig_ubv;

#pragma scop
for (orig_t15=0;orig_t15<=31;orig_t15++) {
  for (orig_t17=0;orig_t17<=63;orig_t17++) {
    for (orig_t19=0;orig_t19<=15;orig_t19++) {
      orig_lbv=0;
      orig_ubv=15;
#pragma ivdep
#pragma vector always
      for (orig_t27=orig_lbv;orig_t27<=orig_ubv;orig_t27++) {
        O[orig_t15][orig_t17][orig_t19][orig_t27] = bias[orig_t17];;
      }
      for (orig_t22=0;orig_t22<=63;orig_t22++) {
        for (orig_t24=2*orig_t22;orig_t24<=2*orig_t22+2;orig_t24++) {
          for (orig_t26=2*orig_t22+2*orig_t24;orig_t26<=2*orig_t22+2*orig_t24+2;orig_t26++) {
            orig_lbv=0;
            orig_ubv=15;
#pragma ivdep
#pragma vector always
            for (orig_t27=orig_lbv;orig_t27<=orig_ubv;orig_t27++) {
              O[orig_t15][orig_t17][orig_t19][orig_t27] += (I[orig_t15][orig_t22][orig_t19 - 2 * orig_t22 + orig_t24][orig_t27 - 2 * orig_t22 - 2 * orig_t24 + orig_t26] * W[orig_t17][orig_t22][-2 * orig_t22 + orig_t24][-2 * orig_t22 - 2 * orig_t24 + orig_t26]);;
            }
          }
        }
      }
      orig_lbv=0;
      orig_ubv=15;
#pragma ivdep
#pragma vector always
      for (orig_t27=orig_lbv;orig_t27<=orig_ubv;orig_t27++) {
        R[orig_t15][orig_t17][orig_t19][orig_t27] = ((O[orig_t15][orig_t17][orig_t19][orig_t27] > 0.0f) ? O[orig_t15][orig_t17][orig_t19][orig_t27] : 0.0f);;
      }
    }
  }
}

for(int k=0;k<64;k++) {
  bn_sum[k]=0.0f;
  for(int n=0;n<32;n++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        bn_sum[k]+=R[n][k][y][x];
  bn_mean[k]=bn_sum[k]*(1.0f/8192);
  bn_sqsum[k]=0.0f;
  for(int n=0;n<32;n++)
    for(int y=0;y<16;y++)
      for(int x=0;x<16;x++)
        bn_sqsum[k]+=(R[n][k][y][x]-bn_mean[k])*(R[n][k][y][x]-bn_mean[k]);
  bn_var[k]=bn_sqsum[k]*(1.0f/8192);
}
for(int k=0;k<64;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)8192/((float)8192-1.0f)));
}
for(int n=0;n<32;n++) for(int k=0;k<64;k++) {
 bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
  for(int y=0;y<16;y++)
    for(int x=0;x<16;x++)
      { Xnorm[n][k][y][x]=(R[n][k][y][x]-bn_mean[k])*bn_invstd[n][k];
Y[n][k][y][x]=bn_gamma[k]*Xnorm[n][k][y][x]+bn_beta[k]; }
}
#pragma endscop
}
