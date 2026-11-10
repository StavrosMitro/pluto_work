#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[16][16 +2][16 +2][64];
extern float W[3][3][64][64];
extern float O[16][16][16][64];
void dinput(void);
float I[16][16 +2][16 +2][64];
float W[3][3][64][64];
float O[16][16][16][64];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<16;n++) for(h=0;h<16;h++)
    for(w=0;w<16;w++) for(c=0;c<64;c++) O[n][h][w][c]=0.0f;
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
  int t21;
  int t22;
  int t23;
  int t24;
  register int lbv;
  register int ubv;
  for (t2 = 0; t2 <= 1; t2++)
  {
    for (t11 = 13 * t2; t11 <= min(15, (13 * t2) + 12); t11++)
    {
      for (t13 = 0; t13 <= 15; t13++)
      {
        for (t15 = 0; t15 <= 15; t15++)
        {
          for (t18 = 0; t18 <= 63; t18++)
          {
            for (t20 = 0; t20 <= 2; t20++)
            {
              for (t22 = 0; t22 <= 2; t22++)
              {
                lbv = 0;
                ubv = 63;
                for (t23 = lbv; t23 <= ubv; t23++)
                {
                  O[t11][t13][t15][t23] += I[t11][t13 + t20][t15 + t22][t18] * W[t20][t22][t18][t23];
                }

              }

            }

          }

        }

      }

    }

  }

}

}
