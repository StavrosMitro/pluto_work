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
  int prior_prior_t1, prior_prior_t2, prior_prior_t3, prior_prior_t4, prior_prior_t5, prior_prior_t6, prior_prior_t7, prior_prior_t8, prior_prior_t9, prior_prior_t10, prior_prior_t11, prior_prior_t12, prior_prior_t13, prior_prior_t14, prior_prior_t15, prior_prior_t16, prior_prior_t17, prior_prior_t18, prior_prior_t19, prior_prior_t20, prior_prior_t21, prior_prior_t22;
 register int prior_prior_lbv, prior_prior_ubv;
  int prior_t1, prior_t2, prior_t3, prior_t4, prior_t5, prior_t6, prior_t7;
 register int prior_lbv, prior_ubv;
#pragma scop





for (prior_t1=0;prior_t1<=31;prior_t1++) {
  for (prior_t2=0;prior_t2<=63;prior_t2++) {
    for (prior_t3=0;prior_t3<=285;prior_t3++) {
      O[prior_t1][prior_t2][prior_t3] = bias[prior_t2];;
      for (prior_t4=0;prior_t4<=63;prior_t4++) {
        for (prior_t5=2*prior_t4;prior_t5<=2*prior_t4+2;prior_t5++) {
          for (prior_t6=0;prior_t6<=2;prior_t6++) {
            O[prior_t1][prior_t2][prior_t3] += (I[prior_t1][prior_t4][-36 * prior_t4 + 18 * prior_t5 + prior_t6 + prior_t3] * W[prior_t2][prior_t4][-2 * prior_t4 + prior_t5][prior_t6]);;
          }
        }
      }
      R[prior_t1][prior_t2][prior_t3] = ((O[prior_t1][prior_t2][prior_t3] > 0.0f) ? O[prior_t1][prior_t2][prior_t3] : 0.0f);;
      if (prior_t3%18 <= 15) {
        prior_t4 = floord(prior_t3+1134,18);
        D[prior_t1][prior_t2][(prior_t4-63)][(prior_t3-18*prior_t4+1134)] = R[prior_t1][prior_t2][18 * (prior_t4-63) + (prior_t3-18*prior_t4+1134)];;
      }
    }
    for (prior_t3=286;prior_t3<=287;prior_t3++) {
      O[prior_t1][prior_t2][prior_t3] = bias[prior_t2];;
      for (prior_t4=0;prior_t4<=63;prior_t4++) {
        for (prior_t5=2*prior_t4;prior_t5<=2*prior_t4+2;prior_t5++) {
          for (prior_t6=0;prior_t6<=2;prior_t6++) {
            O[prior_t1][prior_t2][prior_t3] += (I[prior_t1][prior_t4][-36 * prior_t4 + 18 * prior_t5 + prior_t6 + prior_t3] * W[prior_t2][prior_t4][-2 * prior_t4 + prior_t5][prior_t6]);;
          }
        }
      }
      R[prior_t1][prior_t2][prior_t3] = ((O[prior_t1][prior_t2][prior_t3] > 0.0f) ? O[prior_t1][prior_t2][prior_t3] : 0.0f);;
    }
  }
}


#pragma endscop
}
