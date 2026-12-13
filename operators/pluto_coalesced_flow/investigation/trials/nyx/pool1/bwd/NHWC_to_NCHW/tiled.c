#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=32*t1;t3<=32*t1+31;t3++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      d_input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4] = ((indices[32 * t3 + t4] == 0) ? d_output[32 * t3 + t4] : 0.0f);;
      d_input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 1] = ((indices[32 * t3 + t4] == 1) ? d_output[32 * t3 + t4] : 0.0f);;
      d_input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 32] = ((indices[32 * t3 + t4] == 2) ? d_output[32 * t3 + t4] : 0.0f);;
      d_input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 33] = ((indices[32 * t3 + t4] == 3) ? d_output[32 * t3 + t4] : 0.0f);;
    }
  }
}
}
