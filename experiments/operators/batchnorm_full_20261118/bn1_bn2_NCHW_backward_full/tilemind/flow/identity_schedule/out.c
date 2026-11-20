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
void kernel(const float d_output[restrict 32][32][1024],
            const float x_norm[restrict 32][32][1024],
            const float gamma[restrict 32], const float variance[restrict 32],
            float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32],
            float d_beta[restrict 32], float S1[restrict 32],
            float S2[restrict 32], float d_input[restrict 32][32][1024],
            float inv[restrict 32]) {
  int s1, s2, s3, s4, s5;
  register int l0, u0;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=1023;t4++) {
    dxnorm[0][t2][t4] = (d_output[0][t2][t4] * gamma[t2]);;
  }
  S2[t2] = 0.0f;;
  for (t4=0;t4<=1023;t4++) {
    S2[t2] += (dxnorm[0][t2][t4] * x_norm[0][t2][t4]);;
  }
  S1[t2] = 0.0f;;
  for (t4=0;t4<=1023;t4++) {
    S1[t2] += dxnorm[0][t2][t4];;
  }
  d_beta[t2] = 0.0f;;
  for (t4=0;t4<=1023;t4++) {
    d_beta[t2] += d_output[0][t2][t4];;
  }
  d_gamma[t2] = 0.0f;;
  for (t4=0;t4<=1023;t4++) {
    d_gamma[t2] += (x_norm[0][t2][t4] * d_output[0][t2][t4]);;
  }
  for (t4=1;t4<=29;t4++) {
    for (t6=0;t6<=1023;t6++) {
      dxnorm[t4][t2][t6] = (d_output[t4][t2][t6] * gamma[t2]);;
    }
    for (t6=0;t6<=1023;t6++) {
      S2[t2] += (dxnorm[t4][t2][t6] * x_norm[t4][t2][t6]);;
    }
    for (t6=0;t6<=1023;t6++) {
      S1[t2] += dxnorm[t4][t2][t6];;
    }
    for (t6=0;t6<=1023;t6++) {
      d_beta[t2] += d_output[t4][t2][t6];;
    }
    for (t6=0;t6<=1023;t6++) {
      d_gamma[t2] += (x_norm[t4][t2][t6] * d_output[t4][t2][t6]);;
    }
  }
  for (t4=0;t4<=1023;t4++) {
    dxnorm[30][t2][t4] = (d_output[30][t2][t4] * gamma[t2]);;
  }
  for (t4=0;t4<=1023;t4++) {
    S2[t2] += (dxnorm[30][t2][t4] * x_norm[30][t2][t4]);;
  }
  for (t4=0;t4<=1023;t4++) {
    S1[t2] += dxnorm[30][t2][t4];;
  }
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  for (t4=0;t4<=1023;t4++) {
    d_beta[t2] += d_output[30][t2][t4];;
  }
  for (t4=0;t4<=1023;t4++) {
    d_gamma[t2] += (x_norm[30][t2][t4] * d_output[30][t2][t4]);;
  }
  for (t4=0;t4<=1023;t4++) {
    dxnorm[31][t2][t4] = (d_output[31][t2][t4] * gamma[t2]);;
  }
  for (t4=0;t4<=1023;t4++) {
    S2[t2] += (dxnorm[31][t2][t4] * x_norm[31][t2][t4]);;
  }
  for (t4=0;t4<=1023;t4++) {
    S1[t2] += dxnorm[31][t2][t4];;
  }
  for (t4=0;t4<=1023;t4++) {
    d_input[0][t2][t4] = (inv[t2] * (dxnorm[0][t2][t4] - ((S1[t2] + (x_norm[0][t2][t4] * S2[t2])) / ((float) 32768))));;
  }
  inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  for (t4=0;t4<=1023;t4++) {
    d_beta[t2] += d_output[31][t2][t4];;
  }
  for (t4=0;t4<=1023;t4++) {
    d_gamma[t2] += (x_norm[31][t2][t4] * d_output[31][t2][t4]);;
  }
  for (t4=32;t4<=61;t4++) {
    for (t6=0;t6<=1023;t6++) {
      d_input[t4 - 31][t2][t6] = (inv[t2] * (dxnorm[t4 - 31][t2][t6] - ((S1[t2] + (x_norm[t4 - 31][t2][t6] * S2[t2])) / ((float) 32768))));;
    }
    inv[t2] = (1.0f / sqrtf(variance[t2] + 0.00001));;
  }
  for (t4=0;t4<=1023;t4++) {
    d_input[31][t2][t4] = (inv[t2] * (dxnorm[31][t2][t4] - ((S1[t2] + (x_norm[31][t2][t4] * S2[t2])) / ((float) 32768))));;
  }
}
}
