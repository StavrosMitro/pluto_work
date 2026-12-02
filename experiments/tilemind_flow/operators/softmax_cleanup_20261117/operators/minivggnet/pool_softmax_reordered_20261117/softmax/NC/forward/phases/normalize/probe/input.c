#include <math.h>
float Y[32][100];
float E[32][100];
float total[32];
void kernel(void)
{
  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    Y[n][i] = E[n][i] / total[n];


  #pragma endscop
}


