#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

#define N 32
#define C 512
#define S 1
#define M (N * S)

void kernel(const float d_output[restrict N][C], const float x_norm[restrict N][C],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict N][C], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict N][C],
            float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t6=lbv;t6<=ubv;t6++) {
    inv[t6] = (1.0f / sqrtf(variance[t6] + 1.0e-5f));;
    dxnorm[0][t6] = (d_output[0][t6] * gamma[t6]);;
    S2[t6] = 0.0f;;
    S2[t6] += (dxnorm[0][t6] * x_norm[0][t6]);;
    S1[t6] = 0.0f;;
    S1[t6] += dxnorm[0][t6];;
    d_beta[t6] = 0.0f;;
    d_beta[t6] += d_output[0][t6];;
    d_gamma[t6] = 0.0f;;
    d_gamma[t6] += (x_norm[0][t6] * d_output[0][t6]);;
  }
  for (t5=1;t5<=30;t5++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t6=lbv;t6<=ubv;t6++) {
      dxnorm[t5][t6] = (d_output[t5][t6] * gamma[t6]);;
      S2[t6] += (dxnorm[t5][t6] * x_norm[t5][t6]);;
      S1[t6] += dxnorm[t5][t6];;
      d_beta[t6] += d_output[t5][t6];;
      d_gamma[t6] += (x_norm[t5][t6] * d_output[t5][t6]);;
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t6=lbv;t6<=ubv;t6++) {
    dxnorm[31][t6] = (d_output[31][t6] * gamma[t6]);;
    S2[t6] += (dxnorm[31][t6] * x_norm[31][t6]);;
    S1[t6] += dxnorm[31][t6];;
    d_input[0][t6] = (inv[t6] * (dxnorm[0][t6] - ((S1[t6] + (x_norm[0][t6] * S2[t6])) * (1.0f / (32 * 1)))));;
    d_beta[t6] += d_output[31][t6];;
    d_gamma[t6] += (x_norm[31][t6] * d_output[31][t6]);;
  }
  for (t5=32;t5<=62;t5++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t6=lbv;t6<=ubv;t6++) {
      d_input[(t5-31)][t6] = (inv[t6] * (dxnorm[(t5-31)][t6] - ((S1[t6] + (x_norm[(t5-31)][t6] * S2[t6])) * (1.0f / (32 * 1)))));;
    }
  }
}
}
