float I[32][32][18][18];
float W[64][32][3][3];
float O[32][64][16][16];
float bias[64];
void kernel(void)
{
  int n;
  int k;
  int h;
  int w;
  int c;
  int r;
  int s;
  #pragma scop
  for (n = 0; n < 32; n++)
    for (k = 0; k < 64; k++)
    for (h = 0; h < 16; h++)
    for (w = 0; w < 16; w++)
    for (c = 0; c < 32; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    O[n][k][h][w] += I[n][c][h + r][w + s] * W[k][c][r][s];







  #pragma endscop
}


