// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][32][32 +2][32 +2];
extern float W[32][32][3][3];
extern float O[32][32][32][32];
void dp_c_n1c16h1k1_m1_sl(void);
void dp_c_n1c16h1k1_m1_sl(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)32));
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
  for (t2 = 0; t2 <= 4; t2++) {
    for (t11 = 7 * t2; t11 <= min(31, (7 * t2) + 6); t11++) {
      for (t13 = 0; t13 <= (31 - 15); t13 += 16) {
        for (t15 = 0; t15 <= 31; t15++) {
          for (di_x = 0; di_x <= (31); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0");
            asm volatile("vmv.v.i v1, 0" ::: "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2");
            asm volatile("vmv.v.i v3, 0" ::: "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4");
            asm volatile("vmv.v.i v5, 0" ::: "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6");
            asm volatile("vmv.v.i v7, 0" ::: "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8");
            asm volatile("vmv.v.i v9, 0" ::: "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10");
            asm volatile("vmv.v.i v11, 0" ::: "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12");
            asm volatile("vmv.v.i v13, 0" ::: "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14");
            asm volatile("vmv.v.i v15, 0" ::: "v15");
            for (t18 = 0; t18 <= 31; t18++) {
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v16");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[t13][t18][0][0]) : "v0");
              asm volatile("vfslide1down.vf v17, v16, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v17");
              asm volatile("vfslide1down.vf v18, v17, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v18");
              asm volatile("vle32.v v19, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v19");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[t13 + 1][t18][0][0]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[t13 + 2][t18][0][0]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[t13 + 3][t18][0][0]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[t13 + 4][t18][0][0]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[t13 + 5][t18][0][0]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[t13 + 6][t18][0][0]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[t13 + 7][t18][0][0]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[t13 + 8][t18][0][0]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[t13 + 9][t18][0][0]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[t13 + 10][t18][0][0]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[t13 + 11][t18][0][0]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[t13 + 12][t18][0][0]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[t13 + 13][t18][0][0]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[t13 + 14][t18][0][0]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(W[t13 + 15][t18][0][0]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[t13][t18][0][1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[t13 + 1][t18][0][1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[t13 + 2][t18][0][1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[t13 + 3][t18][0][1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[t13 + 4][t18][0][1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[t13 + 5][t18][0][1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[t13 + 6][t18][0][1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[t13 + 7][t18][0][1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[t13 + 8][t18][0][1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[t13 + 9][t18][0][1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[t13 + 10][t18][0][1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[t13 + 11][t18][0][1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[t13 + 12][t18][0][1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[t13 + 13][t18][0][1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[t13 + 14][t18][0][1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[t13 + 15][t18][0][1]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[t13][t18][0][2]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[t13 + 1][t18][0][2]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[t13 + 2][t18][0][2]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[t13 + 3][t18][0][2]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[t13 + 4][t18][0][2]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v18" :: "f"(W[t13 + 5][t18][0][2]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[t13 + 6][t18][0][2]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v18" :: "f"(W[t13 + 7][t18][0][2]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[t13 + 8][t18][0][2]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v18" :: "f"(W[t13 + 9][t18][0][2]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[t13 + 10][t18][0][2]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[t13 + 11][t18][0][2]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[t13 + 12][t18][0][2]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[t13 + 13][t18][0][2]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[t13 + 14][t18][0][2]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v18" :: "f"(W[t13 + 15][t18][0][2]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v19" :: "f"(W[t13][t18][1][0]) : "v0");
              asm volatile("vfslide1down.vf v16, v19, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v16");
              asm volatile("vfslide1down.vf v17, v16, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v18");
              asm volatile("vfmacc.vf v1, %0, v19" :: "f"(W[t13 + 1][t18][1][0]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v19" :: "f"(W[t13 + 2][t18][1][0]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v19" :: "f"(W[t13 + 3][t18][1][0]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v19" :: "f"(W[t13 + 4][t18][1][0]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v19" :: "f"(W[t13 + 5][t18][1][0]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v19" :: "f"(W[t13 + 6][t18][1][0]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v19" :: "f"(W[t13 + 7][t18][1][0]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v19" :: "f"(W[t13 + 8][t18][1][0]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v19" :: "f"(W[t13 + 9][t18][1][0]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v19" :: "f"(W[t13 + 10][t18][1][0]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v19" :: "f"(W[t13 + 11][t18][1][0]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v19" :: "f"(W[t13 + 12][t18][1][0]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v19" :: "f"(W[t13 + 13][t18][1][0]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v19" :: "f"(W[t13 + 14][t18][1][0]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v19" :: "f"(W[t13 + 15][t18][1][0]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[t13][t18][1][1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[t13 + 1][t18][1][1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[t13 + 2][t18][1][1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[t13 + 3][t18][1][1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[t13 + 4][t18][1][1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[t13 + 5][t18][1][1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[t13 + 6][t18][1][1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[t13 + 7][t18][1][1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[t13 + 8][t18][1][1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[t13 + 9][t18][1][1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[t13 + 10][t18][1][1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[t13 + 11][t18][1][1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[t13 + 12][t18][1][1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[t13 + 13][t18][1][1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[t13 + 14][t18][1][1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(W[t13 + 15][t18][1][1]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[t13][t18][1][2]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[t13 + 1][t18][1][2]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[t13 + 2][t18][1][2]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[t13 + 3][t18][1][2]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[t13 + 4][t18][1][2]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[t13 + 5][t18][1][2]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[t13 + 6][t18][1][2]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[t13 + 7][t18][1][2]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[t13 + 8][t18][1][2]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[t13 + 9][t18][1][2]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[t13 + 10][t18][1][2]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[t13 + 11][t18][1][2]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[t13 + 12][t18][1][2]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[t13 + 13][t18][1][2]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[t13 + 14][t18][1][2]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[t13 + 15][t18][1][2]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[t13][t18][2][0]) : "v0");
              asm volatile("vfslide1down.vf v16, v18, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v16");
              asm volatile("vfslide1down.vf v17, v16, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v17");
              asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[t13 + 1][t18][2][0]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[t13 + 2][t18][2][0]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[t13 + 3][t18][2][0]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[t13 + 4][t18][2][0]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v18" :: "f"(W[t13 + 5][t18][2][0]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[t13 + 6][t18][2][0]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v18" :: "f"(W[t13 + 7][t18][2][0]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[t13 + 8][t18][2][0]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v18" :: "f"(W[t13 + 9][t18][2][0]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[t13 + 10][t18][2][0]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[t13 + 11][t18][2][0]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[t13 + 12][t18][2][0]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[t13 + 13][t18][2][0]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[t13 + 14][t18][2][0]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v18" :: "f"(W[t13 + 15][t18][2][0]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[t13][t18][2][1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[t13 + 1][t18][2][1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[t13 + 2][t18][2][1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[t13 + 3][t18][2][1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[t13 + 4][t18][2][1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[t13 + 5][t18][2][1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[t13 + 6][t18][2][1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[t13 + 7][t18][2][1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[t13 + 8][t18][2][1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[t13 + 9][t18][2][1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[t13 + 10][t18][2][1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[t13 + 11][t18][2][1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[t13 + 12][t18][2][1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[t13 + 13][t18][2][1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[t13 + 14][t18][2][1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(W[t13 + 15][t18][2][1]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[t13][t18][2][2]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[t13 + 1][t18][2][2]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[t13 + 2][t18][2][2]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[t13 + 3][t18][2][2]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[t13 + 4][t18][2][2]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[t13 + 5][t18][2][2]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[t13 + 6][t18][2][2]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[t13 + 7][t18][2][2]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[t13 + 8][t18][2][2]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[t13 + 9][t18][2][2]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[t13 + 10][t18][2][2]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[t13 + 11][t18][2][2]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[t13 + 12][t18][2][2]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[t13 + 13][t18][2][2]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[t13 + 14][t18][2][2]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[t13 + 15][t18][2][2]) : "v15");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v1, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13 + 2][t15][di_x]) : "memory");
            asm volatile("vse32.v v3, (%0)" :: "r"(&O[t11][t13 + 3][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13 + 4][t15][di_x]) : "memory");
            asm volatile("vse32.v v5, (%0)" :: "r"(&O[t11][t13 + 5][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13 + 6][t15][di_x]) : "memory");
            asm volatile("vse32.v v7, (%0)" :: "r"(&O[t11][t13 + 7][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11][t13 + 8][t15][di_x]) : "memory");
            asm volatile("vse32.v v9, (%0)" :: "r"(&O[t11][t13 + 9][t15][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11][t13 + 10][t15][di_x]) : "memory");
            asm volatile("vse32.v v11, (%0)" :: "r"(&O[t11][t13 + 11][t15][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11][t13 + 12][t15][di_x]) : "memory");
            asm volatile("vse32.v v13, (%0)" :: "r"(&O[t11][t13 + 13][t15][di_x]) : "memory");
            asm volatile("vse32.v v14, (%0)" :: "r"(&O[t11][t13 + 14][t15][di_x]) : "memory");
            asm volatile("vse32.v v15, (%0)" :: "r"(&O[t11][t13 + 15][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 31; t13++) {
        for (t15 = 0; t15 <= 31; t15++) {
          for (di_x = 0; di_x <= (31); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0");
            for (t18 = 0; t18 <= 31; t18++) {
              asm volatile("vle32.v v1, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t13][t18][0][0]) : "v0");
              asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v2");
              asm volatile("vfslide1down.vf v3, v2, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v3");
              asm volatile("vle32.v v4, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v4");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][0][1]) : "v0");
              asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[t13][t18][0][2]) : "v0");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][1][0]) : "v0");
              asm volatile("vfslide1down.vf v1, v4, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v1");
              asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v2");
              asm volatile("vle32.v v3, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v3");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t13][t18][1][1]) : "v0");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][1][2]) : "v0");
              asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[t13][t18][2][0]) : "v0");
              asm volatile("vfslide1down.vf v1, v3, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v1");
              asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v2");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[t13][t18][2][1]) : "v0");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][2][2]) : "v0");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
