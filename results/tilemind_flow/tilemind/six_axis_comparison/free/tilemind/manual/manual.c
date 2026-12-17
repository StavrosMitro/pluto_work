#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[1][16][16][256];
float W[3][3][256][512];
float bias[512];
float O[1][7][7][512];
void conv_kernel(void)
{
  #pragma scop
  for (int ojT = 0; ojT < 7; ojT += 7)
  {
    for (int oiT = 0; oiT < 7; oiT += 7)
    {
      for (int rT = 0; rT < 3; rT += 1)
      {
        for (int sT = 0; sT < 3; sT += 3)
        {
          for (int cT = 0; cT < 256; cT += 256)
          {
            for (int kT = 0; kT < 512; kT += 512)
            {
              for (int oj = ojT; oj < min(7, ojT + 7); oj++)
              {
                for (int oi = oiT; oi < min(7, oiT + 7); oi++)
                {
                  #pragma ivdep
                  #pragma vector always
                  for (int k = kT; k < min(512, kT + 512); k++)
                  {
                    float partial = O[0][oj][oi][k];
                    for (int r = rT; r < min(3, rT + 1); r++)
                    {
                      for (int s = sT; s < min(3, sT + 3); s++)
                      {
                        for (int c = cT; c < min(256, cT + 256); c++)
                        {
                          partial += W[r][s][c][k] * I[0][(2 * oj) + r][(2 * oi) + s][c];
                        }

                      }

                    }

                    O[0][oj][oi][k] = partial;
                  }

                }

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
static float in_val(int c, int y, int x)
{
  return (float) (((((c * 5) + (y * 3)) + x) % 7) - 3);
}

static float w_val(int k, int c, int r, int s)
{
  return (float) ((((((k * 3) + (c * 5)) + (r * 7)) + (s * 11)) % 5) - 2);
}

static float b_val(int k)
{
  return (float) ((k % 3) - 1);
}

static double o_wgt(int k, int y, int x)
{
  return (double) (((((k * 31) + (y * 7)) + x) % 13) + 1);
}

int main(void)
{
  int k;
  int c;
  int y;
  int x;
  int r;
  int s;
  int oj;
  int oi;
  double sum = 0.0;
  double ref = 0.0;
  int bad = 0;
  for (y = 0; y < 16; y++)
    for (x = 0; x < 16; x++)
    for (c = 0; c < 256; c++)
    I[0][y][x][c] = ((((y >= 1) && (y <= (2 * 7))) && (x >= 1)) && (x <= (2 * 7))) ? (in_val(c, y - 1, x - 1)) : (0.0f);



  for (k = 0; k < 512; k++)
    for (c = 0; c < 256; c++)
    for (r = 0; r < 3; r++)
    for (s = 0; s < 3; s++)
    W[r][s][c][k] = w_val(k, c, r, s);




  for (k = 0; k < 512; k++)
    bias[k] = b_val(k);

  for (oj = 0; oj < 7; oj++)
    for (oi = 0; oi < 7; oi++)
    for (k = 0; k < 512; k++)
    O[0][oj][oi][k] = b_val(k);



  conv_kernel();
  for (k = 0; k < 512; k++)
    for (oj = 0; oj < 7; oj++)
    for (oi = 0; oi < 7; oi++)
  {
    double acc = b_val(k);
    for (c = 0; c < 256; c++)
      for (r = 0; r < 3; r++)
      for (s = 0; s < 3; s++)
    {
      y = ((2 * oj) + r) - 1;
      x = ((2 * oi) + s) - 1;
      if ((((y >= 0) && (y < (2 * 7))) && (x >= 0)) && (x < (2 * 7)))
        acc += ((double) in_val(c, y, x)) * w_val(k, c, r, s);
    }



    if (((double) O[0][oj][oi][k]) != acc)
      bad++;
    sum += ((double) O[0][oj][oi][k]) * o_wgt(k, oj, oi);
    ref += acc * o_wgt(k, oj, oi);
  }



  printf("checksum %.1f reference %.1f\n", sum, ref);
  return (sum != ref) || bad;
}


