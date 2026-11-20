#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float Y[32][100];
float DX[32][100];
float label_value[32];
void kernel(void)
{
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t3=0;t3<=31;t3++) {
    lbv=32*t2;
    ubv=min(99,32*t2+31);
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      DX[t3][t4] = ((Y[t3][t4] - (((t4) == label_value[t3]) ? 1.0f : 0.0f)) * (1.0f / 32.0f));;
    }
  }
}
}


