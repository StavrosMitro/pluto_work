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
float onehot[32][100];
void kernel(void){
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t3=0;t3<=31;t3++) {
  lbv=0;
  ubv=99;
#pragma ivdep
#pragma vector always
  for (t4=lbv;t4<=ubv;t4++) {
    DX[t3][t4] = ((Y[t3][t4] - onehot[t3][t4]) * (1.0f / 32));;
  }
}
}
