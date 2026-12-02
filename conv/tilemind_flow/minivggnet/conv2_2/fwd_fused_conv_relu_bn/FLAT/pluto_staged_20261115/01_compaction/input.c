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
#pragma scop



for (prior_t11=0;prior_t11<=31;prior_t11++) {
  for (prior_t13=0;prior_t13<=63;prior_t13++) {
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
      O[prior_t11][prior_t13][prior_t21] = bias[prior_t13];;
    }
    for (prior_t16=0;prior_t16<=63;prior_t16++) {
      for (prior_t18=2*prior_t16;prior_t18<=2*prior_t16+2;prior_t18++) {
        for (prior_t20=0;prior_t20<=2;prior_t20++) {
          prior_lbv=0;
          prior_ubv=287;


          for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
            O[prior_t11][prior_t13][prior_t21] += (I[prior_t11][prior_t16][prior_t21 - 36 * prior_t16 + 18 * prior_t18 + prior_t20] * W[prior_t13][prior_t16][-2 * prior_t16 + prior_t18][prior_t20]);;
          }
        }
      }
    }
    prior_lbv=0;
    prior_ubv=287;


    for (prior_t21=prior_lbv;prior_t21<=prior_ubv;prior_t21++) {
      R[prior_t11][prior_t13][prior_t21] = ((O[prior_t11][prior_t13][prior_t21] > 0.0f) ? O[prior_t11][prior_t13][prior_t21] : 0.0f);;
    }
  }
}

for(int n=0;n<32;n++) for(int k=0;k<64;k++)
 for(int y=0;y<16;y++) for(int x=0;x<16;x++)
  D[n][k][y][x]=R[n][k][y*18+x];

#pragma endscop
}
