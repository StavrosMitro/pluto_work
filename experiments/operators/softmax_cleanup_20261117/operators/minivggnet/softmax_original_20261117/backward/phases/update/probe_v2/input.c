#include <math.h>
float DY[32][100];
float DX[32][100];
void kernel(void)
{
  #pragma scop
  for (int i = 0; i < 100; i++)
    for (int j = 0; j < 100; j++)
    DX[0][j] = (i == j) ? (DX[0][j] + (DY[0][j] * (1 - DY[0][i]))) : (DX[0][j] - (DY[0][j] * DY[0][i]));


  #pragma endscop
}


