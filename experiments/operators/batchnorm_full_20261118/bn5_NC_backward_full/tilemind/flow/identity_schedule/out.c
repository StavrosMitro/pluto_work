#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

#include <math.h>
#include <stddef.h>
void kernel(const float d_output[restrict 32][512],
            const float x_norm[restrict 32][512],
            const float gamma[restrict 512], const float variance[restrict 512],
            float dxnorm[restrict 32][512], float d_gamma[restrict 512],
            float d_beta[restrict 512], float S1[restrict 512],
            float S2[restrict 512], float d_input[restrict 32][512],
            float inv[restrict 512]) {
  int s1, s2, s3, s4, s5;
  register int l0, u0;
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=511;t2++) {
  dxnorm[0][t2] = (d_output[0][t2] * gamma[t2]);;
  S2[t2] = 0.0f;;
  S2[t2] += (dxnorm[0][t2] * x_norm[0][t2]);;
  S1[t2] = 0.0f;;
  S1[t2] += dxnorm[0][t2];;
  d_beta[t2] = 0.0f;;
  d_beta[t2] += d_output[0][t2];;
  d_gamma[t2] = 0.0f;;
  d_gamma[t2] += (x_norm[0][t2] * d_output[0][t2]);;
  for (t4=1;t4<=29;t4++) {
    dxnorm[t4][t2] = (d_output[t4][t2] * gamma[t2]);;
    S2[t2] += (dxnorm[t4][t2] * x_norm[t4][t2]);;
    S1[t2] += dxnorm[t4][t2];;
    d_beta[t2] += d_output[t4][t2];;
    d_gamma[t2] += (x_norm[t4][t2] * d_output[t4][t2]);;
  }
  dxnorm[30][t2] = (d_output[30][t2] * gamma[t2]);;
  S2[t2] += (dxnorm[30][t2] * x_norm[30][t2]);;
  S1[t2] += dxnorm[30][t2];;
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  d_beta[t2] += d_output[30][t2];;
  d_gamma[t2] += (x_norm[30][t2] * d_output[30][t2]);;
  dxnorm[31][t2] = (d_output[31][t2] * gamma[t2]);;
  S2[t2] += (dxnorm[31][t2] * x_norm[31][t2]);;
  S1[t2] += dxnorm[31][t2];;
  d_input[0][t2] = (inv[t2] * (dxnorm[0][t2] - ((S1[t2] + (x_norm[0][t2] * S2[t2])) / ((float) 32))));;
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  d_beta[t2] += d_output[31][t2];;
  d_gamma[t2] += (x_norm[31][t2] * d_output[31][t2]);;
  for (t4=32;t4<=61;t4++) {
    d_input[t4 - 31][t2] = (inv[t2] * (dxnorm[t4 - 31][t2] - ((S1[t2] + (x_norm[t4 - 31][t2] * S2[t2])) / ((float) 32))));;
    inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  }
  d_input[31][t2] = (inv[t2] * (dxnorm[31][t2] - ((S1[t2] + (x_norm[31][t2] * S2[t2])) / ((float) 32))));;
}
}
