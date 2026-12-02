#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float weights[4096][512];
float velocity[4096][512];
float d_weights[4096][512];
float learning_rate;
void fc1_update_kernel(void)
{
  int k;
  int i;
  #pragma scop
  for (int t5 = 0; t5 <= 4095; t5++)
  {
    #pragma ivdep
    #pragma vector always
    for (int t7 = 0; t7 <= 511; t7++)
    {
      velocity[t5][t7] = (0.9f * velocity[t5][t7]) - (learning_rate * (d_weights[t5][t7] + (5e-4f * weights[t5][t7])));
      ;
      velocity[t5][t7] = (velocity[t5][t7] > 1.0f) ? (1.0f) : ((velocity[t5][t7] < (-1.0f)) ? (-1.0f) : (velocity[t5][t7]));
      ;
      weights[t5][t7] += velocity[t5][t7];
      ;
    }

  }

  #pragma endscop
}


