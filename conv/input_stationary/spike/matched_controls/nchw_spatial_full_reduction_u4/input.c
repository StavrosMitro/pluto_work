float I[1][32][32 + 2][32 + 2];
float W[32][32][3][3];
float bias[32];
float O[1][32][32][32];
void conv_nchw(void)
{
  int b,k,oj,oi,c,r,s;
  (void)b;
 
    for(k=0;k<32;k++)
      for(oj=0;oj<32;oj++)
        for(oi=0;oi<32;oi++) O[0][k][oj][oi]=bias[k];
#pragma scop
 
    for(c=0;c<32;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(oj=0;oj<32;oj++)
            for(oi=0;oi<32;oi++)
              for(k=0;k<32;k++)
                O[0][k][oj][oi] += I[0][c][oj+r][oi+s]*W[k][c][r][s];
#pragma endscop
}
int printf(const char *, ...);
static float in_val(int n, int c, int y, int x)
{
  return (float)((n * 7 + c * 5 + y * 3 + x) % 7 - 3);
}
static float w_val(int k, int c, int r, int s)
{
  return (float)((k * 3 + c * 5 + r * 7 + s * 11) % 5 - 2);
}
static float b_val(int k) { return (float)(k % 3 - 1); }
static double o_wgt(int n, int k, int y, int x)
{
  return (double)((n * 131 + k * 31 + y * 7 + x) % 13 + 1);
}
int main(void)
{
  int n, k, c, y, x, r, s;
  double sum = 0.0;
  for (n = 0; n < 1; n++)
    for (c = 0; c < 32; c++)
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= 32 && x >= 1 && x <= 32)
                              ? in_val(n, c, y - 1, x - 1)
                              : 0.0f;
  for (k = 0; k < 32; k++) {
    bias[k] = b_val(k);
    for (c = 0; c < 32; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  }
  for (n = 0; n < 1; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          O[n][k][y][x] = 12345.0f;
  conv_nchw();
  for (n = 0; n < 1; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)O[n][k][y][x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
