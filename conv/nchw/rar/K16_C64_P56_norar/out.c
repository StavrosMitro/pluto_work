#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][64][56 + 2][56 + 2];
float W[16][64][3][3];
float bias[16];
float O[1][16][56][56];
void conv_nchw(void)
{
  int b, k, oj, oi, c, r, s;
  (void)b;
  int t1, t2, t3, t4, t5, t6, t7;
 register int lbv, ubv;
for (t2=0;t2<=15;t2++) {
  for (t3=0;t3<=55;t3++) {
    lbv=0;
    ubv=55;
#pragma ivdep
#pragma vector always
    for (t4=lbv;t4<=ubv;t4++) {
      O[0][t2][t3][t4] = bias[t2];;
    }
  }
}
for (t2=0;t2<=15;t2++) {
  for (t3=0;t3<=55;t3++) {
    for (t4=0;t4<=63;t4++) {
      for (t5=2*t4;t5<=2*t4+2;t5++) {
        for (t6=2*t4+2*t5;t6<=2*t4+2*t5+2;t6++) {
          lbv=0;
          ubv=55;
#pragma ivdep
#pragma vector always
          for (t7=lbv;t7<=ubv;t7++) {
            O[0][t2][t3][t7] += I[0][t4][t3 + (-2*t4+t5)][t7 + (-2*t4-2*t5+t6)] * W[t2][t4][(-2*t4+t5)][(-2*t4-2*t5+t6)];;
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
    for (c = 0; c < 64; c++)
      for (y = 0; y < 56 + 2; y++)
        for (x = 0; x < 56 + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= 56 && x >= 1 && x <= 56)
                              ? in_val(n, c, y - 1, x - 1)
                              : 0.0f;
  for (k = 0; k < 16; k++) {
    bias[k] = b_val(k);
    for (c = 0; c < 64; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  }
  for (n = 0; n < 1; n++)
    for (k = 0; k < 16; k++)
      for (y = 0; y < 56; y++)
        for (x = 0; x < 56; x++)
          O[n][k][y][x] = 12345.0f;
  conv_nchw();
  for (n = 0; n < 1; n++)
    for (k = 0; k < 16; k++)
      for (y = 0; y < 56; y++)
        for (x = 0; x < 56; x++)
          sum += (double)O[n][k][y][x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
