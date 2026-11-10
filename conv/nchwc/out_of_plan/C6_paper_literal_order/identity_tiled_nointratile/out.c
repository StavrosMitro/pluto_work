#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][((32 + 16 - 1) / 16)][32 + 2][32 + 2][16];
float W[((32 + 16 - 1) / 16)][((32 + 16 - 1) / 16)][3][3][16][16];
float O[1][((32 + 16 - 1) / 16)][32][32][16];
void conv_kernel(void)
{
  int n, kb, cb, ojb, oib, r, s, cc, p, q, kk;
  (void)n;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28;
 register int lbv, ubv;
for (t9=0;t9<=1;t9++) {
  for (t11=0;t11<=1;t11++) {
    for (t13=0;t13<=15;t13++) {
      for (t15=0;t15<=3;t15++) {
        for (t17=0;t17<=2;t17++) {
          for (t19=0;t19<=2;t19++) {
            for (t21=0;t21<=15;t21++) {
              for (t23=0;t23<=15;t23++) {
                for (t25=0;t25<=1;t25++) {
                  lbv=0;
                  ubv=7;
#pragma ivdep
#pragma vector always
                  for (t27=lbv;t27<=ubv;t27++) {
                    O[0][t9][2 * t13 + t25][8 * t15 + t27][t21] += (W[t9][t11][t17][t19][t23][t21] * I[0][t11][2 * t13 + t17 + t25][8 * t15 + t19 + t27][t23]);;
                  }
                }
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
    for (cb = 0; cb < ((32 + 16 - 1) / 16); cb++)
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          for (cc = 0; cc < 16; cc++) {
            ci = cb * 16 + cc;
            I[n][cb][y][x][cc] =
                (ci < 32 && y >= 1 && y <= 32 && x >= 1 && x <= 32)
                    ? in_val(n, ci, y - 1, x - 1)
                    : 0.0f;
          }
  for (kb = 0; kb < ((32 + 16 - 1) / 16); kb++)
    for (cb = 0; cb < ((32 + 16 - 1) / 16); cb++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (cc = 0; cc < 16; cc++)
            for (kk = 0; kk < 16; kk++) {
              ci = cb * 16 + cc;
              ko = kb * 16 + kk;
              W[kb][cb][r][s][cc][kk] =
                  (ci < 32 && ko < 32) ? w_val(ko, ci, r, s) : 0.0f;
            }
  for (n = 0; n < 1; n++)
    for (kb = 0; kb < ((32 + 16 - 1) / 16); kb++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          for (kk = 0; kk < 16; kk++) {
            ko = kb * 16 + kk;
            O[n][kb][y][x][kk] = (ko < 32) ? b_val(ko) : 0.0f;
          }
  conv_kernel();
  for (n = 0; n < 1; n++)
    for (ko = 0; ko < 32; ko++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)O[n][ko / 16][y][x][ko % 16] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
