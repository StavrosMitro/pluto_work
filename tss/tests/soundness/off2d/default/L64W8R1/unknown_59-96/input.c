float B[60][100] __attribute__((aligned(64)));
float C[60][100] __attribute__((aligned(64)));
int main(void) {
  int i, j;
#pragma scop
  for (i = 1; i < 60; i++)
    for (j = 2; j < 98; j++)
      B[i][j+1] = 0.5f * (C[i-1][j-2] + C[i][j+2]);
#pragma endscop
  return 0;
}
