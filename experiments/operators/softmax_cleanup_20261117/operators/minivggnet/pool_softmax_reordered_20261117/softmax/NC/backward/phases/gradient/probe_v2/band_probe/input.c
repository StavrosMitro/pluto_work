#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
#include <math.h>
float Y[32][100];
float DY[32][100];
float DX[32][100];
float dot[32];
void kernel(void)
{
  #pragma scop
  for (int t3 = 0; t3 <= 31; t3++)
  {
    #pragma ivdep
    #pragma vector always
    for (int t4 = 0; t4 <= 99; t4++)
    {
      DX[t3][t4] = Y[t3][t4] * (DY[t3][t4] - dot[t3]);
      ;
    }

  }

  #pragma endscop
}


