float I[32][18][18][32];
float W[32][16][16][64];
float O[3][3][32][64];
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
  for (k = 0; k < 64; k++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (c = 0; c < 32; c++)
    for (n = 0; n < 32; n++)
    for (h = 0; h < 16; h++)
    for (w = 0; w < 16; w++)
    O[r][s][c][k] += I[n][h + r][w + s][c] * W[n][h][w][k];







  #pragma endscop
}


