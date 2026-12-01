float I[32][32][18][18];
float W[32][64][16][16];
float O[64][32][3][3];
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int h;
  int w;
  #pragma scop
  for (k = 0; k < 64; k++)
    for (c = 0; c < 32; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (n = 0; n < 32; n++)
    for (h = 0; h < 16; h++)
    for (w = 0; w < 16; w++)
    O[k][c][r][s] += I[n][c][h + r][w + s] * W[n][k][h][w];







  #pragma endscop
}


