#include "common.h"
// Scheduled dInput RVV; source-per-output MAC order preserved.
#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))




void compute(void);
void compute(void) {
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
  for (t2 = 0; t2 <= 2; t2++) {
    for (t9 = 12 * t2; t9 <= (min(31, (12 * t2) + 11) - 2); t9 += 3) {
      for (t11 = 0; t11 <= (63 - 3); t11 += 4) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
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
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v24, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v24", "v25");
            float dq_scalar_1 = W[t11][t14][0][0];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_1) : "v0", "v1");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v26, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v28", "v29");
            asm volatile("vle32.v v30, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 0)) + 0]) : "memory", "v30", "v31");
            float dq_scalar_2 = W[t11 + 1][t14][0][0];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_2) : "v6", "v7");
            float dq_scalar_3 = W[t11 + 2][t14][0][0];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_3) : "v12", "v13");
            float dq_scalar_4 = W[t11 + 3][t14][0][0];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_4) : "v18", "v19");
            float dq_scalar_5 = W[t11][t14][0][1];
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_5) : "v0", "v1");
            float dq_scalar_6 = W[t11 + 1][t14][0][1];
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_6) : "v6", "v7");
            float dq_scalar_7 = W[t11 + 2][t14][0][1];
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_7) : "v12", "v13");
            float dq_scalar_8 = W[t11 + 3][t14][0][1];
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_8) : "v18", "v19");
            float dq_scalar_9 = W[t11][t14][0][2];
            asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_9) : "v0", "v1");
            float dq_scalar_10 = W[t11 + 1][t14][0][2];
            asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dq_scalar_10) : "v6", "v7");
            float dq_scalar_11 = W[t11 + 2][t14][0][2];
            asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_11) : "v12", "v13");
            float dq_scalar_12 = W[t11 + 3][t14][0][2];
            asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dq_scalar_12) : "v18", "v19");
            asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dq_scalar_1) : "v2", "v3");
            asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v28, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 0)) + 0]) : "memory", "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v30" :: "f"(dq_scalar_2) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dq_scalar_3) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v30" :: "f"(dq_scalar_4) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_5) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_6) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_7) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_8) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_9) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_10) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_11) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_12) : "v20", "v21");
            asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_1) : "v4", "v5");
            asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v30, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v30", "v31");
            asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dq_scalar_2) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_3) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dq_scalar_4) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_5) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_6) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_7) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_8) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_9) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_10) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_11) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_12) : "v22", "v23");
            float dq_scalar_13 = W[t11][t14][1][0];
            asm volatile("vfmacc.vf v0, %0, v30" :: "f"(dq_scalar_13) : "v0", "v1");
            asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v28, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 1)) + 0]) : "memory", "v28", "v29");
            float dq_scalar_14 = W[t11 + 1][t14][1][0];
            asm volatile("vfmacc.vf v6, %0, v30" :: "f"(dq_scalar_14) : "v6", "v7");
            float dq_scalar_15 = W[t11 + 2][t14][1][0];
            asm volatile("vfmacc.vf v12, %0, v30" :: "f"(dq_scalar_15) : "v12", "v13");
            float dq_scalar_16 = W[t11 + 3][t14][1][0];
            asm volatile("vfmacc.vf v18, %0, v30" :: "f"(dq_scalar_16) : "v18", "v19");
            float dq_scalar_17 = W[t11][t14][1][1];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_17) : "v0", "v1");
            float dq_scalar_18 = W[t11 + 1][t14][1][1];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_18) : "v6", "v7");
            float dq_scalar_19 = W[t11 + 2][t14][1][1];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_19) : "v12", "v13");
            float dq_scalar_20 = W[t11 + 3][t14][1][1];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_20) : "v18", "v19");
            float dq_scalar_21 = W[t11][t14][1][2];
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_21) : "v0", "v1");
            float dq_scalar_22 = W[t11 + 1][t14][1][2];
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_22) : "v6", "v7");
            float dq_scalar_23 = W[t11 + 2][t14][1][2];
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_23) : "v12", "v13");
            float dq_scalar_24 = W[t11 + 3][t14][1][2];
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_24) : "v18", "v19");
            asm volatile("vfmacc.vf v2, %0, v28" :: "f"(dq_scalar_13) : "v2", "v3");
            asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v30, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 1)) + 0]) : "memory", "v30", "v31");
            asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_14) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v28" :: "f"(dq_scalar_15) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_16) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_17) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_18) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_19) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_20) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_21) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_22) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_23) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_24) : "v20", "v21");
            asm volatile("vfmacc.vf v4, %0, v30" :: "f"(dq_scalar_13) : "v4", "v5");
            asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v28, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v28", "v29");
            asm volatile("vfmacc.vf v10, %0, v30" :: "f"(dq_scalar_14) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v30" :: "f"(dq_scalar_15) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v30" :: "f"(dq_scalar_16) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_17) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_18) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_19) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_20) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_21) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_22) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_23) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_24) : "v22", "v23");
            float dq_scalar_25 = W[t11][t14][2][0];
            asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_25) : "v0", "v1");
            asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v30, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 2)) + 0]) : "memory", "v30", "v31");
            float dq_scalar_26 = W[t11 + 1][t14][2][0];
            asm volatile("vfmacc.vf v6, %0, v28" :: "f"(dq_scalar_26) : "v6", "v7");
            float dq_scalar_27 = W[t11 + 2][t14][2][0];
            asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_27) : "v12", "v13");
            float dq_scalar_28 = W[t11 + 3][t14][2][0];
            asm volatile("vfmacc.vf v18, %0, v28" :: "f"(dq_scalar_28) : "v18", "v19");
            float dq_scalar_29 = W[t11][t14][2][1];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_29) : "v0", "v1");
            float dq_scalar_30 = W[t11 + 1][t14][2][1];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_30) : "v6", "v7");
            float dq_scalar_31 = W[t11 + 2][t14][2][1];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_31) : "v12", "v13");
            float dq_scalar_32 = W[t11 + 3][t14][2][1];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_32) : "v18", "v19");
            float dq_scalar_33 = W[t11][t14][2][2];
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_33) : "v0", "v1");
            float dq_scalar_34 = W[t11 + 1][t14][2][2];
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_34) : "v6", "v7");
            float dq_scalar_35 = W[t11 + 2][t14][2][2];
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_35) : "v12", "v13");
            float dq_scalar_36 = W[t11 + 3][t14][2][2];
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_36) : "v18", "v19");
            asm volatile("vfmacc.vf v2, %0, v30" :: "f"(dq_scalar_25) : "v2", "v3");
            asm volatile("vfslide1down.vf v24, v30, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vle32.v v28, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 2)) + 0]) : "memory", "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v30" :: "f"(dq_scalar_26) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v30" :: "f"(dq_scalar_27) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v30" :: "f"(dq_scalar_28) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_29) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_30) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_31) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_32) : "v20", "v21");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_33) : "v2", "v3");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_34) : "v8", "v9");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_35) : "v14", "v15");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_36) : "v20", "v21");
            asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_25) : "v4", "v5");
            asm volatile("vfslide1down.vf v24, v28, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24", "v25");
            asm volatile("vfslide1down.vf v26, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v26", "v27");
            asm volatile("vfmacc.vf v10, %0, v28" :: "f"(dq_scalar_26) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_27) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v28" :: "f"(dq_scalar_28) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_29) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_30) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_31) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_32) : "v22", "v23");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_33) : "v4", "v5");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_34) : "v10", "v11");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_35) : "v16", "v17");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_36) : "v22", "v23");
          }
          {
            size_t fc_start=(size_t)(di_x);
            size_t fc_off=0;
            while(fc_off<vl) {
              size_t fc_t=fc_start+fc_off;
              size_t fc_col=fc_t%FC_WP;
              size_t fc_len=FC_WP-fc_col;
              if(fc_len>vl-fc_off)fc_len=vl-fc_off;
              if(fc_col>=FC_H){fc_off+=fc_len;continue;}
              if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v2, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v4, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v6, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v6, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v8, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v8, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v10, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v10, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v12, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v12, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v14, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v14, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v16, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v16, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v18, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v18, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v20, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v20, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v22, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v22, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
      for (; t11 <= 63; t11++) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v6", "v7");
            float dq_scalar_37 = W[t11][t14][0][0];
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_37) : "v0", "v1");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v8", "v9");
            asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v10", "v11");
            asm volatile("vle32.v v12, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 0)) + 0]) : "memory", "v12", "v13");
            float dq_scalar_38 = W[t11][t14][0][1];
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_38) : "v0", "v1");
            float dq_scalar_39 = W[t11][t14][0][2];
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_39) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_37) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v10, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 0)) + 0]) : "memory", "v10", "v11");
            asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_38) : "v2", "v3");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_39) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_37) : "v4", "v5");
            asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v12, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v12", "v13");
            asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_38) : "v4", "v5");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_39) : "v4", "v5");
            float dq_scalar_40 = W[t11][t14][1][0];
            asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_40) : "v0", "v1");
            asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v10, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 1)) + 0]) : "memory", "v10", "v11");
            float dq_scalar_41 = W[t11][t14][1][1];
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_41) : "v0", "v1");
            float dq_scalar_42 = W[t11][t14][1][2];
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_42) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_40) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v12, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 1)) + 0]) : "memory", "v12", "v13");
            asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_41) : "v2", "v3");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_42) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_40) : "v4", "v5");
            asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v10, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v10", "v11");
            asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_41) : "v4", "v5");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_42) : "v4", "v5");
            float dq_scalar_43 = W[t11][t14][2][0];
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_43) : "v0", "v1");
            asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v12, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 2)) + 0]) : "memory", "v12", "v13");
            float dq_scalar_44 = W[t11][t14][2][1];
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_44) : "v0", "v1");
            float dq_scalar_45 = W[t11][t14][2][2];
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_45) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_43) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v12, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vle32.v v10, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 2)) + 0]) : "memory", "v10", "v11");
            asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_44) : "v2", "v3");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_45) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_43) : "v4", "v5");
            asm volatile("vfslide1down.vf v6, v10, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v6", "v7");
            asm volatile("vfslide1down.vf v8, v6, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v8", "v9");
            asm volatile("vfmacc.vf v4, %0, v6" :: "f"(dq_scalar_44) : "v4", "v5");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_45) : "v4", "v5");
          }
          {
            size_t fc_start=(size_t)(di_x);
            size_t fc_off=0;
            while(fc_off<vl) {
              size_t fc_t=fc_start+fc_off;
              size_t fc_col=fc_t%FC_WP;
              size_t fc_len=FC_WP-fc_col;
              if(fc_len>vl-fc_off)fc_len=vl-fc_off;
              if(fc_col>=FC_H){fc_off+=fc_len;continue;}
              if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v2, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v4, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
    }
    for (; t9 <= min(31, (12 * t2) + 11); t9++) {
      for (t11 = 0; t11 <= (63 - 3); t11 += 4) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v8, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v8", "v9");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][0][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v10", "v11");
            asm volatile("vfslide1down.vf v12, v10, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v12", "v13");
            asm volatile("vle32.v v14, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v14", "v15");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 1][t14][0][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 2][t14][0][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 3][t14][0][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t11][t14][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t11 + 1][t14][0][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[t11 + 2][t14][0][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[t11 + 3][t14][0][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[t11][t14][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(W[t11 + 1][t14][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[t11 + 2][t14][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v12" :: "f"(W[t11 + 3][t14][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v14" :: "f"(W[t11][t14][1][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v8, v14, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v8", "v9");
            asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v10", "v11");
            asm volatile("vle32.v v12, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v12", "v13");
            asm volatile("vfmacc.vf v2, %0, v14" :: "f"(W[t11 + 1][t14][1][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :: "f"(W[t11 + 2][t14][1][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :: "f"(W[t11 + 3][t14][1][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 1][t14][1][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 2][t14][1][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 3][t14][1][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t11][t14][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t11 + 1][t14][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[t11 + 2][t14][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[t11 + 3][t14][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[t11][t14][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v8, v12, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v8", "v9");
            asm volatile("vfslide1down.vf v10, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v10", "v11");
            asm volatile("vfmacc.vf v2, %0, v12" :: "f"(W[t11 + 1][t14][2][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[t11 + 2][t14][2][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v12" :: "f"(W[t11 + 3][t14][2][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 1][t14][2][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 2][t14][2][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 3][t14][2][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t11][t14][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t11 + 1][t14][2][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[t11 + 2][t14][2][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[t11 + 3][t14][2][2]) : "v6", "v7");
          }
          {
            size_t fc_start=(size_t)(di_x);
            size_t fc_off=0;
            while(fc_off<vl) {
              size_t fc_t=fc_start+fc_off;
              size_t fc_col=fc_t%FC_WP;
              size_t fc_len=FC_WP-fc_col;
              if(fc_len>vl-fc_off)fc_len=vl-fc_off;
              if(fc_col>=FC_H){fc_off+=fc_len;continue;}
              if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v2, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v4, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v6, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v6, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
      for (; t11 <= 63; t11++) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v2, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][0][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v4", "v5");
            asm volatile("vfslide1down.vf v6, v4, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v8", "v9");
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t11][t14][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t11][t14][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][1][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v4", "v5");
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t11][t14][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[t11][t14][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v6, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v2, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[t11][t14][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[t11][t14][2][2]) : "v0", "v1");
          }
          {
            size_t fc_start=(size_t)(di_x);
            size_t fc_off=0;
            while(fc_off<vl) {
              size_t fc_t=fc_start+fc_off;
              size_t fc_col=fc_t%FC_WP;
              size_t fc_len=FC_WP-fc_col;
              if(fc_len>vl-fc_off)fc_len=vl-fc_off;
              if(fc_col>=FC_H){fc_off+=fc_len;continue;}
              if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                    else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
    }
  }
}

void run_case(void) { compute(); }
