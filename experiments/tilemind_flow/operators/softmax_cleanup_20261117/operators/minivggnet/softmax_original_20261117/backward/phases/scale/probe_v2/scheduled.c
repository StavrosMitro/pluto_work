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
  int t1, t2;
 register int lbv, ubv;
lbv=0;
ubv=99;
#pragma ivdep
#pragma vector always
for (t2=lbv;t2<=ubv;t2++) {
  DX[0][t2] = (DX[0][t2] / 100);;
}
}


