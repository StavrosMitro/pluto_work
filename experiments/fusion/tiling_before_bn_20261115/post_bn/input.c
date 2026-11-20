#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];
float bn_mean[32],bn_var[32],bn_gamma[32],bn_beta[32],bn_running_mean[32],bn_running_var[32];
float bn_sum[32],bn_sqsum[32],bn_invstd[32][32],Xnorm[32][32][32][32],Y[32][32][32][32];
void forward_relu_bn(void) {
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14;
 register int prior_lbv, prior_ubv;
#pragma scop



for (prior_t1=0;prior_t1<=1;prior_t1++) {
  for (prior_t2=0;prior_t2<=3;prior_t2++) {
    for (prior_t7=16*prior_t1;prior_t7<=16*prior_t1+15;prior_t7++) {
      for (prior_t8=8*prior_t2;prior_t8<=8*prior_t2+7;prior_t8++) {
        for (prior_t9=0;prior_t9<=31;prior_t9++) {
          for (prior_t10=0;prior_t10<=31;prior_t10++) {
            O[prior_t7][prior_t8][prior_t9][prior_t10] = bias[prior_t10];;
            for (prior_t12=0;prior_t12<=2;prior_t12++) {
              for (prior_t13=0;prior_t13<=2;prior_t13++) {
                for (prior_t14=0;prior_t14<=31;prior_t14++) {
                  O[prior_t7][prior_t8][prior_t9][prior_t10] += (I[prior_t7][prior_t8 + prior_t12][prior_t9 + prior_t13][prior_t14] * W[prior_t12][prior_t13][prior_t14][prior_t10]);;
                }
              }
            }
            R[prior_t7][prior_t8][prior_t9][prior_t10] = ((O[prior_t7][prior_t8][prior_t9][prior_t10] > 0.0f) ? O[prior_t7][prior_t8][prior_t9][prior_t10] : 0.0f);;
          }
        }
      }
    }
  }
}

for(int k=0;k<32;k++)
  bn_sum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        bn_sum[k]+=R[n][y][x][k];
for(int k=0;k<32;k++)
  bn_mean[k]=bn_sum[k]*(1.0f/32768);
for(int k=0;k<32;k++)
  bn_sqsum[k]=0.0f;
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        bn_sqsum[k]+=(R[n][y][x][k]-bn_mean[k])*(R[n][y][x][k]-bn_mean[k]);
for(int k=0;k<32;k++)
  bn_var[k]=bn_sqsum[k]*(1.0f/32768);
for(int k=0;k<32;k++) {
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float)32768/((float)32768-1.0f)));
}
for(int n=0;n<32;n++)
  for(int k=0;k<32;k++)
    bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
for(int n=0;n<32;n++)
  for(int y=0;y<32;y++)
    for(int x=0;x<32;x++)
      for(int k=0;k<32;k++)
        { Xnorm[n][y][x][k]=(R[n][y][x][k]-bn_mean[k])*bn_invstd[n][k];
Y[n][y][x][k]=bn_gamma[k]*Xnorm[n][y][x][k]+bn_beta[k]; }

#pragma endscop
}
