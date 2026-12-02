#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][32][18][18];
float W[64][32][3][3];
float O[32][64][16][16];
float bias[64];
void kernel(void)
{
  int n;
  int k;
  int h;
  int w;
  int c;
  int r;
  int s;
  #pragma scop
  for (int t11 = 0; t11 <= 31; t11++)
  {
    for (int t13 = 0; t13 <= 63; t13++)
    {
      for (int t15 = 0; t15 <= 15; t15++)
      {
        for (int t18 = 0; t18 <= 31; t18++)
        {
          for (int t20 = 0; t20 <= 2; t20++)
          {
            for (int t22 = 0; t22 <= 2; t22++)
            {
              #pragma ivdep
              #pragma vector always
              for (int t23 = 0; t23 <= 15; t23++)
              {
                O[t11][t13][t15][t23] += I[t11][t18][t15 + t20][t23 + t22] * W[t13][t18][t20][t22];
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


