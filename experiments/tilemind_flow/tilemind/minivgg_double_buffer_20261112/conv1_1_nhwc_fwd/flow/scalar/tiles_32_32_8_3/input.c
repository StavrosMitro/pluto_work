#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][34][34][3];
float W[3][3][3][32];
float O[32][32][32][32];
float bias[32];
void kernel(void)
{
  int n;
  int k;
  int h;
  int w;
  int r;
  int s;
  int c;
  #pragma scop
  for (int t11 = 0; t11 <= 31; t11++)
  {
    for (int t14 = 0; t14 <= 31; t14++)
    {
      for (int t16 = 0; t16 <= 31; t16++)
      {
        for (int t18 = 0; t18 <= 2; t18++)
        {
          for (int t20 = 0; t20 <= 2; t20++)
          {
            for (int t22 = 0; t22 <= 2; t22++)
            {
              #pragma ivdep
              #pragma vector always
              for (int t23 = 0; t23 <= 31; t23++)
              {
                O[t11][t14][t16][t23] += I[t11][t14 + t18][t16 + t20][t22] * W[t18][t20][t22][t23];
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


