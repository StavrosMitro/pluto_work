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
  int t1, t2, t3, t4, t5, t6, t7, t8;
 register int lbv, ubv;
for (t1=0;t1<=127;t1++) {
  for (t2=0;t2<=15;t2++) {
    for (t5=32*t1;t5<=32*t1+31;t5++) {
      for (t6=32*t2;t6<=32*t2+31;t6++) {
        for (t8=0;t8<=31;t8++) {
          d_weights[t5][t6] += (d_output[t8][t6] * input[t8][t5]);;
        }
        velocity[t5][t6] = ((0.9f * velocity[t5][t6]) - (learning_rate * (d_weights[t5][t6] + (5e-4f * weights[t5][t6]))));;
        velocity[t5][t6] = ((velocity[t5][t6] > 1.0f) ? 1.0f : ((velocity[t5][t6] < (-1.0f)) ? (-1.0f) : velocity[t5][t6]));;
        weights[t5][t6] += velocity[t5][t6];;
      }
    }
  }
}
}


