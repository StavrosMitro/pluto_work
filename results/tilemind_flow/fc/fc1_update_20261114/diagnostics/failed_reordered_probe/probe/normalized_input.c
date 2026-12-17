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
    for (int t10 = 0; t10 <= 31; t10++)
    {
      #pragma ivdep
      #pragma vector always
      for (int t11 = 0; t11 <= 511; t11++)
      {
        d_weights[t7][t11] += d_output[t10][t11] * input[t10][t7];
        ;
      }

    }

    #pragma ivdep
    #pragma vector always
    for (int t11 = 0; t11 <= 511; t11++)
    {
      velocity[t7][t11] = (0.9f * velocity[t7][t11]) - (learning_rate * (d_weights[t7][t11] + (5e-4f * weights[t7][t11])));
      ;
    }

    #pragma ivdep
    #pragma vector always
    for (int t11 = 0; t11 <= 511; t11++)
    {
      velocity[t7][t11] = (velocity[t7][t11] > 1.0f) ? (1.0f) : ((velocity[t7][t11] < (-1.0f)) ? (-1.0f) : (velocity[t7][t11]));
      ;
    }

    #pragma ivdep
    #pragma vector always
    for (int t11 = 0; t11 <= 511; t11++)
    {
      weights[t7][t11] += velocity[t7][t11];
      ;
    }

  }

  #pragma endscop
}


