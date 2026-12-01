float I[32][32][326];
float W[64][32][3][3];
float O[32][64][288];
float bias[64];
void kernel(void)
{
  int n;
  int k;
  int t;
  int c;
  int r;
  int s;
  #pragma scop
  for (n = 0; n < 32; n++)
    for (k = 0; k < 64; k++)
    for (t = 0; t < 288; t++)
    for (c = 0; c < 32; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    O[n][k][t] += I[n][c][(t + (r * 18)) + s] * W[k][c][r][s];






  #pragma endscop
}


