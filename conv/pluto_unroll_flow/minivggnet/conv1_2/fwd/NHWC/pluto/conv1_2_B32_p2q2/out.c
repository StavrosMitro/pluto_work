#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][((32 + 32 - 1) / 32)][32 + 2][32 + 2][32];
float W[((32 + 32 - 1) / 32)][((32 + 32 - 1) / 32)][3][3][32][32];
float bias[((32 + 32 - 1) / 32)][32];
float O[1][((32 + 32 - 1) / 32)][32][32][32];
void conv_kernel(void)
{
  int n, kb, cb, ojb, oib, oj, oi, r, s, cc, p, q, kk;
  (void)n;
  (void)kb;
  (void)cb;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t4=0;t4<=31;t4++) {
    lbv=0;
    ubv=31;
#pragma ivdep
#pragma vector always
    for (t6=lbv;t6<=ubv;t6++) {
      O[0][0][t2][t4][t6] = bias[0][t6];;
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t4=0;t4<=15;t4++) {
    for (t6=0;t6<=2;t6++) {
      for (t8=0;t8<=2;t8++) {
        for (t10=0;t10<=31;t10++) {
          for (t12=0;t12<=1;t12++) {
            for (t14=0;t14<=1;t14++) {
              lbv=0;
              ubv=31;
#pragma ivdep
#pragma vector always
              for (t16=lbv;t16<=ubv;t16++) {
                O[0][0][2 * t2 + t12][2 * t4 + t14][t16] += (W[0][0][t6][t8][t10][t16] * I[0][0][2 * t2 + t6 + t12][2 * t4 + t8 + t14][t10]);;
              }
            }
          }
        }
      }
    }
  }
}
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
    for (cb = 0; cb < ((32 + 32 - 1) / 32); cb++)
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          for (cc = 0; cc < 32; cc++) {
            ci = cb * 32 + cc;
            I[n][cb][y][x][cc] =
                (ci < 32 && y >= 1 && y <= 32 && x >= 1 && x <= 32)
                    ? in_val(n, ci, y - 1, x - 1)
                    : 0.0f;
          }
  for (kb = 0; kb < ((32 + 32 - 1) / 32); kb++)
    for (cb = 0; cb < ((32 + 32 - 1) / 32); cb++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (cc = 0; cc < 32; cc++)
            for (kk = 0; kk < 32; kk++) {
              ci = cb * 32 + cc;
              ko = kb * 32 + kk;
              W[kb][cb][r][s][cc][kk] =
                  (ci < 32 && ko < 32) ? w_val(ko, ci, r, s) : 0.0f;
            }
  for (kb = 0; kb < ((32 + 32 - 1) / 32); kb++)
    for (kk = 0; kk < 32; kk++) {
      ko = kb * 32 + kk;
      bias[kb][kk] = (ko < 32) ? b_val(ko) : 0.0f;
    }
  for (n = 0; n < 1; n++)
    for (kb = 0; kb < ((32 + 32 - 1) / 32); kb++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          for (kk = 0; kk < 32; kk++)
            O[n][kb][y][x][kk] = 12345.0f;
  conv_kernel();
  for (n = 0; n < 1; n++)
    for (ko = 0; ko < 32; ko++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)O[n][ko / 32][y][x][ko % 32] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
