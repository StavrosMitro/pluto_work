#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][64][((16 +2)*(16 +2)+2)];
extern float W[64][64][3][3];
extern float O[32][64][(16*(16 +2))];
void dinput(void);
float I[32][64][((16 +2)*(16 +2)+2)];
float W[64][64][3][3];
float O[32][64][(16*(16 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<32;n++) for(c=0;c<64;c++)
    for(t=0;t<(16*(16 +2));t++) O[n][c][t]=0.0f;
  {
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
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 2; t2++)
  {
    for (t9 = 12 * t2; t9 <= min(31, (12 * t2) + 11); t9++)
    {
      for (t11 = 0; t11 <= 63; t11++)
      {
        for (t14 = 0; t14 <= 63; t14++)
        {
          for (t16 = 0; t16 <= 2; t16++)
          {
            for (t18 = 0; t18 <= 2; t18++)
            {
              lbv = 0;
              ubv = 287;
              for (t19 = lbv; t19 <= ubv; t19++)
              {
                O[t9][t11][t19] += I[t9][t14][(t19 + (18 * t16)) + t18] * W[t11][t14][t16][t18];
              }

            }

          }

        }

      }

    }

  }

}

}
