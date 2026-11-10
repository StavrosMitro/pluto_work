#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][((32 + 8 - 1) / 8)][32 + 2][32 + 2][8];
float W[((32 + 8 - 1) / 8)][((32 + 8 - 1) / 8)][3][3][8][8];
float O[1][((32 + 8 - 1) / 8)][32][32][8];
void conv_kernel(void)
{
  int n, kb, cb, ojb, oib, r, s, cc, p, q, kk;
  (void)n;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10;
 register int lbv, ubv;
for (t1=0;t1<=3;t1++) {
  for (t2=0;t2<=7;t2++) {
    for (t3=0;t3<=7;t3++) {
      for (t4=0;t4<=3;t4++) {
        for (t5=0;t5<=3;t5++) {
          for (t6=0;t6<=3;t6++) {
            for (t7=2*t6;t7<=2*t6+2;t7++) {
              for (t8=2*t6+2*t7;t8<=2*t6+2*t7+2;t8++) {
                for (t9=7*t6+7*t7+7*t8;t9<=7*t6+7*t7+7*t8+7;t9++) {
                  lbv=0;
                  ubv=7;
#pragma ivdep
#pragma vector always
                  for (t10=lbv;t10<=ubv;t10++) {
                    O[0][t1][4 * t2 + t4][4 * t3 + t5][t10] += (W[t1][t6][(-2*t6+t7)][(-2*t6-2*t7+t8)][(-7*t6-7*t7-7*t8+t9)][t10] * I[0][t6][4 * t2 + (-2*t6+t7) + t4][4 * t3 + (-2*t6-2*t7+t8) + t5][(-7*t6-7*t7-7*t8+t9)]);;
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
    for (cb = 0; cb < ((32 + 8 - 1) / 8); cb++)
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          for (cc = 0; cc < 8; cc++) {
            ci = cb * 8 + cc;
            I[n][cb][y][x][cc] =
                (ci < 32 && y >= 1 && y <= 32 && x >= 1 && x <= 32)
                    ? in_val(n, ci, y - 1, x - 1)
                    : 0.0f;
          }
  for (kb = 0; kb < ((32 + 8 - 1) / 8); kb++)
    for (cb = 0; cb < ((32 + 8 - 1) / 8); cb++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          for (cc = 0; cc < 8; cc++)
            for (kk = 0; kk < 8; kk++) {
              ci = cb * 8 + cc;
              ko = kb * 8 + kk;
              W[kb][cb][r][s][cc][kk] =
                  (ci < 32 && ko < 32) ? w_val(ko, ci, r, s) : 0.0f;
            }
  for (n = 0; n < 1; n++)
    for (kb = 0; kb < ((32 + 8 - 1) / 8); kb++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          for (kk = 0; kk < 8; kk++) {
            ko = kb * 8 + kk;
            O[n][kb][y][x][kk] = (ko < 32) ? b_val(ko) : 0.0f;
          }
  conv_kernel();
  for (n = 0; n < 1; n++)
    for (ko = 0; ko < 32; ko++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)O[n][ko / 8][y][x][ko % 8] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
