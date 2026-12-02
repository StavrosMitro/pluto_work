#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float DY[32][100];
float DX[32][100];
void kernel(void){
{
  int t1;
  int t2;
  int t3;
  int t4;
  register int lbv;
  register int ubv;
  for (t3 = 0; t3 <= 99; t3++)
  {
    lbv = 0;
    ubv = 99;
    #pragma ivdep
    #pragma vector always
    for (t4 = lbv; t4 <= ubv; t4++)
    {
      DX[0][t4] = ((t4 == t3) ? (1) : (0)) ? (DX[0][t4] + (DY[0][t4] * (1 - DY[0][t3]))) : (DX[0][t4] - (DY[0][t4] * DY[0][t3]));
      ;
    }

  }

}

{
  int t1;
  int t2;
  register int lbv;
  register int ubv;
  lbv = 0;
  ubv = 99;
  #pragma ivdep
  #pragma vector always
  for (t2 = lbv; t2 <= ubv; t2++)
  {
    DX[0][t2] = DX[0][t2] / 100;
    ;
  }

}

}
