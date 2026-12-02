#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
void mp_pool2_nhwc_to_nchw_backward_batch32(const float d_output[restrict 131072], const int indices[restrict 131072], float d_input[restrict 524288])
{
  #pragma scop
  for (int t5 = 0; t5 <= 31; t5++)
  {
    for (int t6 = 0; t6 <= 7; t6++)
    {
      for (int t7 = 0; t7 <= 7; t7++)
      {
        #pragma ivdep
        #pragma vector always
        for (int t8 = 0; t8 <= 63; t8++)
        {
          d_input[(((16384 * t5) + (32 * t6)) + (2 * t7)) + (256 * t8)] = (indices[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8] == 0) ? (d_output[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((16384 * t5) + (32 * t6)) + (2 * t7)) + (256 * t8)) + 1] = (indices[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8] == 1) ? (d_output[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((16384 * t5) + (32 * t6)) + (2 * t7)) + (256 * t8)) + 16] = (indices[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8] == 2) ? (d_output[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((16384 * t5) + (32 * t6)) + (2 * t7)) + (256 * t8)) + 17] = (indices[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8] == 3) ? (d_output[(((4096 * t5) + (512 * t6)) + (64 * t7)) + t8]) : (0.0f);
          ;
        }

      }

    }

  }

  #pragma endscop
}


