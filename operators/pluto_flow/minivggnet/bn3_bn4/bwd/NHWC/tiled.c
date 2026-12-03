#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

#define N 32
#define C 64
#define S 256
#define M (N * S)

void kernel(const float d_output[restrict N][S][C], const float x_norm[restrict N][S][C],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict N][S][C], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict N][S][C],
            float inv[restrict C])
{
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=7;t2++) {
    if (t2 == 0) {
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        inv[t5] = (1.0f / sqrtf(variance[t5] + 1.0e-5f));;
        dxnorm[0][0][t5] = (d_output[0][0][t5] * gamma[t5]);;
        S2[t5] = 0.0f;;
        S2[t5] += (dxnorm[0][0][t5] * x_norm[0][0][t5]);;
        S1[t5] = 0.0f;;
        S1[t5] += dxnorm[0][0][t5];;
        d_beta[t5] = 0.0f;;
        d_beta[t5] += d_output[0][0][t5];;
        d_gamma[t5] = 0.0f;;
        d_gamma[t5] += (x_norm[0][0][t5] * d_output[0][0][t5]);;
      }
      for (t4=1;t4<=255;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          dxnorm[0][t4][t5] = (d_output[0][t4][t5] * gamma[t5]);;
          S2[t5] += (dxnorm[0][t4][t5] * x_norm[0][t4][t5]);;
          S1[t5] += dxnorm[0][t4][t5];;
          d_beta[t5] += d_output[0][t4][t5];;
          d_gamma[t5] += (x_norm[0][t4][t5] * d_output[0][t4][t5]);;
        }
      }
    }
    for (t3=max(1,8*t2);t3<=min(30,8*t2+7);t3++) {
      for (t4=0;t4<=255;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          dxnorm[t3][t4][t5] = (d_output[t3][t4][t5] * gamma[t5]);;
          S2[t5] += (dxnorm[t3][t4][t5] * x_norm[t3][t4][t5]);;
          S1[t5] += dxnorm[t3][t4][t5];;
          d_beta[t5] += d_output[t3][t4][t5];;
          d_gamma[t5] += (x_norm[t3][t4][t5] * d_output[t3][t4][t5]);;
        }
      }
    }
    for (t3=max(32,8*t2);t3<=min(62,8*t2+7);t3++) {
      for (t4=255;t4<=510;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          d_input[(t3-31)][(t4-255)][t5] = (inv[t5] * (dxnorm[(t3-31)][(t4-255)][t5] - ((S1[t5] + (x_norm[(t3-31)][(t4-255)][t5] * S2[t5])) * (1.0f / (32 * 256)))));;
        }
      }
    }
    if (t2 == 3) {
      for (t4=0;t4<=254;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          dxnorm[31][t4][t5] = (d_output[31][t4][t5] * gamma[t5]);;
          S2[t5] += (dxnorm[31][t4][t5] * x_norm[31][t4][t5]);;
          S1[t5] += dxnorm[31][t4][t5];;
          d_beta[t5] += d_output[31][t4][t5];;
          d_gamma[t5] += (x_norm[31][t4][t5] * d_output[31][t4][t5]);;
        }
      }
      lbv=32*t1;
      ubv=32*t1+31;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        dxnorm[31][255][t5] = (d_output[31][255][t5] * gamma[t5]);;
        S2[t5] += (dxnorm[31][255][t5] * x_norm[31][255][t5]);;
        S1[t5] += dxnorm[31][255][t5];;
        d_input[0][0][t5] = (inv[t5] * (dxnorm[0][0][t5] - ((S1[t5] + (x_norm[0][0][t5] * S2[t5])) * (1.0f / (32 * 256)))));;
        d_beta[t5] += d_output[31][255][t5];;
        d_gamma[t5] += (x_norm[31][255][t5] * d_output[31][255][t5]);;
      }
      for (t4=256;t4<=510;t4++) {
        lbv=32*t1;
        ubv=32*t1+31;
#pragma ivdep
#pragma vector always
        for (t5=lbv;t5<=ubv;t5++) {
          d_input[0][(t4-255)][t5] = (inv[t5] * (dxnorm[0][(t4-255)][t5] - ((S1[t5] + (x_norm[0][(t4-255)][t5] * S2[t5])) * (1.0f / (32 * 256)))));;
        }
      }
    }
  }
}
}
