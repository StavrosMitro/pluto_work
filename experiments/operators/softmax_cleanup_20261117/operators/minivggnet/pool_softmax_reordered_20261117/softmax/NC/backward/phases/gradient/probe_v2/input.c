#include <math.h>
float Y[32][100];
float DY[32][100];
float DX[32][100];
float dot[32];
void kernel(void)
{
  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    DX[n][i] = Y[n][i] * (DY[n][i] - dot[n]);


  #pragma endscop
}


