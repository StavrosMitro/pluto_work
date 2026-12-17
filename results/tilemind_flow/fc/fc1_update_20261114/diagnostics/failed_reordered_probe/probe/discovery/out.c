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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t2=0;t2<=127;t2++) {
  for (t4=0;t4<=15;t4++) {
    for (t7=32*t2;t7<=32*t2+31;t7++) {
      for (t10=0;t10<=31;t10++) {
        lbv=32*t4;
        ubv=32*t4+31;
#pragma ivdep
#pragma vector always
        for (t11=lbv;t11<=ubv;t11++) {
          d_weights[t7][t11] += (d_output[t10][t11] * input[t10][t7]);;
        }
      }
      lbv=32*t4;
      ubv=32*t4+31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        velocity[t7][t11] = ((0.9f * velocity[t7][t11]) - (learning_rate * (d_weights[t7][t11] + (5e-4f * weights[t7][t11]))));;
      }
      lbv=32*t4;
      ubv=32*t4+31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        velocity[t7][t11] = ((velocity[t7][t11] > 1.0f) ? 1.0f : ((velocity[t7][t11] < (-1.0f)) ? (-1.0f) : velocity[t7][t11]));;
      }
      lbv=32*t4;
      ubv=32*t4+31;
#pragma ivdep
#pragma vector always
      for (t11=lbv;t11<=ubv;t11++) {
        weights[t7][t11] += velocity[t7][t11];;
      }
    }
  }
}
}


