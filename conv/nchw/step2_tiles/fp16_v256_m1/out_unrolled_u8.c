#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][32][32 + 2][32 + 2];
float W[32][32][3][3];
float bias[32];
float O[1][32][32][32];
void conv_nchw(void)
{
  int b, k, oj, oi, c, r, s;
  (void)b;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;
 register int lbv, ubv;
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=1;t4++) {
      lbv=16*t4;
      ubv=16*t4+15;
#pragma ivdep
#pragma vector always
      for (t7=lbv;t7<=ubv;t7++) {
        O[0][t2][t3][t7] = bias[t2];;
      }
    }
  }
}
for (t2=0;t2<=31;t2++) {
  for (t3=0;t3<=31;t3++) {
    for (t4=0;t4<=1;t4++) {
      for (t10=0;t10<=31;t10++) {
        for (t11=2*t10;t11<=2*t10+2;t11++) {
          for (t12=2*t10+2*t11;t12<=2*t10+2*t11+2-7;t12+=8) {
            lbv=16*t4;
            ubv=16*t4+15;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+t12)] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+t12)]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+1))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+1))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+2))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+2))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+3))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+3))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+4))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+4))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+5))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+5))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+6))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+6))]);;
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+(t12+7))] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+(t12+7))]);;
            }
          }
          for (;t12<=2*t10+2*t11+2;t12++) {
            lbv=16*t4;
            ubv=16*t4+15;
#pragma ivdep
#pragma vector always
            for (t13=lbv;t13<=ubv;t13++) {
              O[0][t2][t3][t13] += (I[0][t10][t3 + (-2*t10+t11)][t13 + (-2*t10-2*t11+t12)] * W[t2][t10][(-2*t10+t11)][(-2*t10-2*t11+t12)]);;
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
