#include <math.h>
float Y[32][100];
float inverse[32];
void kernel(void)
{
  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    Y[n][i] = Y[n][i] * inverse[n];


  #pragma endscop
}


