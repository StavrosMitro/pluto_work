#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
extern float I[32][32][1158];
extern float W[32][32][3][3];
extern float O[32][32][1088];
void dinput(void);
float I[32][32][1158];
float W[32][32][3][3];
float O[32][32][1088];
void dinput(void)
{
  int n;
  int c;
  int t;
  int k;
  int r;
  int s;
  for (n = 0; n < 32; n++)
    for (c = 0; c < 32; c++)
    for (t = 0; t < 1088; t++)
    O[n][c][t] = 0.0f;



  #pragma scop
  for (int t9 = 0; t9 <= 31; t9++)
  {
    for (int t11 = 0; t11 <= 31; t11++)
    {
      for (int t14 = 0; t14 <= 31; t14++)
      {
        for (int t16 = 0; t16 <= 2; t16++)
        {
          for (int t18 = 0; t18 <= 2; t18++)
          {
            #pragma ivdep
            #pragma vector always
            for (int t19 = 0; t19 <= 1087; t19++)
            {
              O[t9][t11][t19] += I[t9][t14][(t19 + (34 * t16)) + t18] * W[t11][t14][t16][t18];
              ;
            }

          }

        }

      }

    }

  }

  #pragma endscop
}


