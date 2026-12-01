float I[32][3][1158];
float W[32][32][1088];
float O[32][3][3][3];
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int t;
  #pragma scop
  for (k = 0; k < 32; k++)
    for (c = 0; c < 3; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    for (n = 0; n < 32; n++)
    for (t = 0; t < 1088; t++)
    O[k][c][r][s] += I[n][c][(t + (r * 34)) + s] * W[n][k][t];






  #pragma endscop
}


