#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void mp_pool2_nhwc_to_nchw_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=16*t2;t5<=16*t2+15;t5++) {
      lbv=0;
      ubv=63;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        d_input[-(2 * (t5 % 8)) + 16384 * t4 + 4 * t5 + 256 * t6] = ((indices[4096 * t4 + 64 * t5 + t6] == 0) ? d_output[4096 * t4 + 64 * t5 + t6] : 0.0f);;
        d_input[-(2 * (t5 % 8)) + 16384 * t4 + 4 * t5 + 256 * t6 + 1] = ((indices[4096 * t4 + 64 * t5 + t6] == 1) ? d_output[4096 * t4 + 64 * t5 + t6] : 0.0f);;
        d_input[-(2 * (t5 % 8)) + 16384 * t4 + 4 * t5 + 256 * t6 + 16] = ((indices[4096 * t4 + 64 * t5 + t6] == 2) ? d_output[4096 * t4 + 64 * t5 + t6] : 0.0f);;
        d_input[-(2 * (t5 % 8)) + 16384 * t4 + 4 * t5 + 256 * t6 + 17] = ((indices[4096 * t4 + 64 * t5 + t6] == 3) ? d_output[4096 * t4 + 64 * t5 + t6] : 0.0f);;
      }
    }
  }
}
}
