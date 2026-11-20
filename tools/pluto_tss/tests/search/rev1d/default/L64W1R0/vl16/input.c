float A[777] __attribute__((aligned(64)));
float B[785] __attribute__((aligned(64)));
int main(void) {
  int i;
#pragma scop
  for (i = 0; i < 777; i++)
    A[776-i] = 2.0f * B[i+3];
#pragma endscop
  return 0;
}
