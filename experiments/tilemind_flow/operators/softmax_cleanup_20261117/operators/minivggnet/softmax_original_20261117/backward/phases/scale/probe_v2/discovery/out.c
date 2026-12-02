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
for (t1=0;t1<=3;t1++) {
  lbv=32*t1;
  ubv=min(99,32*t1+31);
#pragma ivdep
#pragma vector always
  for (t2=lbv;t2<=ubv;t2++) {
    DX[0][t2] = (DX[0][t2] / 100);;
  }
}
}


