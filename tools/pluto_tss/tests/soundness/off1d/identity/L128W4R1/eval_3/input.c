float A[1005] __attribute__((aligned(64)));
int main(void) {
  int i;
#pragma scop
  for (i = 3; i < 1000; i++)
    A[i+2] = A[i+2] + 1.0f;
#pragma endscop
  return 0;
}
