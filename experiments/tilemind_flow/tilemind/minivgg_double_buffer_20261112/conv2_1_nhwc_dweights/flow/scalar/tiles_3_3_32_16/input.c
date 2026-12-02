#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][18][18][32];
float W[32][16][16][64];
float O[3][3][32][64];
void kernel(void)
{
  int k;
  int r;
  int s;
  int c;
  int n;
  int h;
  int w;
  #pragma scop
  for (int t12 = 0; t12 <= 2; t12++)
  {
    for (int t14 = 0; t14 <= 2; t14++)
    {
      for (int t16 = 0; t16 <= 31; t16++)
      {
        for (int t18 = 0; t18 <= 31; t18++)
        {
          for (int t20 = 0; t20 <= 15; t20++)
          {
            for (int t22 = 0; t22 <= 15; t22++)
            {
              #pragma ivdep
              #pragma vector always
              for (int t23 = 0; t23 <= 63; t23++)
              {
                O[t12][t14][t16][t23] += I[t18][t12 + t20][t14 + t22][t16] * W[t18][t20][t22][t23];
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


