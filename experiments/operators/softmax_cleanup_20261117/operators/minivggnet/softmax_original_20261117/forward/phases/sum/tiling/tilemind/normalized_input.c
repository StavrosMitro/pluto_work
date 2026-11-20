#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
#include <math.h>
float I[32][100];
float Y[32][100];
float total[32];
void kernel(void)
{
  for (int n = 0; n < 32; n++)
    total[n] = 0.0f;

  #pragma scop
  for (int t3 = 0; t3 <= 31; t3++)
  {
    #pragma tilemind reduction
    for (int t4 = 0; t4 <= 99; t4++)
    {
      total[t3] += exp(I[t3][t4]);
      ;
    }

  }

  #pragma endscop
}


