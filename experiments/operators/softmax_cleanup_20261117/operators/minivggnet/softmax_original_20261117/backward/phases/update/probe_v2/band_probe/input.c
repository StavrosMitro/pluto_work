#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
#include <math.h>
float DY[32][100];
float DX[32][100];
void kernel(void)
{
  #pragma scop
  for (int t3 = 0; t3 <= 99; t3++)
  {
    #pragma ivdep
    #pragma vector always
    for (int t4 = 0; t4 <= 99; t4++)
    {
      DX[0][t4] = ((t4 == t3) ? (1) : (0)) ? (DX[0][t4] + (DY[0][t4] * (1 - DY[0][t3]))) : (DX[0][t4] - (DY[0][t4] * DY[0][t3]));
      ;
    }

  }

  #pragma endscop
}


