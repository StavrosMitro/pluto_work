#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>

float I[32][18][18][64], W[3][3][64][64], bias[64];
float bn_gamma[64], bn_beta[64];
float O[8192][64], R[8192][64], Y[8192][64], XN[8192][64];
float mean[64], variance[64], running_mean[64], running_var[64];
float sum[64], sq[64], inv[64];

void forward_block(void)
{
    {
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=15;t2++) {
    if (t2 == 0) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        sq[t3] = 0.0f;;
        for (t4=0;t4<=511;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
      }
    }
    if (t2 == 15) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        for (t4=7680;t4<=8190;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
        running_mean[t3] = (((1.0f - 0.1f) * running_mean[t3]) + (0.1f * mean[t3]));;
        sq[t3] += ((R[8191][t3] - mean[t3]) * (R[8191][t3] - mean[t3]));;
        variance[t3] = (sq[t3] * (1.0f / 8192));;
        inv[t3] = (1.0f / sqrtf(variance[t3] + 1.0e-5f));;
        running_var[t3] = (((1.0f - 0.1f) * running_var[t3]) + (0.1f * (variance[t3] * (((float) 8192) / (8192 - 1)))));;
      }
    }
    if ((t2 >= 1) && (t2 <= 14)) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        for (t4=512*t2;t4<=512*t2+511;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
      }
    }
  }
}
    }
    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

    {
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=1;t1++) {
  for (t2=0;t2<=15;t2++) {
    if (t2 == 0) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        sq[t3] = 0.0f;;
        for (t4=0;t4<=511;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
      }
    }
    if (t2 == 15) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        for (t4=7680;t4<=8190;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
        running_mean[t3] = (((1.0f - 0.1f) * running_mean[t3]) + (0.1f * mean[t3]));;
        sq[t3] += ((R[8191][t3] - mean[t3]) * (R[8191][t3] - mean[t3]));;
        variance[t3] = (sq[t3] * (1.0f / 8192));;
        inv[t3] = (1.0f / sqrtf(variance[t3] + 1.0e-5f));;
        running_var[t3] = (((1.0f - 0.1f) * running_var[t3]) + (0.1f * (variance[t3] * (((float) 8192) / (8192 - 1)))));;
      }
    }
    if ((t2 >= 1) && (t2 <= 14)) {
      for (t3=32*t1;t3<=32*t1+31;t3++) {
        for (t4=512*t2;t4<=512*t2+511;t4++) {
          sq[t3] += ((R[t4][t3] - mean[t3]) * (R[t4][t3] - mean[t3]));;
        }
      }
    }
  }
}
    }
    {
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=32*t1;t3<=32*t1+31;t3++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      XN[t3][t4] = ((R[t3][t4] - mean[t4]) * inv[t4]);;
      Y[t3][t4] = ((bn_gamma[t4] * XN[t3][t4]) + bn_beta[t4]);;
    }
  }
}
    }
}
