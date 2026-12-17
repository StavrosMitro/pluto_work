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
  int t1;
  int t2;
  int t3;
  int t4;
  int t5;
  int t6;
  int t7;
  int t8;
  int t9;
  int t10;
  int t11;
  int t12;
  int t13;
  int t14;
  int t15;
  int t16;
  int t17;
  int t18;
  int t19;
  int t20;
  int t21;
  int t22;
  int t23;
  int t24;
  register int lbv;
  register int ubv;
  #pragma scop
  for (t11 = 0; t11 <= 31; t11++)
  {
    for (t13 = 0; t13 <= 31; t13++)
    {
      for (t15 = 0; t15 <= 31; t15++)
      {
        for (t17 = 0; t17 <= 31; t17++)
        {
          for (t20 = 0; t20 <= 2; t20++)
          {
            for (t22 = 0; t22 <= 2; t22++)
            {
              #pragma ivdep
              #pragma vector always
              for (t23 = 0; t23 <= 31; t23++)
              {
                O[t11][t13][t17][t23] += I[t11][t15][t17 + t20][t23 + t22] * W[t13][t15][t20][t22];
                ;
              }

            }

          }

        }

      }

    }

  }

  #pragma endscop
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


