#include <math.h>
float I[32][100];
float Y[32][100];
float maximum[32];
void kernel(void)
{
  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    Y[n][i] = expf(I[n][i] - maximum[n]);


  #pragma endscop
}


