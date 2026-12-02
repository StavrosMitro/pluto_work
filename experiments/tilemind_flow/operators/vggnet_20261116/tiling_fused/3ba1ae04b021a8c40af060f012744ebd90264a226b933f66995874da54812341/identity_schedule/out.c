#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][64][16][16];
float Y[32][64][16][16];
float Xnorm[32][64][16][16];
float DY[32][64][16][16];
float DX[32][64][16][16];
float DXnorm[32][64][16][16];
float bn_gamma[64];
float bn_beta[64];
float bn_mean[64];
float bn_var[64];
float running_mean[64];
float running_var[64];
float bn_sum[64];
float bn_sqsum[64];
float invstd[64];
float DG[64];
float DB[64];
float S1[64];
float S2[64];
void kernel(void){
  int s1, s2, s3, s4, s5;
 register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  invstd[t2] = (1.0f / sqrtf(running_var[t2] + 0.00001));;
  for (t4=0;t4<=15;t4++) {
    for (t6=0;t6<=31;t6++) {
      for (t8=0;t8<=15;t8++) {
        Y[t6][t2][t4][t8] = (((bn_gamma[t2] * (I[t6][t2][t4][t8] - running_mean[t2])) * invstd[t2]) + bn_beta[t2]);;
      }
    }
  }
}
}
