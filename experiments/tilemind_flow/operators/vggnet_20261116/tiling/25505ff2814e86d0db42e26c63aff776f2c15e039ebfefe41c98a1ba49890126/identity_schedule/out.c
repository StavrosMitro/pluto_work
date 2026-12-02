#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][100];
float Y[32][100];
float E[32][100];
float DY[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float dot[32];
float loss[32];
int labels[32];
void kernel(void){

  int t1, t2, t3;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  maximum[t1] = I[t1][0];;
  for (t3=1;t3<=99;t3++) {
    maximum[t1] = ((I[t1][t3] > maximum[t1]) ? I[t1][t3] : maximum[t1]);;
  }
  for (t3=0;t3<=99;t3++) {
    E[t1][t3] = expf(I[t1][t3] - maximum[t1]);;
  }
  total[t1] = 0.0f;;
  for (t3=0;t3<=99;t3++) {
    total[t1] += E[t1][t3];;
  }
  for (t3=0;t3<=99;t3++) {
    Y[t1][t3] = (E[t1][t3] / total[t1]);;
  }
}
}
