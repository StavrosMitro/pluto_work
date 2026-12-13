#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_1, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][32];
float W[3][3][32][64];
float bias[64];
float O[32][256][64];
float R[32][256][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t6=0;t6<=31;t6++) {
  for (t7=0;t7<=255;t7++) {
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t10=lbv;t10<=ubv;t10++) {
      O[t6][t7][t10] = bias[t10];;
      O[t6][t7][t10] += (I[t6][0 + t7 / 16][(t7 % 16) + 0 / 32][0 % 32] * W[0][0 / 32][0 % 32][t10]);;
    }
    for (t9=1;t9<=95;t9++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] += (I[t6][0 + t7 / 16][(t7 % 16) + t9 / 32][t9 % 32] * W[0][t9 / 32][t9 % 32][t10]);;
      }
    }
    for (t9=95;t9<=190;t9++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] += (I[t6][1 + t7 / 16][(t7 % 16) + (t9-95) / 32][(t9-95) % 32] * W[1][(t9-95) / 32][(t9-95) % 32][t10]);;
      }
    }
    for (t9=190;t9<=284;t9++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] += (I[t6][2 + t7 / 16][(t7 % 16) + (t9-190) / 32][(t9-190) % 32] * W[2][(t9-190) / 32][(t9-190) % 32][t10]);;
      }
    }
    lbv=0;
    ubv=63;
#pragma ivdep
#pragma vector always
    for (t10=lbv;t10<=ubv;t10++) {
      O[t6][t7][t10] += (I[t6][2 + t7 / 16][(t7 % 16) + 95 / 32][95 % 32] * W[2][95 / 32][95 % 32][t10]);;
      R[t6][t7][t10] = ((O[t6][t7][t10] > 0.0f) ? O[t6][t7][t10] : 0.0f);;
    }
  }
}
}
