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
  for (int i = 0; i < 100; i++)
    dot[operator_batch] += DY[operator_batch][i] * Y[operator_batch][i];

}

{
  for (int i = 0; i < 100; i++)
    DX[operator_batch][i] = Y[operator_batch][i] * (DY[operator_batch][i] - dot[operator_batch]);

}

}
}
