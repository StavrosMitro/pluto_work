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

  int t1, t2, t3, t4, t5, t6, t7, t8, t9;
 register int lbv, ubv;
for (t1=0;t1<=255;t1++) {
  for (t3=32*t1;t3<=32*t1+31;t3++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      indices[32 * t3 + t4] = 0;;
      output[32 * t3 + t4] = input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4];;
      indices[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 1] > output[32 * t3 + t4]) ? 1 : indices[32 * t3 + t4]);;
      output[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 1] > output[32 * t3 + t4]) ? input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 1] : output[32 * t3 + t4]);;
      indices[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 32] > output[32 * t3 + t4]) ? 2 : indices[32 * t3 + t4]);;
      output[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 32] > output[32 * t3 + t4]) ? input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 32] : output[32 * t3 + t4]);;
      indices[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 33] > output[32 * t3 + t4]) ? 3 : indices[32 * t3 + t4]);;
      output[32 * t3 + t4] = ((input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 33] > output[32 * t3 + t4]) ? input[-(2 * (t3 % 16) + 124 * (t3 % 256)) + 128 * t3 + 1024 * t4 + 33] : output[32 * t3 + t4]);;
    }
  }
}
}
