#include <math.h>
float Y[32][100];
float DY[32][100];
float dot[32];
void kernel(void)
{
  for (int n = 0; n < 32; n++)
    dot[n] = 0.0f;

  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int i = 0; i < 100; i++)
    dot[n] += DY[n][i] * Y[n][i];


  #pragma endscop
}


