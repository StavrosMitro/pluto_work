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
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t3=0;t3<=99;t3++) {
  lbv=0;
  ubv=99;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    DX[0][t4] = ((t4 == t3 ? 1 : 0) ? (DX[0][t4] + (DY[0][t4] * (1 - DY[0][t3]))) : (DX[0][t4] - (DY[0][t4] * DY[0][t3])));;
  }
}
}


