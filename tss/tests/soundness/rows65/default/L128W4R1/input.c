float A[256][65] __attribute__((aligned(64)));
int main(void) {
  int i, j;
#pragma scop
  for (i = 0; i < 256; i++)
    for (j = 0; j < 64; j++)
      A[i][j+1] = A[i][j+1] + 1.0f;
#pragma endscop
  return 0;
}
