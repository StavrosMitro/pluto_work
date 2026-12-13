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
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=15;t2++) {
    for (t3=0;t3<=15;t3++) {
      for (t4=0;t4<=63;t4++) {
        O[t1][t2][t3][t4] = bias[t4];;
        for (t6=0;t6<=2;t6++) {
          for (t7=0;t7<=2;t7++) {
            for (t8=0;t8<=63;t8++) {
              O[t1][t2][t3][t4] += (I[t1][t2 + t6][t3 + t7][t8] * W[t6][t7][t8][t4]);;
            }
          }
        }
        R[t1][t2][t3][t4] = ((O[t1][t2][t3][t4] > 0.0f) ? O[t1][t2][t3][t4] : 0.0f);;
      }
    }
  }
}
}
