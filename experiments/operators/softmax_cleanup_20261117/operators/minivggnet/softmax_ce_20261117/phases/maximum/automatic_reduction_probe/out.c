#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

#include <math.h>
float I[32][100];
float Y[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float inverse[32];
int labels[32];
float loss[1];
void kernel(void){
for(int n=0;n<32;n++)maximum[n]=I[n][0];
  int t1, t2, t3, t4;
 register int lbv, ubv;
for (t3=0;t3<=31;t3++) {
  for (t4=0;t4<=98;t4++) {
    maximum[t3] = ((I[t3][t4 + 1] > maximum[t3]) ? I[t3][t4 + 1] : maximum[t3]);;
  }
}
}
