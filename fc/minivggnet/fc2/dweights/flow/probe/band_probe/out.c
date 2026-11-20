#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float input[32][512];
float d_output[32][100];
float d_weights[512][100];
void fc2_dweights_kernel(void)
{
  int k;
  int p;
  int i;
  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t1=0;t1<=15;t1++) {
  for (t3=0;t3<=3;t3++) {
    for (t4=32*t1;t4<=32*t1+31;t4++) {
      for (t5=0;t5<=31;t5++) {
        lbv=32*t3;
        ubv=min(99,32*t3+31);
#pragma ivdep
#pragma vector always
        for (t6=lbv;t6<=ubv;t6++) {
          d_weights[t4][t6] += (d_output[t5][t6] * input[t5][t4]);;
        }
      }
    }
  }
}
}

int printf(const char *, ...);
static float x_val(int p, int k)
{
  return (float) ((((p * 7) + (k * 3)) % 7) - 3);
}

static float dy_val(int p, int i)
{
  return (float) ((((p * 5) + (i * 3)) % 5) - 2);
}

static double o_wgt(int k, int i)
{
  return (double) ((((k * 31) + (i * 7)) % 13) + 1);
}

int main(void)
{
  int k;
  int p;
  int i;
  double sum = 0.0;
  double ref = 0.0;
  for (p = 0; p < 32; p++)
    for (k = 0; k < 512; k++)
    input[p][k] = x_val(p, k);


  for (p = 0; p < 32; p++)
    for (i = 0; i < 100; i++)
    d_output[p][i] = dy_val(p, i);


  for (k = 0; k < 512; k++)
    for (i = 0; i < 100; i++)
    d_weights[k][i] = 0.0f;


  fc2_dweights_kernel();
  for (k = 0; k < 512; k++)
    for (i = 0; i < 100; i++)
  {
    double acc = 0.0;
    for (p = 0; p < 32; p++)
      acc += ((double) dy_val(p, i)) * x_val(p, k);

    sum += ((double) d_weights[k][i]) * o_wgt(k, i);
    ref += acc * o_wgt(k, i);
  }


  printf("checksum %.1f reference %.1f\n", sum, ref);
  return 0;
}


