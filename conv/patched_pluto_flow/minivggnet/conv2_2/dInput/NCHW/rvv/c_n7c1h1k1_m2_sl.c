// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][64][16 +2][16 +2];
extern float W[64][64][3][3];
extern float O[32][64][16][16];
void dp_c_n7c1h1k1_m2_sl(void);
void dp_c_n7c1h1k1_m2_sl(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)16));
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
  for (t2 = 0; t2 <= 2; t2++) {
    for (t11 = 13 * t2; t11 <= (min(31, (13 * t2) + 12) - 6); t11 += 7) {
      for (t13 = 0; t13 <= 63; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v14, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v14", "v15");
              float dq_scalar_1 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_1) : "v0", "v1");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v16", "v17");
              asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v18", "v19");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 0][di_x + 0]) : "memory", "v20", "v21");
              float dq_scalar_2 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_2) : "v0", "v1");
              float dq_scalar_3 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(dq_scalar_3) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v20" :: "f"(dq_scalar_1) : "v2", "v3");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 2][t18][t15 + 0][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_2) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_3) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(dq_scalar_1) : "v4", "v5");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 3][t18][t15 + 0][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_2) : "v4", "v5");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_3) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v20" :: "f"(dq_scalar_1) : "v6", "v7");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 4][t18][t15 + 0][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_2) : "v6", "v7");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_3) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(dq_scalar_1) : "v8", "v9");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 5][t18][t15 + 0][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_2) : "v8", "v9");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_3) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v20" :: "f"(dq_scalar_1) : "v10", "v11");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 6][t18][t15 + 0][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_2) : "v10", "v11");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_3) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v18" :: "f"(dq_scalar_1) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v12, %0, v14" :: "f"(dq_scalar_2) : "v12", "v13");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dq_scalar_3) : "v12", "v13");
              float dq_scalar_4 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v20" :: "f"(dq_scalar_4) : "v0", "v1");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 1][di_x + 0]) : "memory", "v18", "v19");
              float dq_scalar_5 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_5) : "v0", "v1");
              float dq_scalar_6 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_6) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dq_scalar_4) : "v2", "v3");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 2][t18][t15 + 1][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_5) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_6) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v20" :: "f"(dq_scalar_4) : "v4", "v5");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 3][t18][t15 + 1][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_5) : "v4", "v5");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_6) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_4) : "v6", "v7");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 4][t18][t15 + 1][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_5) : "v6", "v7");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_6) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v20" :: "f"(dq_scalar_4) : "v8", "v9");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 5][t18][t15 + 1][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_5) : "v8", "v9");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_6) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dq_scalar_4) : "v10", "v11");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 6][t18][t15 + 1][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_5) : "v10", "v11");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_6) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v20" :: "f"(dq_scalar_4) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 1][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 1][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v12, %0, v14" :: "f"(dq_scalar_5) : "v12", "v13");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dq_scalar_6) : "v12", "v13");
              float dq_scalar_7 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(dq_scalar_7) : "v0", "v1");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 2][di_x + 0]) : "memory", "v20", "v21");
              float dq_scalar_8 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_8) : "v0", "v1");
              float dq_scalar_9 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_9) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v20" :: "f"(dq_scalar_7) : "v2", "v3");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 2][t18][t15 + 2][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_8) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_9) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(dq_scalar_7) : "v4", "v5");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 2][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 3][t18][t15 + 2][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_8) : "v4", "v5");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_9) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v20" :: "f"(dq_scalar_7) : "v6", "v7");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 3][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 4][t18][t15 + 2][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_8) : "v6", "v7");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_9) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(dq_scalar_7) : "v8", "v9");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 4][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v20, (%0)" :: "r"(&I[t11 + 5][t18][t15 + 2][di_x + 0]) : "memory", "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_8) : "v8", "v9");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_9) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v20" :: "f"(dq_scalar_7) : "v10", "v11");
              asm volatile("vfslide1down.vf v14, v20, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 5][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 6][t18][t15 + 2][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_8) : "v10", "v11");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_9) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v18" :: "f"(dq_scalar_7) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v18, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 2][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11 + 6][t18][t15 + 2][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vfmacc.vf v12, %0, v14" :: "f"(dq_scalar_8) : "v12", "v13");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dq_scalar_9) : "v12", "v13");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11 + 3][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11 + 4][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 5][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11 + 6][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
    for (; t11 <= min(31, (13 * t2) + 12); t11++) {
      for (t13 = 0; t13 <= 63; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v2, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][0][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v8, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][0][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t13][t18][0][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t13][t18][1][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v2, v8, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v2", "v3");
              asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v4", "v5");
              asm volatile("vle32.v v6, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][1][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][1][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t13][t18][2][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v2, v6, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v2", "v3");
              asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t13][t18][2][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][2][2]) : "v0", "v1");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
