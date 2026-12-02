#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float total[32];
void kernel(void){
for(int operator_batch=0;operator_batch<32;operator_batch++){
{
  total[operator_batch] = 0.0f;
  for (int i = 0; i < 100; i++)
    total[operator_batch] += exp(I[operator_batch][i]);

}

{
  for (int i = 0; i < 100; i++)
    Y[operator_batch][i] = exp(I[operator_batch][i]) / total[operator_batch];

}

}
}
