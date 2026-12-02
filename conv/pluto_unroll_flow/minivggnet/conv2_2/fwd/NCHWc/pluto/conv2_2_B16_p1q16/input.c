float I[1][((64 + 16 - 1) / 16)][16 + 2][16 + 2][16];
float W[((64 + 16 - 1) / 16)][((64 + 16 - 1) / 16)][3][3][16][16];
float bias[((64 + 16 - 1) / 16)][16];
float O[1][((64 + 16 - 1) / 16)][16][16][16];
void conv_kernel(void)
{
  int n, kb, cb, ojb, oib, oj, oi, r, s, cc, p, q, kk;
  (void)n;
  (void)kb;
  (void)cb;
#pragma scop
 
    for (kb = 0; kb < ((64 + 16 - 1) / 16); kb++)
      for (oj = 0; oj < 16; oj++)
        for (oi = 0; oi < 16; oi++)
          for (kk = 0; kk < 16; kk++)
            O[0][kb][oj][oi][kk] = bias[kb][kk];
 
    for (kb = 0; kb < ((64 + 16 - 1) / 16); kb++)
      for (cb = 0; cb < ((64 + 16 - 1) / 16); cb++)
        for (ojb = 0; ojb < 16 / 1; ojb++)
          for (oib = 0; oib < 16 / 16; oib++)
            for (r = 0; r < 3; r++)
              for (s = 0; s < 3; s++)
                for (cc = 0; cc < 16; cc++)
                  for (p = 0; p < 1; p++)
                    for (q = 0; q < 16; q++)
                      for (kk = 0; kk < 16; kk++)
                        O[0][kb][ojb * 1 + p][oib * 16 + q][kk] +=
                            W[kb][cb][r][s][cc][kk] * I[0][cb][ojb * 1 + p + r][oib * 16 + q + s][cc];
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
  int n, kb, cb, cc, kk, y, x, r, s, ci, ko;
  double sum = 0.0;
  for (n = 0; n < 1; n++)
    for (cb = 0; cb < ((64 + 16 - 1) / 16); cb++)
      for (y = 0; y < 16 + 2; y++)
        for (x = 0; x < 16 + 2; x++)
          for (cc = 0; cc < 16; cc++) {
            ci = cb * 16 + cc;
            I[n][cb][y][x][cc] =
                (ci < 64 && y >= 1 && y <= 16 && x >= 1 && x <= 16)
                    ? in_val(n, ci, y - 1, x - 1)
                    : 0.0f;
          }
  for (kb = 0; kb < ((64 + 16 - 1) / 16); kb++)
    for (cb = 0; cb < ((64 + 16 - 1) / 16); cb++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (cc = 0; cc < 16; cc++)
            for (kk = 0; kk < 16; kk++) {
              ci = cb * 16 + cc;
              ko = kb * 16 + kk;
              W[kb][cb][r][s][cc][kk] =
                  (ci < 64 && ko < 64) ? w_val(ko, ci, r, s) : 0.0f;
            }
  for (kb = 0; kb < ((64 + 16 - 1) / 16); kb++)
    for (kk = 0; kk < 16; kk++) {
      ko = kb * 16 + kk;
      bias[kb][kk] = (ko < 64) ? b_val(ko) : 0.0f;
    }
  for (n = 0; n < 1; n++)
    for (kb = 0; kb < ((64 + 16 - 1) / 16); kb++)
      for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
          for (kk = 0; kk < 16; kk++)
            O[n][kb][y][x][kk] = 12345.0f;
  conv_kernel();
  for (n = 0; n < 1; n++)
    for (ko = 0; ko < 64; ko++)
      for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
          sum += (double)O[n][ko / 16][y][x][ko % 16] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
