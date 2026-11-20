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

  int t1, t2, t3, t4, t5, t6;
 register int lbv, ubv;
for (t4=0;t4<=31;t4++) {
  maximum[t4] = I[t4][0];;
}
for (t4=0;t4<=31;t4++) {
  for (t6=1;t6<=99;t6++) {
    maximum[t4] = ((I[t4][t6] > maximum[t4]) ? I[t4][t6] : maximum[t4]);;
  }
}
for (t4=0;t4<=31;t4++) {
  for (t6=0;t6<=99;t6++) {
    E[t4][t6] = expf(I[t4][t6] - maximum[t4]);;
  }
}
for (t4=0;t4<=31;t4++) {
  total[t4] = 0.0f;;
}
for (t4=0;t4<=31;t4++) {
  for (t6=0;t6<=99;t6++) {
    total[t4] += E[t4][t6];;
  }
}
for (t4=0;t4<=31;t4++) {
  for (t6=0;t6<=99;t6++) {
    Y[t4][t6] = (E[t4][t6] / total[t4]);;
  }
}
}
