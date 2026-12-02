#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float a[32][4096];
float b[4096][512];
float c[32][512];
float bias[512];
void fc_forward_kernel(void)
{
  int i;
  int j;
  int p;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12;
 register int lbv, ubv;
for (t4=0;t4<=127;t4++) {
  for (t6=0;t6<=15;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t9=32*t4;t9<=32*t4+31;t9++) {
        lbv=32*t6;
        ubv=32*t6+31;
#pragma ivdep
#pragma vector always
        for (t11=lbv;t11<=ubv;t11++) {
          c[t7][t11] += (b[t9][t11] * a[t7][t9]);;
        }
      }
    }
  }
}
}

int printf(const char *, ...);
static float a_val(int i, int j)
{
  return (float) ((((i * 7) + (j * 3)) % 7) - 3);
}

static float b_val(int j, int p)
{
  return (float) ((((j * 5) + (p * 3)) % 5) - 2);
}

static float bias_val(int p)
{
  return (float) ((p % 3) - 1);
}

static double o_wgt(int i, int p)
{
  return (double) ((((i * 31) + (p * 7)) % 13) + 1);
}

int main(void)
{
  int i;
  int j;
  int p;
  double sum = 0.0;
  double ref = 0.0;
  for (i = 0; i < 32; i++)
    for (j = 0; j < 4096; j++)
    a[i][j] = a_val(i, j);


  for (j = 0; j < 4096; j++)
    for (p = 0; p < 512; p++)
    b[j][p] = b_val(j, p);


  for (p = 0; p < 512; p++)
    bias[p] = bias_val(p);

  for (i = 0; i < 32; i++)
    for (p = 0; p < 512; p++)
    c[i][p] = bias[p];


  fc_forward_kernel();
  for (i = 0; i < 32; i++)
    for (p = 0; p < 512; p++)
  {
    double acc = bias_val(p);
    for (j = 0; j < 4096; j++)
      acc += ((double) a_val(i, j)) * b_val(j, p);

    sum += ((double) c[i][p]) * o_wgt(i, p);
    ref += acc * o_wgt(i, p);
  }


  printf("checksum %.1f reference %.1f\n", sum, ref);
  return 0;
}


