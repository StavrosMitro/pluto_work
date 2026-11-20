double C[150][150] __attribute__((aligned(64)));
double a[150] __attribute__((aligned(64)));
double b[150] __attribute__((aligned(64)));
int main(void) {
  int i, j;
#pragma scop
  for (i = 0; i < 150; i++)
    for (j = i; j < 150; j++)
      C[i][j] = C[i][j] + a[i] * b[j];
#pragma endscop
  return 0;
}
