#include <math.h>
float I[32][100];
float maximum[32];
void kernel(void)
{
  for (int n = 0; n < 32; n++)
    maximum[n] = I[n][0];

  #pragma scop
  for (int n = 0; n < 32; n++)
    for (int j = 0; j < 99; j++)
    maximum[n] = (I[n][j + 1] > maximum[n]) ? (I[n][j + 1]) : (maximum[n]);


  #pragma endscop
}


