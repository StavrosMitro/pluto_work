#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[16][32][((32 +2)*(32 +2)+2)];
extern float W[32][32][3][3];
extern float O[16][32][(32*(32 +2))];
void dinput(void);
float I[16][32][((32 +2)*(32 +2)+2)];
float W[32][32][3][3];
float O[16][32][(32*(32 +2))];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<16;n++) for(c=0;c<32;c++)
    for(t=0;t<(32*(32 +2));t++) O[n][c][t]=0.0f;
  int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;
 register int lbv, ubv;
for (t2=0;t2<=2;t2++) {
  for (t9=7*t2;t9<=min(15,7*t2+6);t9++) {
    for (t11=0;t11<=31;t11++) {
      for (t14=0;t14<=31;t14++) {
        for (t16=0;t16<=2;t16++) {
          for (t18=0;t18<=2;t18++) {
            lbv=0;
            ubv=1087;
#pragma ivdep
#pragma vector always
            for (t19=lbv;t19<=ubv;t19++) {
              O[t9][t11][t19] += (I[t9][t14][t19 + 34 * t16 + t18] * W[t11][t14][t16][t18]);;
            }
          }
        }
      }
    }
  }
}
}
