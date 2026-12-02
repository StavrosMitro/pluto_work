#include <math.h>
float DY[32][100];
float DX[32][100];
void kernel(void)
{
  #pragma scop
  for (int i = 0; i < 100; i++)
    DX[0][i] = DX[0][i] / 100;

  #pragma endscop
}


