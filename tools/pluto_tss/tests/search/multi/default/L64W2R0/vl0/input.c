float X[40][70] __attribute__((aligned(64)));
float Y[40][70] __attribute__((aligned(64)));
int main(void) {
  int i, j;
#pragma scop
  for (i = 0; i < 40; i++)
    for (j = 0; j < 60; j++)
      X[i][j+1] = Y[i][j] + 1.0f;
  for (i = 0; i < 40; i++)
    for (j = 0; j < 60; j++)
      Y[i][j+3] = 2.0f * X[i][j+1];
#pragma endscop
  return 0;
}
