#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool1_nchw_to_nhwc_batch32(
    const float input[restrict 1048576],
    float output[restrict 262144],
    int indices[restrict 262144])
{
    int n, c, out_y, out_x;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=15;t6++) {
    for (t7=0;t7<=15;t7++) {
      lbv=0;
      ubv=31;
#pragma ivdep
#pragma vector always
      for (t8=lbv;t8<=ubv;t8++) {
        output[8192 * t5 + 512 * t6 + 32 * t7 + t8] = input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8];;
        indices[8192 * t5 + 512 * t6 + 32 * t7 + t8] = 0;;
        indices[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 1] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? 1 : indices[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
        output[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 1] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 1] : output[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
        indices[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 32] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? 2 : indices[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
        output[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 32] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 32] : output[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
        indices[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 33] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? 3 : indices[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
        output[8192 * t5 + 512 * t6 + 32 * t7 + t8] = ((input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 33] > output[8192 * t5 + 512 * t6 + 32 * t7 + t8]) ? input[32768 * t5 + 64 * t6 + 2 * t7 + 1024 * t8 + 33] : output[8192 * t5 + 512 * t6 + 32 * t7 + t8]);;
      }
    }
  }
}
}
