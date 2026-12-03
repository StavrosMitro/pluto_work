// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][16 +2][16 +2][64];
extern float W[3][3][64][64];
extern float O[32][16][16][64];
void dp_c_n1h16w1k1_m1_db(void);
void dp_c_n1h16w1k1_m1_db(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)64));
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
    for (t11 = 13 * t2; t11 <= min(31, (13 * t2) + 12); t11++) {
      for (t13 = 0; t13 <= (15 - 15); t13 += 16) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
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
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v16, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v16");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0");
              asm volatile("vle32.v v17, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v17");
              float dq_scalar_1 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(dq_scalar_1) : "v1");
              float dq_scalar_2 = I[t11][(t13 + 2) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_2) : "v2");
              float dq_scalar_3 = I[t11][(t13 + 3) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(dq_scalar_3) : "v3");
              float dq_scalar_4 = I[t11][(t13 + 4) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_4) : "v4");
              float dq_scalar_5 = I[t11][(t13 + 5) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(dq_scalar_5) : "v5");
              float dq_scalar_6 = I[t11][(t13 + 6) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_6) : "v6");
              float dq_scalar_7 = I[t11][(t13 + 7) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(dq_scalar_7) : "v7");
              float dq_scalar_8 = I[t11][(t13 + 8) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_8) : "v8");
              float dq_scalar_9 = I[t11][(t13 + 9) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(dq_scalar_9) : "v9");
              float dq_scalar_10 = I[t11][(t13 + 10) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_10) : "v10");
              float dq_scalar_11 = I[t11][(t13 + 11) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(dq_scalar_11) : "v11");
              float dq_scalar_12 = I[t11][(t13 + 12) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dq_scalar_12) : "v12");
              float dq_scalar_13 = I[t11][(t13 + 13) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(dq_scalar_13) : "v13");
              float dq_scalar_14 = I[t11][(t13 + 14) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(dq_scalar_14) : "v14");
              float dq_scalar_15 = I[t11][(t13 + 15) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(dq_scalar_15) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0");
              asm volatile("vle32.v v16, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v16");
              float dq_scalar_16 = I[t11][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(dq_scalar_16) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(I[t11][(t13 + 2) + 0][t15 + 1][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(I[t11][(t13 + 3) + 0][t15 + 1][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(I[t11][(t13 + 4) + 0][t15 + 1][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(I[t11][(t13 + 5) + 0][t15 + 1][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(I[t11][(t13 + 6) + 0][t15 + 1][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(I[t11][(t13 + 7) + 0][t15 + 1][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(I[t11][(t13 + 8) + 0][t15 + 1][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(I[t11][(t13 + 9) + 0][t15 + 1][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(I[t11][(t13 + 10) + 0][t15 + 1][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(I[t11][(t13 + 11) + 0][t15 + 1][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(I[t11][(t13 + 12) + 0][t15 + 1][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(I[t11][(t13 + 13) + 0][t15 + 1][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(I[t11][(t13 + 14) + 0][t15 + 1][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(I[t11][(t13 + 15) + 0][t15 + 1][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0");
              asm volatile("vle32.v v17, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v17");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(I[t11][(t13 + 1) + 0][t15 + 2][t18]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(I[t11][(t13 + 2) + 0][t15 + 2][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(I[t11][(t13 + 3) + 0][t15 + 2][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(I[t11][(t13 + 4) + 0][t15 + 2][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(I[t11][(t13 + 5) + 0][t15 + 2][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(I[t11][(t13 + 6) + 0][t15 + 2][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(I[t11][(t13 + 7) + 0][t15 + 2][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(I[t11][(t13 + 8) + 0][t15 + 2][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(I[t11][(t13 + 9) + 0][t15 + 2][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(I[t11][(t13 + 10) + 0][t15 + 2][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(I[t11][(t13 + 11) + 0][t15 + 2][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(I[t11][(t13 + 12) + 0][t15 + 2][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(I[t11][(t13 + 13) + 0][t15 + 2][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(I[t11][(t13 + 14) + 0][t15 + 2][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(I[t11][(t13 + 15) + 0][t15 + 2][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(dq_scalar_1) : "v0");
              asm volatile("vle32.v v16, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v16");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(dq_scalar_2) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(dq_scalar_3) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(dq_scalar_4) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(dq_scalar_5) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(dq_scalar_6) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(dq_scalar_7) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(dq_scalar_8) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(dq_scalar_9) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(dq_scalar_10) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(dq_scalar_11) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(dq_scalar_12) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(dq_scalar_13) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(dq_scalar_14) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(dq_scalar_15) : "v14");
              float dq_scalar_17 = I[t11][(t13 + 15) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(dq_scalar_17) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_16) : "v0");
              asm volatile("vle32.v v17, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v17");
              float dq_scalar_18 = I[t11][(t13 + 1) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(dq_scalar_18) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(I[t11][(t13 + 2) + 1][t15 + 1][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(I[t11][(t13 + 3) + 1][t15 + 1][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(I[t11][(t13 + 4) + 1][t15 + 1][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(I[t11][(t13 + 5) + 1][t15 + 1][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(I[t11][(t13 + 6) + 1][t15 + 1][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(I[t11][(t13 + 7) + 1][t15 + 1][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(I[t11][(t13 + 8) + 1][t15 + 1][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(I[t11][(t13 + 9) + 1][t15 + 1][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(I[t11][(t13 + 10) + 1][t15 + 1][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(I[t11][(t13 + 11) + 1][t15 + 1][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(I[t11][(t13 + 12) + 1][t15 + 1][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(I[t11][(t13 + 13) + 1][t15 + 1][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(I[t11][(t13 + 14) + 1][t15 + 1][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(I[t11][(t13 + 15) + 1][t15 + 1][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0");
              asm volatile("vle32.v v16, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v16");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(I[t11][(t13 + 1) + 1][t15 + 2][t18]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(I[t11][(t13 + 2) + 1][t15 + 2][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(I[t11][(t13 + 3) + 1][t15 + 2][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(I[t11][(t13 + 4) + 1][t15 + 2][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(I[t11][(t13 + 5) + 1][t15 + 2][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(I[t11][(t13 + 6) + 1][t15 + 2][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(I[t11][(t13 + 7) + 1][t15 + 2][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(I[t11][(t13 + 8) + 1][t15 + 2][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(I[t11][(t13 + 9) + 1][t15 + 2][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(I[t11][(t13 + 10) + 1][t15 + 2][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(I[t11][(t13 + 11) + 1][t15 + 2][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(I[t11][(t13 + 12) + 1][t15 + 2][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(I[t11][(t13 + 13) + 1][t15 + 2][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(I[t11][(t13 + 14) + 1][t15 + 2][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(I[t11][(t13 + 15) + 1][t15 + 2][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_2) : "v0");
              asm volatile("vle32.v v17, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v17");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(dq_scalar_3) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_4) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(dq_scalar_5) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_6) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(dq_scalar_7) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_8) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(dq_scalar_9) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_10) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(dq_scalar_11) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_12) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(dq_scalar_13) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(dq_scalar_14) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(dq_scalar_15) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(dq_scalar_17) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(I[t11][(t13 + 15) + 2][t15 + 0][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v17" :: "f"(dq_scalar_18) : "v0");
              asm volatile("vle32.v v16, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v16");
              asm volatile("vfmacc.vf v1, %0, v17" :: "f"(I[t11][(t13 + 1) + 2][t15 + 1][t18]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v17" :: "f"(I[t11][(t13 + 2) + 2][t15 + 1][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v17" :: "f"(I[t11][(t13 + 3) + 2][t15 + 1][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v17" :: "f"(I[t11][(t13 + 4) + 2][t15 + 1][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v17" :: "f"(I[t11][(t13 + 5) + 2][t15 + 1][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v17" :: "f"(I[t11][(t13 + 6) + 2][t15 + 1][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v17" :: "f"(I[t11][(t13 + 7) + 2][t15 + 1][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v17" :: "f"(I[t11][(t13 + 8) + 2][t15 + 1][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v17" :: "f"(I[t11][(t13 + 9) + 2][t15 + 1][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v17" :: "f"(I[t11][(t13 + 10) + 2][t15 + 1][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v17" :: "f"(I[t11][(t13 + 11) + 2][t15 + 1][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v17" :: "f"(I[t11][(t13 + 12) + 2][t15 + 1][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v17" :: "f"(I[t11][(t13 + 13) + 2][t15 + 1][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v17" :: "f"(I[t11][(t13 + 14) + 2][t15 + 1][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v17" :: "f"(I[t11][(t13 + 15) + 2][t15 + 1][t18]) : "v15");
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v16" :: "f"(I[t11][(t13 + 1) + 2][t15 + 2][t18]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(I[t11][(t13 + 2) + 2][t15 + 2][t18]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v16" :: "f"(I[t11][(t13 + 3) + 2][t15 + 2][t18]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(I[t11][(t13 + 4) + 2][t15 + 2][t18]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v16" :: "f"(I[t11][(t13 + 5) + 2][t15 + 2][t18]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(I[t11][(t13 + 6) + 2][t15 + 2][t18]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v16" :: "f"(I[t11][(t13 + 7) + 2][t15 + 2][t18]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(I[t11][(t13 + 8) + 2][t15 + 2][t18]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v16" :: "f"(I[t11][(t13 + 9) + 2][t15 + 2][t18]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(I[t11][(t13 + 10) + 2][t15 + 2][t18]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v16" :: "f"(I[t11][(t13 + 11) + 2][t15 + 2][t18]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v16" :: "f"(I[t11][(t13 + 12) + 2][t15 + 2][t18]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v16" :: "f"(I[t11][(t13 + 13) + 2][t15 + 2][t18]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v16" :: "f"(I[t11][(t13 + 14) + 2][t15 + 2][t18]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v16" :: "f"(I[t11][(t13 + 15) + 2][t15 + 2][t18]) : "v15");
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
      for (; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v1, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v2");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0");
              asm volatile("vle32.v v1, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v2");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0");
              asm volatile("vle32.v v1, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v2");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0");
              asm volatile("vle32.v v1, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v2");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0");
              asm volatile("vle32.v v1, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v1");
              asm volatile("vfmacc.vf v0, %0, v1" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
