#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][64][16 + 2][16 + 2];
float W[64][64][3][3];
float bias[64];
float O[1][64][16][16];
void conv_nchw(void)
{
  int b,k,oj,oi,c,r,s;
  (void)b;
 
    for(k=0;k<64;k++)
      for(oj=0;oj<16;oj++)
        for(oi=0;oi<16;oi++) O[0][k][oj][oi]=bias[k];
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
 register int lbv, ubv;
for (t2=0;t2<=63;t2++) {
  for (t4=0;t4<=2;t4++) {
    t6 = 0;
    for (;t6<=2;t6++) {
      for (t8=0;t8<=1;t8++) {
        for (t12=0;t12<=63;t12++) {
          for (t15=15*t8;t15<=min(15,15*t8+14);t15++) {
            for (t17=0;t17<=15;t17++) {
              O[0][t12][t15][t17] += (I[0][t2][t4 + t15][t6 + t17] * W[t12][t2][t4][t6]);;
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
    for (c = 0; c < 64; c++)
      for (y = 0; y < 16 + 2; y++)
        for (x = 0; x < 16 + 2; x++)
          I[n][c][y][x] = (y >= 1 && y <= 16 && x >= 1 && x <= 16)
                              ? in_val(n, c, y - 1, x - 1)
                              : 0.0f;
  for (k = 0; k < 64; k++) {
    bias[k] = b_val(k);
    for (c = 0; c < 64; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  }
  for (n = 0; n < 1; n++)
    for (k = 0; k < 64; k++)
      for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
          O[n][k][y][x] = 12345.0f;
  conv_nchw();
  for (n = 0; n < 1; n++)
    for (k = 0; k < 64; k++)
      for (y = 0; y < 16; y++)
        for (x = 0; x < 16; x++)
          sum += (double)O[n][k][y][x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
