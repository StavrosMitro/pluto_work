#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

void mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576]) {
    /* Full 2x2 coverage: the separate zero pass is redundant. */
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    for (t5=0;t5<=15;t5++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        d_input[-(1984 * (t4 % 16)) + 2048 * t4 + 2 * t5 + 1024 * t6] = ((indices[512 * t4 + 32 * t5 + t6] == 0) ? d_output[512 * t4 + 32 * t5 + t6] : 0.0f);;
        d_input[-(1984 * (t4 % 16)) + 2048 * t4 + 2 * t5 + 1024 * t6 + 1] = ((indices[512 * t4 + 32 * t5 + t6] == 1) ? d_output[512 * t4 + 32 * t5 + t6] : 0.0f);;
        d_input[-(1984 * (t4 % 16)) + 2048 * t4 + 2 * t5 + 1024 * t6 + 32] = ((indices[512 * t4 + 32 * t5 + t6] == 2) ? d_output[512 * t4 + 32 * t5 + t6] : 0.0f);;
        d_input[-(1984 * (t4 % 16)) + 2048 * t4 + 2 * t5 + 1024 * t6 + 33] = ((indices[512 * t4 + 32 * t5 + t6] == 3) ? d_output[512 * t4 + 32 * t5 + t6] : 0.0f);;
      }
    }
  }
}
}
