float A[40][2] __attribute__((aligned(64)));
float C[40][256] __attribute__((aligned(64)));
float B0[2] __attribute__((aligned(64)));
float B1[2] __attribute__((aligned(64)));
float B2[2] __attribute__((aligned(64)));
float B3[2] __attribute__((aligned(64)));
float B4[2] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
#pragma scop
  for (i = 0; i < 40; i++)
    for (j = 0; j < 2; j++)
      for (k = 0; k < 256; k++)
        C[i][k] = C[i][k] + A[i][j] * (B0[j] + B1[j] + B2[j] + B3[j] + B4[j]);
#pragma endscop
  return 0;
}
