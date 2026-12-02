float dO_T[512][32], O_T[512][32], dZ_T[512][32], dX_T[4096][32];
float W[4096][512];
void kernel(void) {
#pragma scop
  for (int k=0; k<4096; k++)
    for (int i=0; i<32; i++)
      dX_T[k][i] = 0.0f;
  for (int j = 0; j < 512; j++)
    for (int i = 0; i < 32; i++)
      dZ_T[j][i] = (O_T[j][i] > 0.0f) ? dO_T[j][i] : 0.0f;
  for (int k = 0; k < 4096; k++)
    for (int j = 0; j < 512; j++)
      for (int i = 0; i < 32; i++)
        dX_T[k][i] += dZ_T[j][i] * W[k][j];
#pragma endscop
}
