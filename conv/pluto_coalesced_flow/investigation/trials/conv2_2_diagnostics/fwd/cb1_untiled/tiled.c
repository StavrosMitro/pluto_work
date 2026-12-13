#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* conv2_2, batch 32, pre-padded NHWC input and RSCK weights. */
float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];
float R[32][16][16][64];

void forward_relu(void)
{
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        O[t2][t3][t4][t5] = bias[t5];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=15;t4++) {
      for (t5=0;t5<=63;t5++) {
        for (t6=0;t6<=2;t6++) {
          for (t8=0;t8<=2;t8++) {
            for (t10=0;t10<=63;t10++) {
              O[t2][t3][t4][t5] += (I[t2][t3 + t6][t4 + t8][t10] * W[t6][t8][t10][t5]);;
            }
          }
        }
      }
    }
  }
}
}
