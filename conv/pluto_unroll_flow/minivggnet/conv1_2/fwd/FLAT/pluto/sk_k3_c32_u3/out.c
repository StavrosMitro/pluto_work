#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][32][(32 + 2) * (32 + 2) + 2];
float W[32][32][3][3];
float bias[32];
float F[1][32][(32 * (32 + 2))];
void conv_nchw_stream(void)
{
  int b, k, t, c, r, s;
  (void)b;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t2=0;t2<=10;t2++) {
  for (t3=0;t3<=16;t3++) {
    for (t4=3*t2;t4<=min(31,3*t2+2);t4++) {
      lbv=64*t3;
      ubv=64*t3+63;
#pragma ivdep
#pragma vector always
      for (t5=lbv;t5<=ubv;t5++) {
        F[0][t4][t5] = bias[t4];;
      }
    }
  }
}
for (t2=0;t2<=10;t2++) {
  for (t3=0;t3<=16;t3++) {
    for (t7=3*t2;t7<=(min(31,3*t2+2))-2;t7+=3) {
      for (t8=0;t8<=31;t8++) {
        for (t9=2*t8;t9<=2*t8+2;t9++) {
          for (t10=2*t8+2*t9;t10<=2*t8+2*t9+2-2;t10+=3) {
            lbv=64*t3;
            ubv=64*t3+63;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              F[0][t7][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t7][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              F[0][(t7+1)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[(t7+1)][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              F[0][(t7+2)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[(t7+2)][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              F[0][t7][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+1))] * W[t7][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+1))]);;
              F[0][(t7+1)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+1))] * W[(t7+1)][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+1))]);;
              F[0][(t7+2)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+1))] * W[(t7+2)][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+1))]);;
              F[0][t7][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+2))] * W[t7][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+2))]);;
              F[0][(t7+1)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+2))] * W[(t7+1)][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+2))]);;
              F[0][(t7+2)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+(t10+2))] * W[(t7+2)][t8][(-2*t8+t9)][(-2*t8-2*t9+(t10+2))]);;
            }
          }
          for (;t10<=2*t8+2*t9+2;t10++) {
            lbv=64*t3;
            ubv=64*t3+63;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              F[0][t7][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t7][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              F[0][(t7+1)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[(t7+1)][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
              F[0][(t7+2)][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[(t7+2)][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
            }
          }
        }
      }
    }
    for (;t7<=min(31,3*t2+2);t7++) {
      for (t8=0;t8<=31;t8++) {
        for (t9=2*t8;t9<=2*t8+2;t9++) {
          for (t10=2*t8+2*t9;t10<=2*t8+2*t9+2;t10++) {
            lbv=64*t3;
            ubv=64*t3+63;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              F[0][t7][t11] += (I[0][t8][t11 + 34 * (-2*t8+t9) + (-2*t8-2*t9+t10)] * W[t7][t8][(-2*t8+t9)][(-2*t8-2*t9+t10)]);;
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
  int n, k, c, y, x, r, s, t;
  double sum = 0.0;
  for (n = 0; n < 1; n++)
    for (c = 0; c < 32; c++) {
      for (y = 0; y < 32 + 2; y++)
        for (x = 0; x < 32 + 2; x++)
          I[n][c][y * (32 + 2) + x] = (y >= 1 && y <= 32 && x >= 1 && x <= 32)
                                    ? in_val(n, c, y - 1, x - 1)
                                    : 0.0f;
      I[n][c][(32 + 2) * (32 + 2)] = 0.0f;
      I[n][c][(32 + 2) * (32 + 2) + 1] = 0.0f;
    }
  for (k = 0; k < 32; k++) {
    bias[k] = b_val(k);
    for (c = 0; c < 32; c++)
      for (r = 0; r < 3; r++)
        for (s = 0; s < 3; s++)
          W[k][c][r][s] = w_val(k, c, r, s);
  }
  for (n = 0; n < 1; n++)
    for (k = 0; k < 32; k++)
      for (t = 0; t < (32 * (32 + 2)); t++)
        F[n][k][t] = 12345.0f;
  conv_nchw_stream();
  for (n = 0; n < 1; n++)
    for (k = 0; k < 32; k++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)F[n][k][y * (32 + 2) + x] * o_wgt(n, k, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
