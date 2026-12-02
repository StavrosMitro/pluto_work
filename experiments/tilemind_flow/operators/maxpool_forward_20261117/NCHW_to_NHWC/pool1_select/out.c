#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <stddef.h>
#include <stdint.h>

void mp_op_forward_nchw_to_nhwc_pluto(
    const float *restrict input,
    float *restrict output,
    int32_t *restrict indices,
    int channels, int in_h, int in_w, int out_h, int out_w
) {
    int c, out_y, out_x;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t7=0;t7<=15;t7++) {
  for (t9=0;t9<=15;t9++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t11=lbv;t11<=ubv;t11++) {
      output[512 * t7 + 32 * t9 + t11] = max_val;;
      indices[512 * t7 + 32 * t9 + t11] = max_idx;;
    }
  }
}
}
