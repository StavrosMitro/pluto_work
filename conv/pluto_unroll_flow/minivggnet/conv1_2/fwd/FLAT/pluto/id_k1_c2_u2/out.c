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
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
 register int lbv, ubv;
for (t2=0;t2<=31-1;t2+=2) {
  for (t4=0;t4<=16;t4++) {
    lbv=64*t4;
    ubv=64*t4+63;
#pragma ivdep
#pragma vector always
    for (t15=lbv;t15<=ubv;t15++) {
      F[0][t2][t15] = bias[t2];;
      F[0][(t2+1)][t15] = bias[(t2+1)];;
    }
    for (t6=0;t6<=15;t6++) {
      for (t10=2*t6;t10<=2*t6+1-1;t10+=2) {
        for (t12=0;t12<=2-1;t12+=2) {
          for (t14=0;t14<=2-1;t14+=2) {
            lbv=64*t4;
            ubv=64*t4+63;
#pragma ivdep
#pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[t2][t10][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[(t2+1)][t10][t12][t14]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[t2][(t10+1)][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[(t2+1)][(t10+1)][t12][t14]);;
              F[0][t2][t15] += (I[0][t10][t15 + 34 * (t12+1) + t14] * W[t2][t10][(t12+1)][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * (t12+1) + t14] * W[(t2+1)][t10][(t12+1)][t14]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + t14] * W[t2][(t10+1)][(t12+1)][t14]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + t14] * W[(t2+1)][(t10+1)][(t12+1)][t14]);;
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + (t14+1)] * W[t2][t10][t12][(t14+1)]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * t12 + (t14+1)] * W[(t2+1)][t10][t12][(t14+1)]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * t12 + (t14+1)] * W[t2][(t10+1)][t12][(t14+1)]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * t12 + (t14+1)] * W[(t2+1)][(t10+1)][t12][(t14+1)]);;
              F[0][t2][t15] += (I[0][t10][t15 + 34 * (t12+1) + (t14+1)] * W[t2][t10][(t12+1)][(t14+1)]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * (t12+1) + (t14+1)] * W[(t2+1)][t10][(t12+1)][(t14+1)]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + (t14+1)] * W[t2][(t10+1)][(t12+1)][(t14+1)]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + (t14+1)] * W[(t2+1)][(t10+1)][(t12+1)][(t14+1)]);;
            }
          }
          for (;t14<=2;t14++) {
            lbv=64*t4;
            ubv=64*t4+63;
#pragma ivdep
#pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[t2][t10][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[(t2+1)][t10][t12][t14]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[t2][(t10+1)][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[(t2+1)][(t10+1)][t12][t14]);;
              F[0][t2][t15] += (I[0][t10][t15 + 34 * (t12+1) + t14] * W[t2][t10][(t12+1)][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * (t12+1) + t14] * W[(t2+1)][t10][(t12+1)][t14]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + t14] * W[t2][(t10+1)][(t12+1)][t14]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * (t12+1) + t14] * W[(t2+1)][(t10+1)][(t12+1)][t14]);;
            }
          }
        }
        for (;t12<=2;t12++) {
          for (t14=0;t14<=2;t14++) {
            lbv=64*t4;
            ubv=64*t4+63;
#pragma ivdep
#pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[t2][t10][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[(t2+1)][t10][t12][t14]);;
              F[0][t2][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[t2][(t10+1)][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][(t10+1)][t15 + 34 * t12 + t14] * W[(t2+1)][(t10+1)][t12][t14]);;
            }
          }
        }
      }
      for (;t10<=2*t6+1;t10++) {
        for (t12=0;t12<=2;t12++) {
          for (t14=0;t14<=2;t14++) {
            lbv=64*t4;
            ubv=64*t4+63;
#pragma ivdep
#pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[t2][t10][t12][t14]);;
              F[0][(t2+1)][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[(t2+1)][t10][t12][t14]);;
            }
          }
        }
      }
    }
  }
}
for (;t2<=31;t2++) {
  for (t4=0;t4<=16;t4++) {
    lbv=64*t4;
    ubv=64*t4+63;
#pragma ivdep
#pragma vector always
    for (t15=lbv;t15<=ubv;t15++) {
      F[0][t2][t15] = bias[t2];;
    }
    for (t6=0;t6<=15;t6++) {
      for (t10=2*t6;t10<=2*t6+1;t10++) {
        for (t12=0;t12<=2;t12++) {
          for (t14=0;t14<=2;t14++) {
            lbv=64*t4;
            ubv=64*t4+63;
#pragma ivdep
#pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              F[0][t2][t15] += (I[0][t10][t15 + 34 * t12 + t14] * W[t2][t10][t12][t14]);;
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
