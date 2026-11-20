#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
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
for(int operator_batch=0;operator_batch<32;operator_batch++){
{
  dot[operator_batch] = 0.0f;
  int t1;
  int t2;
  int t3;
  int t4;
  register int lbv;
  register int ubv;
  {
    {
      #pragma tilemind reduction
      for (t4 = 0; t4 <= 99; t4++)
      {
        dot[operator_batch] += DY[operator_batch][t4] * Y[operator_batch][t4];
        ;
      }

    }
  }
}

{
  int t1;
  int t2;
  int t3;
  int t4;
  register int lbv;
  register int ubv;
  {
    lbv = 0;
    ubv = 99;
    #pragma ivdep
    #pragma vector always
    for (t4 = lbv; t4 <= ubv; t4++)
    {
      DX[operator_batch][t4] = Y[operator_batch][t4] * (DY[operator_batch][t4] - dot[operator_batch]);
      ;
    }

  }
}

}
}
