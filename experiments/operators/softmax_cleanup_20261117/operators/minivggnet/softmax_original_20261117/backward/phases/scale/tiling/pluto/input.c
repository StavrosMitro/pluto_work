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
  #pragma ivdep
  #pragma vector always
  for (int t2 = 0; t2 <= 99; t2++)
  {
    DX[0][t2] = DX[0][t2] / 100;
    ;
  }

  #pragma endscop
}


