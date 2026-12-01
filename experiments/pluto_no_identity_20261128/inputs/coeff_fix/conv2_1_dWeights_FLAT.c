float I[32][32][326];
float W[32][64][288];
float O[64][32][3][3];
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int t;
  #pragma scop
  for (k = 0; k < 64; k++)
    for (c = 0; c < 32; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (n = 0; n < 32; n++)
    for (t = 0; t < 288; t++)
    O[k][c][r][s] += I[n][c][(t + (r * 18)) + s] * W[n][k][t];






  #pragma endscop
}


