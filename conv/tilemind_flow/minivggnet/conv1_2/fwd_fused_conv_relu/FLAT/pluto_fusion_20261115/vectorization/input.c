#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][32][1158],W[32][32][3][3],bias[32],O[32][32][1088],R[32][32][1088];
void forward_relu(void) {
#pragma scop

  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=31;t2++) {
    for (t3=0;t3<=1087;t3++) {
      O[t1][t2][t3] = bias[t2];;
      for (t4=0;t4<=31;t4++) {
        for (t5=2*t4;t5<=2*t4+2;t5++) {
          for (t6=2*t4+2*t5;t6<=2*t4+2*t5+2;t6++) {
            O[t1][t2][t3] += (I[t1][t4][t3 + 34 * (-2*t4+t5) + (-2*t4-2*t5+t6)] * W[t2][t4][(-2*t4+t5)][(-2*t4-2*t5+t6)]);;
          }
        }
      }
      R[t1][t2][t3] = ((O[t1][t2][t3] > 0.0f) ? O[t1][t2][t3] : 0.0f);;
    }
  }
}

#pragma endscop
}
