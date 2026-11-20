#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float DX[32][100];
float maximum[32];
float total[32];
float inverse[32];
int labels[32];
float loss[1];
void kernel(void){
loss[0]=0.0f;
for(int operator_batch=0;operator_batch<32;operator_batch++){

{
  maximum[operator_batch] = I[operator_batch][0];
  int t1;
  int t2;
  int t3;
  int t4;
  register int lbv;
  register int ubv;
  {
    {
      #pragma tilemind reduction
      for (t4 = 0; t4 <= 98; t4++)
      {
        maximum[operator_batch] = (I[operator_batch][t4 + 1] > maximum[operator_batch]) ? (I[operator_batch][t4 + 1]) : (maximum[operator_batch]);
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
      Y[operator_batch][t4] = expf(I[operator_batch][t4] - maximum[operator_batch]);
      ;
    }

  }
}


{
  total[operator_batch] = 0.0f;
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
        total[operator_batch] += Y[operator_batch][t4];
        ;
      }

    }
  }
}

inverse[operator_batch]=1.0f/total[operator_batch];
loss[0]+=logf(total[operator_batch])+(maximum[operator_batch]-I[operator_batch][labels[operator_batch]]);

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
      Y[operator_batch][t4] = Y[operator_batch][t4] * inverse[operator_batch];
      ;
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
      DX[operator_batch][t4] = Y[operator_batch][t4] * (1.0f / 32.0f);
      ;
    }

  }
}

DX[operator_batch][labels[operator_batch]]-=(1.0f/32.0f);
}
loss[0]*=(1.0f/32.0f);
}
