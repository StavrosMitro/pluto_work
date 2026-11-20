#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* FC1 forward + ReLU: bias seed, complete reduction, then SELECT.
 * Separate O (preactivation) and R (ReLU result), no tiling/unrolling.
 */
float I[32][4096], W[4096][512], bias[512], O[32][512], R[32][512];
void forward_relu(void) {
#pragma scop

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=511;t2++) {
    O[t1][t2] = bias[t2];;
    for (t4=0;t4<=4095;t4++) {
      O[t1][t2] += (I[t1][t4] * W[t4][t2]);;
    }
    R[t1][t2] = ((O[t1][t2] > 0.0f) ? O[t1][t2] : 0.0f);;
  }
}

#pragma endscop
}
