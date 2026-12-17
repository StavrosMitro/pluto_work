#include <stdio.h>
float A[12][16];
float B[12][16];
float D[12][16];
void kernel(void)
{
  int i;
  int j;
  #pragma scop
  for (i = 0; i < 12; i++)
    for (j = 0; j < 16; j++)
    B[i][j] = A[i][j] + 1.0f;


  for (i = 0; i < 12; i++)
    for (j = 0; j < 16; j++)
    D[i][j] = B[i][j] * 2.0f;


  #pragma endscop
}

int main(void)
{
  int bad = 0;
  for (int i = 0; i < 12; i++)
    for (int j = 0; j < 16; j++)
    A[i][j] = (float) ((i * 16) + j);


  kernel();
  for (int i = 0; i < 12; i++)
    for (int j = 0; j < 16; j++)
  {
    if (B[i][j] != ((float) (((i * 16) + j) + 1)))
      bad++;
    if (D[i][j] != (2.0f * ((float) (((i * 16) + j) + 1))))
      bad++;
  }


  printf("checked=384 mismatches=%d\n", bad);
  return bad != 0;
}


