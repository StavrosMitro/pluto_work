#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float D[32][64][16][16];
float bn_mean[64],bn_var[64],bn_gamma[64],bn_beta[64],bn_running_mean[64],bn_running_var[64];
float bn_sum[64],bn_sqsum[64],bn_invstd[32][64],Xnorm[32][64][16][16],Y[32][64][16][16];
void forward_relu_compact_bn(void) {
  int prior_prior_prior_t1, prior_prior_prior_t2, prior_prior_prior_t3, prior_prior_prior_t4, prior_prior_prior_t5, prior_prior_prior_t6, prior_prior_prior_t7, prior_prior_prior_t8, prior_prior_prior_t9, prior_prior_prior_t10, prior_prior_prior_t11, prior_prior_prior_t12, prior_prior_prior_t13, prior_prior_prior_t14, prior_prior_prior_t15, prior_prior_prior_t16, prior_prior_prior_t17, prior_prior_prior_t18, prior_prior_prior_t19, prior_prior_prior_t20, prior_prior_prior_t21, prior_prior_prior_t22;
 register int prior_prior_prior_lbv, prior_prior_prior_ubv;
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14, prior_t15, prior_t16, prior_t17, prior_t18, prior_t19, prior_t20, prior_t21, prior_t22;
 register int prior_lbv, prior_ubv;
#pragma scop







for (prior_t11=0;prior_t11<=31;prior_t11++) {
  for (prior_t13=0;prior_t13<=63;prior_t13++) {
    prior_lbv=0;
    prior_ubv=285;


    for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
      O[prior_t11][prior_t13][prior_t21] = bias[prior_t13];;
    }
    for (prior_t16=0;prior_t16<=63;prior_t16++) {
      for (prior_t18=2*prior_t16;prior_t18<=2*prior_t16+2;prior_t18++) {
        for (prior_t20=0;prior_t20<=2;prior_t20++) {
          prior_lbv=0;
          prior_ubv=285;


          for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
            O[prior_t11][prior_t13][prior_t21] += (I[prior_t11][prior_t16][prior_t21 - 36 * prior_t16 + 18 * prior_t18 + prior_t20] * W[prior_t13][prior_t16][-2 * prior_t16 + prior_t18][prior_t20]);;
          }
        }
      }
    }
    prior_lbv=0;
    prior_ubv=285;


    for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
      R[prior_t11][prior_t13][prior_t21] = ((O[prior_t11][prior_t13][prior_t21] > 0.0f) ? O[prior_t11][prior_t13][prior_t21] : 0.0f);;
    }
    prior_lbv=0;
    prior_ubv=285;


    for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
      D[prior_t11][prior_t13][prior_t21 / 18][prior_t21 % 18] = R[prior_t11][prior_t13][prior_t21];;
    }
    for (prior_t15=286;prior_t15<=287;prior_t15++) {
      O[prior_t11][prior_t13][prior_t15] = bias[prior_t13];;
      for (prior_t17=0;prior_t17<=63;prior_t17++) {
        for (prior_t19=2*prior_t17;prior_t19<=2*prior_t17+2;prior_t19++) {
          for (prior_t21=0;prior_t21<=2;prior_t21++) {
            O[prior_t11][prior_t13][prior_t15] += (I[prior_t11][prior_t17][prior_t15 - 36 * prior_t17 + 18 * prior_t19 + prior_t21] * W[prior_t13][prior_t17][-2 * prior_t17 + prior_t19][prior_t21]);;
          }
        }
      }
      R[prior_t11][prior_t13][prior_t15] = ((O[prior_t11][prior_t13][prior_t15] > 0.0f) ? O[prior_t11][prior_t13][prior_t15] : 0.0f);;
    }
  }
}

for(int k=0;k<64;k++) {
 bn_sum[k]=0.0f;
 for(int n=0;n<32;n++) for(int y=0;y<16;y++) for(int x=0;x<16;x++)
  bn_sum[k]+=D[n][k][y][x];
 bn_mean[k]=bn_sum[k]*(1.0f/8192);
 bn_sqsum[k]=0.0f;
 for(int n=0;n<32;n++) for(int y=0;y<16;y++) for(int x=0;x<16;x++)
  bn_sqsum[k]+=(D[n][k][y][x]-bn_mean[k])*(D[n][k][y][x]-bn_mean[k]);
 bn_var[k]=bn_sqsum[k]*(1.0f/8192);
}
for(int k=0;k<64;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)8192/((float)8192-1.0f)));
}
for(int n=0;n<32;n++) for(int k=0;k<64;k++) {
 bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
 for(int y=0;y<16;y++) for(int x=0;x<16;x++) {
  Xnorm[n][k][y][x]=(D[n][k][y][x]-bn_mean[k])*bn_invstd[n][k];
  Y[n][k][y][x]=bn_gamma[k]*Xnorm[n][k][y][x]+bn_beta[k];
 }
}

#pragma endscop
}
