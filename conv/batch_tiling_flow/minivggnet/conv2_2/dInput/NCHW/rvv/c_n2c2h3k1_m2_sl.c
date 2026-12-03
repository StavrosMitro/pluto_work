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
void dp_c_n2c2h3k1_m2_sl(void);
void dp_c_n2c2h3k1_m2_sl(void) {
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
    for (t11 = 13 * t2; t11 <= (min(31, (13 * t2) + 12) - 1); t11 += 2) {
      for (t13 = 0; t13 <= (63 - 1); t13 += 2) {
        for (t15 = 0; t15 <= (15 - 2); t15 += 3) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
            asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
            asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v24, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v24", "v25");
              float dq_scalar_1 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_1) : "v0", "v1");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v26", "v27");
              asm volatile("vfslide1down.vf v28, v26, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v28", "v29");
              asm volatile("vle32.v v30, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 0][di_x + 0]) : "memory", "v30", "v31");
              float dq_scalar_2 = W[t13 + 1][t18][0][0];
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_2) : "v4", "v5");
              float dq_scalar_3 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_3) : "v0", "v1");
              float dq_scalar_4 = W[t13 + 1][t18][0][1];
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_4) : "v4", "v5");
              float dq_scalar_5 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_5) : "v0", "v1");
              float dq_scalar_6 = W[t13 + 1][t18][0][2];
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_6) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dq_scalar_1) : "v2", "v3");
              asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v28, (%0)" :: "r"(&I[t11][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dq_scalar_2) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_3) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_4) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_5) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_6) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_1) : "v8", "v9");
              asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v30, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v30", "v31");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_2) : "v12", "v13");
              float dq_scalar_7 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_7) : "v0", "v1");
              float dq_scalar_8 = W[t13 + 1][t18][1][0];
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_8) : "v4", "v5");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_3) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_4) : "v12", "v13");
              float dq_scalar_9 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_9) : "v0", "v1");
              float dq_scalar_10 = W[t13 + 1][t18][1][1];
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_10) : "v4", "v5");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_5) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_6) : "v12", "v13");
              float dq_scalar_11 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_11) : "v0", "v1");
              float dq_scalar_12 = W[t13 + 1][t18][1][2];
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_12) : "v4", "v5");
              asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dq_scalar_1) : "v10", "v11");
              asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v28, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dq_scalar_2) : "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dq_scalar_7) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dq_scalar_8) : "v6", "v7");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_3) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_4) : "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_9) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_10) : "v6", "v7");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_5) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_6) : "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_11) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_12) : "v6", "v7");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_1) : "v16", "v17");
              asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v30, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v30", "v31");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_2) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_7) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_8) : "v12", "v13");
              float dq_scalar_13 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_13) : "v0", "v1");
              float dq_scalar_14 = W[t13 + 1][t18][2][0];
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_14) : "v4", "v5");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_3) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_4) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_9) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_10) : "v12", "v13");
              float dq_scalar_15 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_15) : "v0", "v1");
              float dq_scalar_16 = W[t13 + 1][t18][2][1];
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_16) : "v4", "v5");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_5) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_6) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_11) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_12) : "v12", "v13");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(W[t13][t18][2][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(W[t13 + 1][t18][2][2]) : "v4", "v5");
              asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dq_scalar_1) : "v18", "v19");
              asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v28, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dq_scalar_2) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dq_scalar_7) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dq_scalar_8) : "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dq_scalar_13) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dq_scalar_14) : "v6", "v7");
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_3) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_4) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_9) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_10) : "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_15) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_16) : "v6", "v7");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_5) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_6) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_11) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_12) : "v14", "v15");
              float dq_scalar_17 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_17) : "v2", "v3");
              float dq_scalar_18 = W[t13 + 1][t18][2][2];
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_18) : "v6", "v7");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_7) : "v16", "v17");
              asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v30, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v30", "v31");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_8) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_13) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_14) : "v12", "v13");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_9) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_10) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_15) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_16) : "v12", "v13");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_11) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_12) : "v20", "v21");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_17) : "v8", "v9");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_18) : "v12", "v13");
              asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dq_scalar_7) : "v18", "v19");
              asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v28, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v28", "v29");
              asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dq_scalar_8) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dq_scalar_13) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dq_scalar_14) : "v14", "v15");
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_9) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_10) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_15) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_16) : "v14", "v15");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_11) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_12) : "v22", "v23");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_17) : "v10", "v11");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_18) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_13) : "v16", "v17");
              asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vle32.v v30, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v30", "v31");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_14) : "v20", "v21");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_15) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_16) : "v20", "v21");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_17) : "v16", "v17");
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_18) : "v20", "v21");
              asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dq_scalar_13) : "v18", "v19");
              asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v24", "v25");
              asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v26", "v27");
              asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dq_scalar_14) : "v22", "v23");
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_15) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_16) : "v22", "v23");
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_17) : "v18", "v19");
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_18) : "v22", "v23");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v14, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v16, (%0)" :: "r"(&O[t11][t13][t15 + 2][di_x]) : "memory");
            asm volatile("vse32.v v18, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 2][di_x]) : "memory");
            asm volatile("vse32.v v20, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 2][di_x]) : "memory");
            asm volatile("vse32.v v22, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15 + 2][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v8, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v8", "v9");
              float dq_scalar_19 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_19) : "v0", "v1");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v10", "v11");
              asm volatile("vfslide1down.vf v12, v10, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v12", "v13");
              asm volatile("vle32.v v14, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 0][di_x + 0]) : "memory", "v14", "v15");
              float dq_scalar_20 = W[t13 + 1][t18][0][0];
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_20) : "v4", "v5");
              float dq_scalar_21 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_21) : "v0", "v1");
              float dq_scalar_22 = W[t13 + 1][t18][0][1];
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_22) : "v4", "v5");
              float dq_scalar_23 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_23) : "v0", "v1");
              float dq_scalar_24 = W[t13 + 1][t18][0][2];
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_24) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_19) : "v2", "v3");
              asm volatile("vfslide1down.vf v8, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_20) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_21) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_22) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_23) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_24) : "v6", "v7");
              float dq_scalar_25 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_25) : "v0", "v1");
              asm volatile("vfslide1down.vf v8, v12, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vle32.v v14, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 1][di_x + 0]) : "memory", "v14", "v15");
              float dq_scalar_26 = W[t13 + 1][t18][1][0];
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_26) : "v4", "v5");
              float dq_scalar_27 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_27) : "v0", "v1");
              float dq_scalar_28 = W[t13 + 1][t18][1][1];
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_28) : "v4", "v5");
              float dq_scalar_29 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_29) : "v0", "v1");
              float dq_scalar_30 = W[t13 + 1][t18][1][2];
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_30) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_25) : "v2", "v3");
              asm volatile("vfslide1down.vf v8, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_26) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_27) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_28) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_29) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_30) : "v6", "v7");
              float dq_scalar_31 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_31) : "v0", "v1");
              asm volatile("vfslide1down.vf v8, v12, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vle32.v v14, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 2][di_x + 0]) : "memory", "v14", "v15");
              float dq_scalar_32 = W[t13 + 1][t18][2][0];
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_32) : "v4", "v5");
              float dq_scalar_33 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_33) : "v0", "v1");
              float dq_scalar_34 = W[t13 + 1][t18][2][1];
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_34) : "v4", "v5");
              float dq_scalar_35 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_35) : "v0", "v1");
              float dq_scalar_36 = W[t13 + 1][t18][2][2];
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_36) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_31) : "v2", "v3");
              asm volatile("vfslide1down.vf v8, v14, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_32) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_33) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_34) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_35) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_36) : "v6", "v7");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 63; t13++) {
        for (t15 = 0; t15 <= (15 - 2); t15 += 3) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v12", "v13");
              float dq_scalar_37 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_37) : "v0", "v1");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 0][di_x + 0]) : "memory", "v18", "v19");
              float dq_scalar_38 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_38) : "v0", "v1");
              float dq_scalar_39 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_39) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dq_scalar_37) : "v2", "v3");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_38) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_39) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_37) : "v4", "v5");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v18", "v19");
              float dq_scalar_40 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_40) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_38) : "v4", "v5");
              float dq_scalar_41 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_41) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_39) : "v4", "v5");
              float dq_scalar_42 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_42) : "v0", "v1");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_37) : "v6", "v7");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dq_scalar_40) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_38) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_41) : "v2", "v3");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_39) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_42) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_37) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_40) : "v4", "v5");
              float dq_scalar_43 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_43) : "v0", "v1");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_38) : "v8", "v9");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_41) : "v4", "v5");
              float dq_scalar_44 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_44) : "v0", "v1");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_39) : "v8", "v9");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_42) : "v4", "v5");
              float dq_scalar_45 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_45) : "v0", "v1");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dq_scalar_37) : "v10", "v11");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_40) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dq_scalar_43) : "v2", "v3");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_38) : "v10", "v11");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_41) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_44) : "v2", "v3");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_39) : "v10", "v11");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_42) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_45) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_40) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_43) : "v4", "v5");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_41) : "v8", "v9");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_44) : "v4", "v5");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_42) : "v8", "v9");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_45) : "v4", "v5");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dq_scalar_40) : "v10", "v11");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_43) : "v6", "v7");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_41) : "v10", "v11");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_44) : "v6", "v7");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_42) : "v10", "v11");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_45) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_43) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_44) : "v8", "v9");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_45) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dq_scalar_43) : "v10", "v11");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11 + 1][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_44) : "v10", "v11");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_45) : "v10", "v11");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11][t13][t15 + 2][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 2][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v4, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v4", "v5");
              float dq_scalar_46 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_46) : "v0", "v1");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 0][di_x + 0]) : "memory", "v10", "v11");
              float dq_scalar_47 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_47) : "v0", "v1");
              float dq_scalar_48 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_48) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_46) : "v2", "v3");
              asm volatile("vfslide1down.vf v4, v10, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 0][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v8, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_47) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_48) : "v2", "v3");
              float dq_scalar_49 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_49) : "v0", "v1");
              asm volatile("vfslide1down.vf v4, v8, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 1][di_x + 0]) : "memory", "v10", "v11");
              float dq_scalar_50 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_50) : "v0", "v1");
              float dq_scalar_51 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_51) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_49) : "v2", "v3");
              asm volatile("vfslide1down.vf v4, v10, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 1][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v8, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_50) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_51) : "v2", "v3");
              float dq_scalar_52 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_52) : "v0", "v1");
              asm volatile("vfslide1down.vf v4, v8, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11 + 1][t18][t15 + 2][di_x + 0]) : "memory", "v10", "v11");
              float dq_scalar_53 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_53) : "v0", "v1");
              float dq_scalar_54 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_54) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_52) : "v2", "v3");
              asm volatile("vfslide1down.vf v4, v10, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11 + 1][t18][t15 + 2][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_53) : "v2", "v3");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_54) : "v2", "v3");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
    for (; t11 <= min(31, (13 * t2) + 12); t11++) {
      for (t13 = 0; t13 <= (63 - 1); t13 += 2) {
        for (t15 = 0; t15 <= (15 - 2); t15 += 3) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v12", "v13");
              float dq_scalar_55 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_55) : "v0", "v1");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v14", "v15");
              asm volatile("vfslide1down.vf v16, v14, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v16", "v17");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v18", "v19");
              float dq_scalar_56 = W[t13 + 1][t18][0][0];
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_56) : "v2", "v3");
              float dq_scalar_57 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_57) : "v0", "v1");
              float dq_scalar_58 = W[t13 + 1][t18][0][1];
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_58) : "v2", "v3");
              float dq_scalar_59 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_59) : "v0", "v1");
              float dq_scalar_60 = W[t13 + 1][t18][0][2];
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_60) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(dq_scalar_55) : "v4", "v5");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_56) : "v6", "v7");
              float dq_scalar_61 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v18" :: "f"(dq_scalar_61) : "v0", "v1");
              float dq_scalar_62 = W[t13 + 1][t18][1][0];
              asm volatile("vfmacc.vf v2, %0, v18" :: "f"(dq_scalar_62) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_57) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_58) : "v6", "v7");
              float dq_scalar_63 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_63) : "v0", "v1");
              float dq_scalar_64 = W[t13 + 1][t18][1][1];
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_64) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_59) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_60) : "v6", "v7");
              float dq_scalar_65 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_65) : "v0", "v1");
              float dq_scalar_66 = W[t13 + 1][t18][1][2];
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_66) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_55) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v18, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v18", "v19");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_56) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v16" :: "f"(dq_scalar_61) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v16" :: "f"(dq_scalar_62) : "v6", "v7");
              float dq_scalar_67 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v16" :: "f"(dq_scalar_67) : "v0", "v1");
              float dq_scalar_68 = W[t13 + 1][t18][2][0];
              asm volatile("vfmacc.vf v2, %0, v16" :: "f"(dq_scalar_68) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_57) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_58) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_63) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_64) : "v6", "v7");
              float dq_scalar_69 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_69) : "v0", "v1");
              float dq_scalar_70 = W[t13 + 1][t18][2][1];
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_70) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_59) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_60) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_65) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_66) : "v6", "v7");
              float dq_scalar_71 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_71) : "v0", "v1");
              float dq_scalar_72 = W[t13 + 1][t18][2][2];
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_72) : "v2", "v3");
              asm volatile("vfmacc.vf v8, %0, v18" :: "f"(dq_scalar_61) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v18, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vle32.v v16, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v16", "v17");
              asm volatile("vfmacc.vf v10, %0, v18" :: "f"(dq_scalar_62) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v18" :: "f"(dq_scalar_67) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v18" :: "f"(dq_scalar_68) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_63) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_64) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_69) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_70) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_65) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_66) : "v10", "v11");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_71) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_72) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v16" :: "f"(dq_scalar_67) : "v8", "v9");
              asm volatile("vfslide1down.vf v12, v16, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v12", "v13");
              asm volatile("vfslide1down.vf v14, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v14", "v15");
              asm volatile("vfmacc.vf v10, %0, v16" :: "f"(dq_scalar_68) : "v10", "v11");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_69) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_70) : "v10", "v11");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_71) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_72) : "v10", "v11");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11][t13][t15 + 2][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 2][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v4, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][0][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11][t18][t15 + 1][di_x + 0]) : "memory", "v10", "v11");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[t13 + 1][t18][0][0]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t13][t18][0][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[t13 + 1][t18][0][1]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t13][t18][0][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t13 + 1][t18][0][2]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t13][t18][1][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v4, v10, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 1][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vle32.v v8, (%0)" :: "r"(&I[t11][t18][t15 + 2][di_x + 0]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t13 + 1][t18][1][0]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][1][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[t13 + 1][t18][1][1]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t13][t18][1][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[t13 + 1][t18][1][2]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t13][t18][2][0]) : "v0", "v1");
              asm volatile("vfslide1down.vf v4, v8, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 1] + vl - 1)) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t11][t18][t15 + 2][di_x + 2] + vl - 1)) : "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t13 + 1][t18][2][0]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t13][t18][2][1]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[t13 + 1][t18][2][1]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t13][t18][2][2]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[t13 + 1][t18][2][2]) : "v2", "v3");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 63; t13++) {
        for (t15 = 0; t15 <= (15 - 2); t15 += 3) {
          for (di_x = 0; di_x <= (15); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v6, (%0)" :: "r"(&I[t11][t18][t15 + 0][di_x + 0]) : "memory", "v6", "v7");
              float dq_scalar_73 = W[t13][t18][0][0];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_73) : "v0", "v1");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 1] + vl - 1)) : "v8", "v9");
              asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t11][t18][t15 + 0][di_x + 2] + vl - 1)) : "v10", "v11");
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][(t15 + 1) + 0][di_x + 0]) : "memory", "v12", "v13");
              float dq_scalar_74 = W[t13][t18][0][1];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_74) : "v0", "v1");
              float dq_scalar_75 = W[t13][t18][0][2];
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_75) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_73) : "v2", "v3");
              asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][(t15 + 1) + 0][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 0][di_x + 0]) : "memory", "v10", "v11");
              float dq_scalar_76 = W[t13][t18][1][0];
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_76) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_74) : "v2", "v3");
              float dq_scalar_77 = W[t13][t18][1][1];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_77) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_75) : "v2", "v3");
              float dq_scalar_78 = W[t13][t18][1][2];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_78) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_73) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 0][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vle32.v v12, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 1][di_x + 0]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_76) : "v2", "v3");
              float dq_scalar_79 = W[t13][t18][2][0];
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_79) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_74) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_77) : "v2", "v3");
              float dq_scalar_80 = W[t13][t18][2][1];
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_80) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_75) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_78) : "v2", "v3");
              float dq_scalar_81 = W[t13][t18][2][2];
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_81) : "v0", "v1");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_76) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 1][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vle32.v v10, (%0)" :: "r"(&I[t11][t18][(t15 + 2) + 2][di_x + 0]) : "memory", "v10", "v11");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_79) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_77) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_80) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_78) : "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_81) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_79) : "v4", "v5");
              asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 1] + vl - 1)) : "v6", "v7");
              asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t11][t18][(t15 + 2) + 2][di_x + 2] + vl - 1)) : "v8", "v9");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_80) : "v4", "v5");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_81) : "v4", "v5");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13][t15 + 2][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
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
