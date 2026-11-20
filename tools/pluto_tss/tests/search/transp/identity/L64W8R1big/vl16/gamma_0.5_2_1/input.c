float A[96][96] __attribute__((aligned(64)));
float B[96][96] __attribute__((aligned(64)));
int main(void) {
  int i, j;
#pragma scop
  for (i = 0; i < 96; i++)
    for (j = 0; j < 96; j++)
      B[i][j] = A[j][i] + B[i][j];
#pragma endscop
  return 0;
}
