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
  for (t3=0;t3<=15;t3++) {
    for (t4=0;t4<=-t3+15;t4++) {
      if ((t3 == 0) && (t4 == 0)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t7=0;t7<=31;t7++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              d_weights[t5][t8] += (d_output[t7][t8] * input[t7][t5]);;
            }
          }
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            velocity[t5][t7] = ((0.9f * velocity[t5][t7]) - (learning_rate * (d_weights[t5][t7] + (5e-4f * weights[t5][t7]))));;
          }
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            velocity[t5][t7] = ((velocity[t5][t7] > 1.0f) ? 1.0f : ((velocity[t5][t7] < (-1.0f)) ? (-1.0f) : velocity[t5][t7]));;
          }
          lbv=0;
          ubv=31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            weights[t5][t7] += velocity[t5][t7];;
          }
        }
      }
      if ((t3 == 0) && (t4 >= 1)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          for (t7=0;t7<=31;t7++) {
            lbv=32*t4;
            ubv=32*t4+31;
#pragma ivdep
#pragma vector always
            for (t8=lbv;t8<=ubv;t8++) {
              d_weights[t5][t8] += (d_output[t7][t8] * input[t7][t5]);;
            }
          }
        }
      }
      if ((t3 >= 1) && (t4 == 0)) {
        for (t5=32*t1;t5<=32*t1+31;t5++) {
          lbv=32*t3;
          ubv=32*t3+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            velocity[t5][t7] = ((0.9f * velocity[t5][t7]) - (learning_rate * (d_weights[t5][t7] + (5e-4f * weights[t5][t7]))));;
          }
          lbv=32*t3;
          ubv=32*t3+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            velocity[t5][t7] = ((velocity[t5][t7] > 1.0f) ? 1.0f : ((velocity[t5][t7] < (-1.0f)) ? (-1.0f) : velocity[t5][t7]));;
          }
          lbv=32*t3;
          ubv=32*t3+31;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            weights[t5][t7] += velocity[t5][t7];;
          }
        }
      }
    }
  }
}
}


