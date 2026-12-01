float I[32][34][34][32];
float W[3][3][32][3];
float O[32][32][32][3];
void kernel(void)
{
  int n;
  int k;
  int h;
  int w;
  int r;
  int s;
  int c;
  #pragma scop
  for (n = 0; n < 32; n++)
    for (k = 0; k < 3; k++)
    for (h = 0; h < 32; h++)
    for (w = 0; w < 32; w++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (c = 0; c < 32; c++)
    O[n][h][w][k] += I[n][h + r][w + s][c] * W[r][s][c][k];







  #pragma endscop
}


