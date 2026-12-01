float I[32][34][34][3];
float W[32][32][32][32];
float O[3][3][3][32];
void kernel(void)
{
  int k;
  int r;
  int s;
  int c;
  int n;
  int h;
  int w;
  #pragma scop
  for (k = 0; k < 32; k++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (c = 0; c < 3; c++)
    for (n = 0; n < 32; n++)
    for (h = 0; h < 32; h++)
    for (w = 0; w < 32; w++)
    O[r][s][c][k] += I[n][h + r][w + s][c] * W[n][h][w][k];







  #pragma endscop
}


