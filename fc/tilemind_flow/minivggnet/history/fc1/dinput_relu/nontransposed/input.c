float dO[32][512], O[32][512], dZ[32][512], dX[32][4096];
float W[4096][512];
void kernel(void) {
#pragma scop
  for (int i=0; i<32; i++)
    for (int k=0; k<4096; k++)
      dX[i][k] = 0.0f;
  for (int i = 0; i < 32; i++)
    for (int j = 0; j < 512; j++)
      dZ[i][j] = (O[i][j] > 0.0f) ? dO[i][j] : 0.0f;
  for (int i = 0; i < 32; i++)
    for (int j = 0; j < 512; j++)
      for (int k = 0; k < 4096; k++)
        dX[i][k] += dZ[i][j] * W[k][j];
#pragma endscop
}
