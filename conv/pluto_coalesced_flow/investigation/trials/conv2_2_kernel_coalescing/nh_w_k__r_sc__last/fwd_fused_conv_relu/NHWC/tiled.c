#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[512][16][64];
float R[512][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t6=32*t1;t6<=32*t1+31;t6++) {
    for (t7=0;t7<=15;t7++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] = bias[t10];;
        O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 0][t7 + 0 / 64][0 % 64] * W[0][0 / 64][0 % 64][t10]);;
      }
      for (t9=1;t9<=191;t9++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 0][t7 + t9 / 64][t9 % 64] * W[0][t9 / 64][t9 % 64][t10]);;
        }
      }
      for (t9=191;t9<=382;t9++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 1][t7 + (t9-191) / 64][(t9-191) % 64] * W[1][(t9-191) / 64][(t9-191) % 64][t10]);;
        }
      }
      for (t9=382;t9<=572;t9++) {
        lbv=0;
        ubv=63;
#pragma ivdep
#pragma vector always
        for (t10=lbv;t10<=ubv;t10++) {
          O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 2][t7 + (t9-382) / 64][(t9-382) % 64] * W[2][(t9-382) / 64][(t9-382) % 64][t10]);;
        }
      }
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t10=lbv;t10<=ubv;t10++) {
        O[t6][t7][t10] += (I[t6 / 16][(t6 % 16) + 2][t7 + 191 / 64][191 % 64] * W[2][191 / 64][191 % 64][t10]);;
        R[t6][t7][t10] = ((O[t6][t7][t10] > 0.0f) ? O[t6][t7][t10] : 0.0f);;
      }
    }
  }
}
}
