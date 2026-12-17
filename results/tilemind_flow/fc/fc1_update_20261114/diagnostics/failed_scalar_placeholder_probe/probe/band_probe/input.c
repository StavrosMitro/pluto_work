#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float weights[4096][512];
float velocity[4096][512];
float d_weights[4096][512];
float learning_rate;
float input[32][4096];
float d_output[32][512];
void fc1_dweights_update_kernel(void)
{
  int k;
  int i;
  int p;
  #pragma scop
  for (int t7 = 0; t7 <= 4095; t7++)
  {
    #pragma tilemind vector
    for (int t9 = 0; t9 <= 511; t9++)
    {
      for (int t11 = 0; t11 <= 31; t11++)
      {
        d_weights[t7][t9] += d_output[t11][t9] * input[t11][t7];
        ;
      }

      velocity[t7][t9] = (0.9f * velocity[t7][t9]) - (learning_rate * (d_weights[t7][t9] + (5e-4f * weights[t7][t9])));
      ;
      velocity[t7][t9] = (velocity[t7][t9] > 1.0f) ? (1.0f) : ((velocity[t7][t9] < (-1.0f)) ? (-1.0f) : (velocity[t7][t9]));
      ;
      weights[t7][t9] += velocity[t7][t9];
      ;
    }

  }

  #pragma endscop
}


