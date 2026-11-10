#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

float I[1][((32 + 16 - 1) / 16)][32 + 2][32 + 2][16];
float W[((32 + 16 - 1) / 16)][((32 + 16 - 1) / 16)][3][3][16][16];
float bias[((32 + 16 - 1) / 16)][16];
float O[1][((32 + 16 - 1) / 16)][32][32][16];
void conv_kernel(void) {
  int n,kb,cb,oj,oi,r,s,cc,kk;
  (void)n; (void)kb; (void)cb;
  for (kb = 0; kb < ((32 + 16 - 1) / 16); kb++) for(oj=0;oj<32;oj++) for(oi=0;oi<32;oi++) for(kk=0;kk<16;kk++) O[0][kb][oj][oi][kk]=bias[kb][kk];
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;
 register int lbv, ubv;
for (t1=0;t1<=31;t1++) {
  for (t2=0;t2<=31;t2++) {
    for (t10=0;t10<=1-1;t10+=2) {
      for (t11=0;t11<=1;t11++) {
        for (t12=2*t11;t12<=2*t11+2;t12++) {
          for (t13=2*t11+2*t12;t13<=2*t11+2*t12+2;t13++) {
            for (t14=0;t14<=15-1;t14+=2) {
              lbv=0;
              ubv=15;
#pragma ivdep
#pragma vector always
              for (t15=lbv;t15<=ubv;t15++) {
                O[0][t10][t1][t2][t15] += (W[t10][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][t14]);;
                O[0][(t10+1)][t1][t2][t15] += (W[(t10+1)][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][t14]);;
                O[0][t10][t1][t2][t15] += (W[t10][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][(t14+1)][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][(t14+1)]);;
                O[0][(t10+1)][t1][t2][t15] += (W[(t10+1)][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][(t14+1)][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][(t14+1)]);;
              }
            }
            for (;t14<=15;t14++) {
              lbv=0;
              ubv=15;
#pragma ivdep
#pragma vector always
              for (t15=lbv;t15<=ubv;t15++) {
                O[0][t10][t1][t2][t15] += (W[t10][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][t14]);;
                O[0][(t10+1)][t1][t2][t15] += (W[(t10+1)][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][t14]);;
              }
            }
          }
        }
      }
    }
    for (;t10<=1;t10++) {
      for (t11=0;t11<=1;t11++) {
        for (t12=2*t11;t12<=2*t11+2;t12++) {
          for (t13=2*t11+2*t12;t13<=2*t11+2*t12+2;t13++) {
            for (t14=0;t14<=15;t14++) {
              lbv=0;
              ubv=15;
#pragma ivdep
#pragma vector always
              for (t15=lbv;t15<=ubv;t15++) {
                O[0][t10][t1][t2][t15] += (W[t10][t11][(-2*t11+t12)][(-2*t11-2*t12+t13)][t14][t15] * I[0][t11][(-2*t11+t12) + t1][(-2*t11-2*t12+t13) + t2][t14]);;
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
  for (kb = 0; kb < ((32 + 16 - 1) / 16); kb++)
    for (kk = 0; kk < 16; kk++) {
      ko = kb * 16 + kk;
      bias[kb][kk] = (ko < 32) ? b_val(ko) : 0.0f;
    }
  for (n = 0; n < 1; n++)
    for (kb = 0; kb < ((32 + 16 - 1) / 16); kb++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          for (kk = 0; kk < 16; kk++)
            O[n][kb][y][x][kk] = 12345.0f;
  conv_kernel();
  for (n = 0; n < 1; n++)
    for (ko = 0; ko < 32; ko++)
      for (y = 0; y < 32; y++)
        for (x = 0; x < 32; x++)
          sum += (double)O[n][ko / 16][y][x][ko % 16] * o_wgt(n, ko, y, x);
  printf("checksum %.1f\n", sum);
  return 0;
}
