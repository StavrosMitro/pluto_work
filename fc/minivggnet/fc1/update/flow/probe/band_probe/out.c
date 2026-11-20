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
  int t1, t2, t3, t4, t5;
 register int lbv, ubv;
for (t1=0;t1<=127;t1++) {
  for (t2=0;t2<=15;t2++) {
    for (t3=32*t1;t3<=32*t1+31;t3++) {
      lbv=32*t2;
      ubv=32*t2+31;
#pragma ivdep
#pragma vector always
      for (t4=lbv;t4<=ubv;t4++) {
        velocity[t3][t4] = ((0.9f * velocity[t3][t4]) - (learning_rate * (d_weights[t3][t4] + (5e-4f * weights[t3][t4]))));;
        velocity[t3][t4] = ((velocity[t3][t4] > 1.0f) ? 1.0f : ((velocity[t3][t4] < (-1.0f)) ? (-1.0f) : velocity[t3][t4]));;
        weights[t3][t4] += velocity[t3][t4];;
      }
    }
  }
}
}


