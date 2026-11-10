float A[21][300] __attribute__((aligned(64)));
int main(void) {
  int i, t;
#pragma scop
  for (t = 0; t < 20; t++)
    for (i = 1; i < 299; i++)
      A[t+1][i] = 0.33f * (A[t][i-1] + A[t][i] + A[t][i+1]);
#pragma endscop
  return 0;
}
