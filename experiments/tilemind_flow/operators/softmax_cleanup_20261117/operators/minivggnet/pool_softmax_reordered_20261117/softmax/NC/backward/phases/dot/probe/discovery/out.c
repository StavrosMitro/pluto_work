#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float Y[32][100];
float DY[32][100];
float dot[32];
void kernel(void)
{
  for (int n = 0; n < 32; n++)
    dot[n] = 0.0f;

  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t2=0;t2<=3;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=32*t2;t4<=min(99,32*t2+31);t4++) {
      dot[t3] += (DY[t3][t4] * Y[t3][t4]);;
    }
  }
}
}


