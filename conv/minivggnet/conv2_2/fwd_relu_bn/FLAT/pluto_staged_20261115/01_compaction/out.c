#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Standalone forward+ReLU, FP32 batch32 stride1 3x3 pad1.
 * Pre-padded inputs. Preserve raw O for the existing ReLU-backward contract.
 * FLAT R remains a stream (including guard columns); compaction is external.
 */
float I[32][64][326],W[64][64][3][3],bias[64],O[32][64][288],R[32][64][288];
float D[32][64][16][16];
void forward_relu_compact(void) {
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7, prior_t8, prior_t9, prior_t10, prior_t11, prior_t12, prior_t13, prior_t14, prior_t15, prior_t16, prior_t17, prior_t18, prior_t19, prior_t20, prior_t21, prior_t22;
 register int prior_lbv, prior_ubv;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=63;t2++) {
    for (t3=0;t3<=285;t3++) {
      O[t1][t2][t3] = bias[t2];;
      for (t4=0;t4<=63;t4++) {
        for (t5=2*t4;t5<=2*t4+2;t5++) {
          for (t6=0;t6<=2;t6++) {
            O[t1][t2][t3] += (I[t1][t4][-36 * t4 + 18 * t5 + t6 + t3] * W[t2][t4][-2 * t4 + t5][t6]);;
          }
        }
      }
      R[t1][t2][t3] = ((O[t1][t2][t3] > 0.0f) ? O[t1][t2][t3] : 0.0f);;
      if (t3%18 <= 15) {
        t4 = floord(t3+1134,18);
        D[t1][t2][(t4-63)][(t3-18*t4+1134)] = R[t1][t2][18 * (t4-63) + (t3-18*t4+1134)];;
      }
    }
    for (t3=286;t3<=287;t3++) {
      O[t1][t2][t3] = bias[t2];;
      for (t4=0;t4<=63;t4++) {
        for (t5=2*t4;t5<=2*t4+2;t5++) {
          for (t6=0;t6<=2;t6++) {
            O[t1][t2][t3] += (I[t1][t4][-36 * t4 + 18 * t5 + t6 + t3] * W[t2][t4][-2 * t4 + t5][t6]);;
          }
        }
      }
      R[t1][t2][t3] = ((O[t1][t2][t3] > 0.0f) ? O[t1][t2][t3] : 0.0f);;
    }
  }
}
}
