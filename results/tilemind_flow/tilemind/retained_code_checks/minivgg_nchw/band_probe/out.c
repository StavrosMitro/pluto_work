#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][32][34][34];
float W[32][32][3][3];
float O[32][32][32][32];
void conv_kernel(void)
{
  int n;
  int k;
  int c;
  int oj;
  int oi;
  int r;
  int s;
  (void) n;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;
 register int lbv, ubv;
for (t5=0;t5<=31;t5++) {
  for (t6=0;t6<=31;t6++) {
    for (t7=0;t7<=31;t7++) {
      for (t8=0;t8<=31;t8++) {
        for (t9=0;t9<=2;t9++) {
          for (t10=0;t10<=2;t10++) {
            lbv=0;
            ubv=31;
#pragma ivdep
#pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              O[t5][t6][t8][t11] += (I[t5][t7][t8 + t9][t10 + t11] * W[t6][t7][t9][t10]);;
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
  return (float) ((((((n * 7) + (c * 5)) + (y * 3)) + x) % 7) - 3);
}

static float w_val(int k, int c, int r, int s)
{
  return (float) ((((((k * 3) + (c * 5)) + (r * 7)) + (s * 11)) % 5) - 2);
}

static float b_val(int k)
{
  return (float) ((k % 3) - 1);
}

static double o_wgt(int n, int k, int y, int x)
{
  return (double) ((((((n * 131) + (k * 31)) + (y * 7)) + x) % 13) + 1);
}

int main(void)
{
  int n;
  int k;
  int c;
  int y;
  int x;
  int r;
  int s;
  double sum = 0.0;
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
    for (y = 0; y < 34; y++)
    for (x = 0; x < 34; x++)
    I[n][c][y][x] = ((((y >= 1) && (y <= 32)) && (x >= 1)) && (x <= 32)) ? (in_val(n, c, y - 1, x - 1)) : (0.0f);




  for (k = 0; k < 32; k++)
    for (c = 0; c < 32; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    W[k][c][r][s] = w_val(k, c, r, s);




  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
    for (y = 0; y < 32; y++)
    for (x = 0; x < 32; x++)
    O[n][k][y][x] = b_val(k);




  conv_kernel();
  for (n = 0; n < 32; n++)
    for (k = 0; k < 32; k++)
    for (y = 0; y < 32; y++)
    for (x = 0; x < 32; x++)
    sum += ((double) O[n][k][y][x]) * o_wgt(n, k, y, x);




  printf("checksum %.1f\n", sum);
  return 0;
}


