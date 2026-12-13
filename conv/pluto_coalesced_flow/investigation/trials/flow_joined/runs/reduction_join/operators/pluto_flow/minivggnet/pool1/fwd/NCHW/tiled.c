#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.
 * Same strict > and first-maximum rule as the supplied scalar.c.
 * Per-point state lives in the output slots so PET retains all statements.
 * This is executable scalar C, not a host model or RVV generator output. */
void mp_pool1_nchw_batch32(
    const float input[restrict 1048576],
    float output[restrict 262144],
    int indices[restrict 262144])
{
    int n, c, out_y, out_x;

  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=1;t2++) {
  for (t4=0;t4<=31;t4++) {
    for (t5=16*t2;t5<=16*t2+15;t5++) {
      lbv=0;
      ubv=255;
#pragma ivdep
#pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        output[8192 * t4 + 256 * t5 + t6] = input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6];;
        indices[8192 * t4 + 256 * t5 + t6] = 0;;
        indices[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 1] > output[8192 * t4 + 256 * t5 + t6]) ? 1 : indices[8192 * t4 + 256 * t5 + t6]);;
        output[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 1] > output[8192 * t4 + 256 * t5 + t6]) ? input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 1] : output[8192 * t4 + 256 * t5 + t6]);;
        indices[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 32] > output[8192 * t4 + 256 * t5 + t6]) ? 2 : indices[8192 * t4 + 256 * t5 + t6]);;
        output[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 32] > output[8192 * t4 + 256 * t5 + t6]) ? input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 32] : output[8192 * t4 + 256 * t5 + t6]);;
        indices[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 33] > output[8192 * t4 + 256 * t5 + t6]) ? 3 : indices[8192 * t4 + 256 * t5 + t6]);;
        output[8192 * t4 + 256 * t5 + t6] = ((input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 33] > output[8192 * t4 + 256 * t5 + t6]) ? input[-(2 * (t6 % 16)) + 32768 * t4 + 1024 * t5 + 4 * t6 + 33] : output[8192 * t4 + 256 * t5 + t6]);;
      }
    }
  }
}
}
