// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[16][64][((16 +2)*(16 +2)+2)];
extern float W[64][64][3][3];
extern float O[16][64][(16*(16 +2))];
void dp_c_n1c1k1_m1_sl(void);
void dp_c_n1c1k1_m1_sl(void) {
size_t vl; long di_x;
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
  for (t2 = 0; t2 <= 1; t2++) {
    for (t9 = 12 * t2; t9 <= min(15, (12 * t2) + 11); t9++) {
      for (t11 = 0; t11 <= 63; t11++) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl));
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v1, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v1");
            asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t11][t14][0][0]) : "v0");
            asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v2");
            asm volatile("vfslide1down.vf v3, v2, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v3");
            asm volatile("vle32.v v4, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v4");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][0][1]) : "v0");
            asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[t11][t14][0][2]) : "v0");
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t11][t14][1][0]) : "v0");
            asm volatile("vfslide1down.vf v1, v4, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v1");
            asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v2");
            asm volatile("vle32.v v3, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v3");
            asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t11][t14][1][1]) : "v0");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][1][2]) : "v0");
            asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[t11][t14][2][0]) : "v0");
            asm volatile("vfslide1down.vf v1, v3, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v1");
            asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v2");
            asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t11][t14][2][1]) : "v0");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][2][2]) : "v0");
          }
          asm volatile("vse32.v v0, (%0)" :: "r"(&O[t9][t11][di_x]) : "memory");
        }
      }
    }
  }
}
