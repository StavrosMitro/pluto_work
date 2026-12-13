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
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=255;t2++) {
  for (t4=0;t4<=7;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t6=8*t4;t6<=8*t4+7;t6++) {
        O[t5][t6] = bias[t6];;
      }
    }
  }
}
for (t2=0;t2<=255;t2++) {
  for (t4=0;t4<=71;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      for (t6=8*t4;t6<=min(574,8*t4+7);t6++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t7=lbv;t7<=ubv;t7++) {
          O[t5][t7] += (I[t5 / 256][t5 / 16 - 16 * (t5 / 256) + t6 / 192][(t5 % 16) + t6 / 64 - 3 * (t6 / 192)][t6 % 64] * W[t6 / 192][t6 / 64 - 3 * (t6 / 192)][t6 % 64][t7]);;
        }
      }
    }
  }
}
for (t4=0;t4<=8;t4++) {
  for (t5=0;t5<=63;t5++) {
    for (t6=1016*t4;t6<=min(8191,1016*t4+1015);t6++) {
      sum[t5] = (((t6 >= 1 ? 0 : 1) ? 0.0f : sum[t5]) + (R[t6][t5] = (((O[t6][t5] += (I[t6 / 256][t6 / 16 - 16 * (t6 / 256) + 2][(t6 % 16) + 2][63] * W[2][2][63][t5])) > 0.0f) ? O[t6][t5] : 0.0f)));;
    }
  }
}
    }
    for (int k = 0; k < 64; ++k)
        mean[k] = sum[k] * (1.0f / 8192);

    {
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    running_mean[t4] = (((1.0f - 0.1f) * running_mean[t4]) + (0.1f * mean[t4]));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    sq[t4] = 0.0f;;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=8191;t4++) {
    lbv=32*t2;
    ubv=32*t2+31;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      sq[t5] += ((R[t4][t5] - mean[t5]) * (R[t4][t5] - mean[t5]));;
    }
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    variance[t4] = (sq[t4] * (1.0f / 8192));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    inv[t4] = (1.0f / sqrtf(variance[t4] + 1.0e-5f));;
  }
}
for (t2=0;t2<=1;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    running_var[t4] = (((1.0f - 0.1f) * running_var[t4]) + (0.1f * (variance[t4] * (((float) 8192) / (8192 - 1)))));;
  }
}
    }
    {
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t2=0;t2<=255;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      XN[t4][t5] = ((R[t4][t5] - mean[t5]) * inv[t5]);;
    }
  }
}
for (t2=0;t2<=255;t2++) {
  for (t4=32*t2;t4<=32*t2+31;t4++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t5=lbv;t5<=ubv;t5++) {
      Y[t4][t5] = ((bn_gamma[t5] * XN[t4][t5]) + bn_beta[t5]);;
    }
  }
}
    }
}
