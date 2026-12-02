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
  for (int j = 0; j < 99; j++)
    maximum[operator_batch] = (I[operator_batch][j + 1] > maximum[operator_batch]) ? (I[operator_batch][j + 1]) : (maximum[operator_batch]);

}


{
  for (int i = 0; i < 100; i++)
    Y[operator_batch][i] = expf(I[operator_batch][i] - maximum[operator_batch]);

}


{
  total[operator_batch] = 0.0f;
  for (int i = 0; i < 100; i++)
    total[operator_batch] += Y[operator_batch][i];

}

inverse[operator_batch]=1.0f/total[operator_batch];
loss[0]+=logf(total[operator_batch])+(maximum[operator_batch]-I[operator_batch][labels[operator_batch]]);

{
  for (int i = 0; i < 100; i++)
    Y[operator_batch][i] = Y[operator_batch][i] * inverse[operator_batch];

}


{
  for (int i = 0; i < 100; i++)
    DX[operator_batch][i] = Y[operator_batch][i] * (1.0f / 32.0f);

}

DX[operator_batch][labels[operator_batch]]-=(1.0f/32.0f);
}
loss[0]*=(1.0f/32.0f);
}
