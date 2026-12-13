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
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    inv[t4] = (1.0f / sqrtf(variance[t4] + 1.0e-5f));;
    dxnorm[0][t4] = (d_output[0][t4] * gamma[t4]);;
    S2[t4] = 0.0f;;
    S2[t4] += (dxnorm[0][t4] * x_norm[0][t4]);;
    S1[t4] = 0.0f;;
    S1[t4] += dxnorm[0][t4];;
    d_beta[t4] = 0.0f;;
    d_beta[t4] += d_output[0][t4];;
    d_gamma[t4] = 0.0f;;
    d_gamma[t4] += (x_norm[0][t4] * d_output[0][t4]);;
  }
  for (t3=1;t3<=30;t3++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      dxnorm[t3][t4] = (d_output[t3][t4] * gamma[t4]);;
      S2[t4] += (dxnorm[t3][t4] * x_norm[t3][t4]);;
      S1[t4] += dxnorm[t3][t4];;
      d_beta[t4] += d_output[t3][t4];;
      d_gamma[t4] += (x_norm[t3][t4] * d_output[t3][t4]);;
    }
  }
  lbv=32*t1;
  ubv=32*t1+31;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    dxnorm[31][t4] = (d_output[31][t4] * gamma[t4]);;
    S2[t4] += (dxnorm[31][t4] * x_norm[31][t4]);;
    S1[t4] += dxnorm[31][t4];;
    d_input[0][t4] = (inv[t4] * (dxnorm[0][t4] - ((S1[t4] + (x_norm[0][t4] * S2[t4])) * (1.0f / (32 * 1)))));;
    d_beta[t4] += d_output[31][t4];;
    d_gamma[t4] += (x_norm[31][t4] * d_output[31][t4]);;
  }
  for (t3=32;t3<=62;t3++) {
    lbv=32*t1;
    ubv=32*t1+31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      d_input[(t3-31)][t4] = (inv[t4] * (dxnorm[(t3-31)][t4] - ((S1[t4] + (x_norm[(t3-31)][t4] * S2[t4])) * (1.0f / (32 * 1)))));;
    }
  }
}
}
