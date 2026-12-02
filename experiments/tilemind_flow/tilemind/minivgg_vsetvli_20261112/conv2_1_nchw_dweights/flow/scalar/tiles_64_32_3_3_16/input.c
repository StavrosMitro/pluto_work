#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][32][18][18];
float W[32][64][16][16];
float O[64][32][3][3];
void kernel(void)
{
  int k;
  int c;
  int r;
  int s;
  int n;
  int h;
  int w;
  #pragma scop
  for (int t11 = 0; t11 <= 63; t11++)
  {
    for (int t13 = 0; t13 <= 31; t13++)
    {
      for (int t15 = 0; t15 <= 2; t15++)
      {
        for (int t17 = 0; t17 <= 2; t17++)
        {
          for (int t19 = 0; t19 <= 31; t19++)
          {
            for (int t21 = 0; t21 <= 15; t21++)
            {
              #pragma tilemind reduction
              for (int t23 = 0; t23 <= 15; t23++)
              {
                O[t11][t13][t15][t17] += I[t19][t13][t15 + t21][t17 + t23] * W[t19][t11][t21][t23];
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


