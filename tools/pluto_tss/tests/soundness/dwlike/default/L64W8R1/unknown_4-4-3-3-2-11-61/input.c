float I[2][4][8][8] __attribute__((aligned(64)));
float G[2][4][6][6] __attribute__((aligned(64)));
float O[4][4][3][3] __attribute__((aligned(64)));
int main(void) {
  int c, h, k, n, r, s, w;
#pragma scop
  for (k = 0; k < 4; k++)
    for (c = 0; c < 4; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (n = 0; n < 2; n++)
            for (h = 0; h < 6; h++)
              for (w = 0; w < 6; w++)
                O[k][c][r][s] = O[k][c][r][s] + I[n][c][h+r][w+s] * G[n][k][h][w];
#pragma endscop
  return 0;
}
