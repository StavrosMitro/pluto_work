float D[24][4][3] __attribute__((aligned(64)));
float E[24][3] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
#pragma scop
  for (i = 0; i < 24; i++)
    for (j = 0; j < 4; j++)
      for (k = 0; k < 3; k++)
        D[i][j][k] = D[i][j][k] + E[i][k];
#pragma endscop
  return 0;
}
