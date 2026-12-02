#include <math.h>
float E[32][100];
float total[32];
void kernel(void)
{
  for (int n = 0; n < 32; n++)
    total[n] = 0.0f;

  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    total[n] += E[n][i];


  #pragma endscop
}


