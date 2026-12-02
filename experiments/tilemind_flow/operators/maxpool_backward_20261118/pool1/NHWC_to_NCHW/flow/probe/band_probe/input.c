#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
void mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144], const int indices[restrict 262144], float d_input[restrict 1048576])
{
  #pragma scop
  for (int t5 = 0; t5 <= 31; t5++)
  {
    for (int t6 = 0; t6 <= 15; t6++)
    {
      for (int t7 = 0; t7 <= 15; t7++)
      {
        #pragma ivdep
        #pragma vector always
        for (int t8 = 0; t8 <= 31; t8++)
        {
          d_input[(((32768 * t5) + (64 * t6)) + (2 * t7)) + (1024 * t8)] = (indices[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8] == 0) ? (d_output[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((32768 * t5) + (64 * t6)) + (2 * t7)) + (1024 * t8)) + 1] = (indices[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8] == 1) ? (d_output[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((32768 * t5) + (64 * t6)) + (2 * t7)) + (1024 * t8)) + 32] = (indices[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8] == 2) ? (d_output[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8]) : (0.0f);
          ;
          d_input[((((32768 * t5) + (64 * t6)) + (2 * t7)) + (1024 * t8)) + 33] = (indices[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8] == 3) ? (d_output[(((8192 * t5) + (512 * t6)) + (32 * t7)) + t8]) : (0.0f);
          ;
        }

      }

    }

  }

  #pragma endscop
}


