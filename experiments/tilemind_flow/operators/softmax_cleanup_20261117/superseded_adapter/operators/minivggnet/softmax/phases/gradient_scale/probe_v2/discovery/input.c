#include <math.h>
float Y[32][100];
float DX[32][100];
void kernel(void)
{
  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    DX[n][i] = Y[n][i] * (1.0f / 32.0f);


  #pragma endscop
}


