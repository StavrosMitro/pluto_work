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
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t2=0;t2<=127;t2++) {
  for (t4=0;t4<=15;t4++) {
    for (t5=32*t2;t5<=32*t2+31;t5++) {
      lbv=32*t4;
      ubv=32*t4+31;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        velocity[t5][t7] = ((0.9f * velocity[t5][t7]) - (learning_rate * (d_weights[t5][t7] + (5e-4f * weights[t5][t7]))));;
        velocity[t5][t7] = ((velocity[t5][t7] > 1.0f) ? 1.0f : ((velocity[t5][t7] < (-1.0f)) ? (-1.0f) : velocity[t5][t7]));;
        weights[t5][t7] += velocity[t5][t7];;
      }
    }
  }
}
}


