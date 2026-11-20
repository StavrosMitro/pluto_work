float A[48][70] __attribute__((aligned(64)));
float B[64][70] __attribute__((aligned(64)));
float C[48][70] __attribute__((aligned(64)));
int main(void) {
  int i, j, k;
#pragma scop
  for (i = 0; i < 48; i++)
    for (k = 0; k < 64; k++)
      for (j = 0; j < 64; j++)
        C[i][j+1] = C[i][j+1] + A[i][k+2] * B[k][j];
#pragma endscop
  return 0;
}
