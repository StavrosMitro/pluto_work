#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))
float I[32][34][34][32];
float W[3][3][32][32];
float bias[32];
float O[32][32][32][32];
float R[32][32][32][32];
void forward_relu(void)
{
  #pragma scop
  for (int t7 = 0; t7 <= 31; t7++)
  {
    for (int t8 = 0; t8 <= 31; t8++)
    {
      for (int t9 = 0; t9 <= 31; t9++)
      {
        #pragma ivdep
        #pragma vector always
        for (int t14 = 0; t14 <= 31; t14++)
        {
          O[t7][t8][t9][t14] = bias[t14];
          ;
        }

        for (int t11 = 0; t11 <= 2; t11++)
        {
          for (int t12 = 0; t12 <= 2; t12++)
          {
            for (int t13 = 0; t13 <= 31; t13++)
            {
              #pragma ivdep
              #pragma vector always
              for (int t14 = 0; t14 <= 31; t14++)
              {
                O[t7][t8][t9][t14] += I[t7][t8 + t11][t9 + t12][t13] * W[t11][t12][t13][t14];
                ;
              }

            }

          }

        }

        #pragma ivdep
        #pragma vector always
        for (int t14 = 0; t14 <= 31; t14++)
        {
          R[t7][t8][t9][t14] = (O[t7][t8][t9][t14] > 0.0f) ? (O[t7][t8][t9][t14]) : (0.0f);
          ;
        }

      }

    }

  }

  #pragma endscop
}


