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
      for (t11 = 0; t11 <= (63 - 7); t11 += 8) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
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
          asm volatile("vmv.v.i v16, 0" ::: "v16");
          asm volatile("vmv.v.i v17, 0" ::: "v17");
          asm volatile("vmv.v.i v18, 0" ::: "v18");
          asm volatile("vmv.v.i v19, 0" ::: "v19");
          asm volatile("vmv.v.i v20, 0" ::: "v20");
          asm volatile("vmv.v.i v21, 0" ::: "v21");
          asm volatile("vmv.v.i v22, 0" ::: "v22");
          asm volatile("vmv.v.i v23, 0" ::: "v23");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v24, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v24");
            float dq_scalar_1 = W[t11][t14][0][0];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_1) : "v0");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v25");
            asm volatile("vfslide1down.vf v26, v25, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v26");
            asm volatile("vle32.v v27, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 0)) + 0]) : "memory", "v27");
            float dq_scalar_2 = W[t11 + 1][t14][0][0];
            asm volatile("vfmacc.vf v3, %0, v24" :: "f"(dq_scalar_2) : "v3");
            float dq_scalar_3 = W[t11 + 2][t14][0][0];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_3) : "v6");
            float dq_scalar_4 = W[t11 + 3][t14][0][0];
            asm volatile("vfmacc.vf v9, %0, v24" :: "f"(dq_scalar_4) : "v9");
            float dq_scalar_5 = W[t11 + 4][t14][0][0];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_5) : "v12");
            float dq_scalar_6 = W[t11 + 5][t14][0][0];
            asm volatile("vfmacc.vf v15, %0, v24" :: "f"(dq_scalar_6) : "v15");
            float dq_scalar_7 = W[t11 + 6][t14][0][0];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_7) : "v18");
            float dq_scalar_8 = W[t11 + 7][t14][0][0];
            asm volatile("vfmacc.vf v21, %0, v24" :: "f"(dq_scalar_8) : "v21");
            float dq_scalar_9 = W[t11][t14][0][1];
            asm volatile("vfmacc.vf v0, %0, v25" :: "f"(dq_scalar_9) : "v0");
            float dq_scalar_10 = W[t11 + 1][t14][0][1];
            asm volatile("vfmacc.vf v3, %0, v25" :: "f"(dq_scalar_10) : "v3");
            float dq_scalar_11 = W[t11 + 2][t14][0][1];
            asm volatile("vfmacc.vf v6, %0, v25" :: "f"(dq_scalar_11) : "v6");
            float dq_scalar_12 = W[t11 + 3][t14][0][1];
            asm volatile("vfmacc.vf v9, %0, v25" :: "f"(dq_scalar_12) : "v9");
            float dq_scalar_13 = W[t11 + 4][t14][0][1];
            asm volatile("vfmacc.vf v12, %0, v25" :: "f"(dq_scalar_13) : "v12");
            float dq_scalar_14 = W[t11 + 5][t14][0][1];
            asm volatile("vfmacc.vf v15, %0, v25" :: "f"(dq_scalar_14) : "v15");
            float dq_scalar_15 = W[t11 + 6][t14][0][1];
            asm volatile("vfmacc.vf v18, %0, v25" :: "f"(dq_scalar_15) : "v18");
            float dq_scalar_16 = W[t11 + 7][t14][0][1];
            asm volatile("vfmacc.vf v21, %0, v25" :: "f"(dq_scalar_16) : "v21");
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(W[t11][t14][0][2]) : "v0");
            asm volatile("vfmacc.vf v3, %0, v26" :: "f"(W[t11 + 1][t14][0][2]) : "v3");
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(W[t11 + 2][t14][0][2]) : "v6");
            asm volatile("vfmacc.vf v9, %0, v26" :: "f"(W[t11 + 3][t14][0][2]) : "v9");
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(W[t11 + 4][t14][0][2]) : "v12");
            asm volatile("vfmacc.vf v15, %0, v26" :: "f"(W[t11 + 5][t14][0][2]) : "v15");
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(W[t11 + 6][t14][0][2]) : "v18");
            asm volatile("vfmacc.vf v21, %0, v26" :: "f"(W[t11 + 7][t14][0][2]) : "v21");
            asm volatile("vfmacc.vf v1, %0, v27" :: "f"(dq_scalar_1) : "v1");
            asm volatile("vfslide1down.vf v24, v27, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v26, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 0)) + 0]) : "memory", "v26");
            asm volatile("vfmacc.vf v4, %0, v27" :: "f"(dq_scalar_2) : "v4");
            asm volatile("vfmacc.vf v7, %0, v27" :: "f"(dq_scalar_3) : "v7");
            asm volatile("vfmacc.vf v10, %0, v27" :: "f"(dq_scalar_4) : "v10");
            asm volatile("vfmacc.vf v13, %0, v27" :: "f"(dq_scalar_5) : "v13");
            asm volatile("vfmacc.vf v16, %0, v27" :: "f"(dq_scalar_6) : "v16");
            asm volatile("vfmacc.vf v19, %0, v27" :: "f"(dq_scalar_7) : "v19");
            asm volatile("vfmacc.vf v22, %0, v27" :: "f"(dq_scalar_8) : "v22");
            asm volatile("vfmacc.vf v1, %0, v24" :: "f"(dq_scalar_9) : "v1");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_10) : "v4");
            asm volatile("vfmacc.vf v7, %0, v24" :: "f"(dq_scalar_11) : "v7");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_12) : "v10");
            asm volatile("vfmacc.vf v13, %0, v24" :: "f"(dq_scalar_13) : "v13");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_14) : "v16");
            asm volatile("vfmacc.vf v19, %0, v24" :: "f"(dq_scalar_15) : "v19");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_16) : "v22");
            asm volatile("vfmacc.vf v1, %0, v25" :: "f"(W[t11][t14][0][2]) : "v1");
            asm volatile("vfmacc.vf v4, %0, v25" :: "f"(W[t11 + 1][t14][0][2]) : "v4");
            asm volatile("vfmacc.vf v7, %0, v25" :: "f"(W[t11 + 2][t14][0][2]) : "v7");
            asm volatile("vfmacc.vf v10, %0, v25" :: "f"(W[t11 + 3][t14][0][2]) : "v10");
            asm volatile("vfmacc.vf v13, %0, v25" :: "f"(W[t11 + 4][t14][0][2]) : "v13");
            asm volatile("vfmacc.vf v16, %0, v25" :: "f"(W[t11 + 5][t14][0][2]) : "v16");
            asm volatile("vfmacc.vf v19, %0, v25" :: "f"(W[t11 + 6][t14][0][2]) : "v19");
            asm volatile("vfmacc.vf v22, %0, v25" :: "f"(W[t11 + 7][t14][0][2]) : "v22");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_1) : "v2");
            asm volatile("vfslide1down.vf v24, v26, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v27, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v27");
            asm volatile("vfmacc.vf v5, %0, v26" :: "f"(dq_scalar_2) : "v5");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_3) : "v8");
            asm volatile("vfmacc.vf v11, %0, v26" :: "f"(dq_scalar_4) : "v11");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_5) : "v14");
            asm volatile("vfmacc.vf v17, %0, v26" :: "f"(dq_scalar_6) : "v17");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_7) : "v20");
            asm volatile("vfmacc.vf v23, %0, v26" :: "f"(dq_scalar_8) : "v23");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_9) : "v2");
            asm volatile("vfmacc.vf v5, %0, v24" :: "f"(dq_scalar_10) : "v5");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_11) : "v8");
            asm volatile("vfmacc.vf v11, %0, v24" :: "f"(dq_scalar_12) : "v11");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_13) : "v14");
            asm volatile("vfmacc.vf v17, %0, v24" :: "f"(dq_scalar_14) : "v17");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_15) : "v20");
            asm volatile("vfmacc.vf v23, %0, v24" :: "f"(dq_scalar_16) : "v23");
            asm volatile("vfmacc.vf v2, %0, v25" :: "f"(W[t11][t14][0][2]) : "v2");
            asm volatile("vfmacc.vf v5, %0, v25" :: "f"(W[t11 + 1][t14][0][2]) : "v5");
            asm volatile("vfmacc.vf v8, %0, v25" :: "f"(W[t11 + 2][t14][0][2]) : "v8");
            asm volatile("vfmacc.vf v11, %0, v25" :: "f"(W[t11 + 3][t14][0][2]) : "v11");
            asm volatile("vfmacc.vf v14, %0, v25" :: "f"(W[t11 + 4][t14][0][2]) : "v14");
            asm volatile("vfmacc.vf v17, %0, v25" :: "f"(W[t11 + 5][t14][0][2]) : "v17");
            asm volatile("vfmacc.vf v20, %0, v25" :: "f"(W[t11 + 6][t14][0][2]) : "v20");
            asm volatile("vfmacc.vf v23, %0, v25" :: "f"(W[t11 + 7][t14][0][2]) : "v23");
            float dq_scalar_17 = W[t11][t14][1][0];
            asm volatile("vfmacc.vf v0, %0, v27" :: "f"(dq_scalar_17) : "v0");
            asm volatile("vfslide1down.vf v24, v27, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v26, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 1)) + 0]) : "memory", "v26");
            float dq_scalar_18 = W[t11 + 1][t14][1][0];
            asm volatile("vfmacc.vf v3, %0, v27" :: "f"(dq_scalar_18) : "v3");
            float dq_scalar_19 = W[t11 + 2][t14][1][0];
            asm volatile("vfmacc.vf v6, %0, v27" :: "f"(dq_scalar_19) : "v6");
            float dq_scalar_20 = W[t11 + 3][t14][1][0];
            asm volatile("vfmacc.vf v9, %0, v27" :: "f"(dq_scalar_20) : "v9");
            float dq_scalar_21 = W[t11 + 4][t14][1][0];
            asm volatile("vfmacc.vf v12, %0, v27" :: "f"(dq_scalar_21) : "v12");
            float dq_scalar_22 = W[t11 + 5][t14][1][0];
            asm volatile("vfmacc.vf v15, %0, v27" :: "f"(dq_scalar_22) : "v15");
            float dq_scalar_23 = W[t11 + 6][t14][1][0];
            asm volatile("vfmacc.vf v18, %0, v27" :: "f"(dq_scalar_23) : "v18");
            float dq_scalar_24 = W[t11 + 7][t14][1][0];
            asm volatile("vfmacc.vf v21, %0, v27" :: "f"(dq_scalar_24) : "v21");
            float dq_scalar_25 = W[t11][t14][1][1];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_25) : "v0");
            float dq_scalar_26 = W[t11 + 1][t14][1][1];
            asm volatile("vfmacc.vf v3, %0, v24" :: "f"(dq_scalar_26) : "v3");
            float dq_scalar_27 = W[t11 + 2][t14][1][1];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_27) : "v6");
            float dq_scalar_28 = W[t11 + 3][t14][1][1];
            asm volatile("vfmacc.vf v9, %0, v24" :: "f"(dq_scalar_28) : "v9");
            float dq_scalar_29 = W[t11 + 4][t14][1][1];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_29) : "v12");
            float dq_scalar_30 = W[t11 + 5][t14][1][1];
            asm volatile("vfmacc.vf v15, %0, v24" :: "f"(dq_scalar_30) : "v15");
            float dq_scalar_31 = W[t11 + 6][t14][1][1];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_31) : "v18");
            float dq_scalar_32 = W[t11 + 7][t14][1][1];
            asm volatile("vfmacc.vf v21, %0, v24" :: "f"(dq_scalar_32) : "v21");
            asm volatile("vfmacc.vf v0, %0, v25" :: "f"(W[t11][t14][1][2]) : "v0");
            asm volatile("vfmacc.vf v3, %0, v25" :: "f"(W[t11 + 1][t14][1][2]) : "v3");
            asm volatile("vfmacc.vf v6, %0, v25" :: "f"(W[t11 + 2][t14][1][2]) : "v6");
            asm volatile("vfmacc.vf v9, %0, v25" :: "f"(W[t11 + 3][t14][1][2]) : "v9");
            asm volatile("vfmacc.vf v12, %0, v25" :: "f"(W[t11 + 4][t14][1][2]) : "v12");
            asm volatile("vfmacc.vf v15, %0, v25" :: "f"(W[t11 + 5][t14][1][2]) : "v15");
            asm volatile("vfmacc.vf v18, %0, v25" :: "f"(W[t11 + 6][t14][1][2]) : "v18");
            asm volatile("vfmacc.vf v21, %0, v25" :: "f"(W[t11 + 7][t14][1][2]) : "v21");
            asm volatile("vfmacc.vf v1, %0, v26" :: "f"(dq_scalar_17) : "v1");
            asm volatile("vfslide1down.vf v24, v26, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v27, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 1)) + 0]) : "memory", "v27");
            asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_18) : "v4");
            asm volatile("vfmacc.vf v7, %0, v26" :: "f"(dq_scalar_19) : "v7");
            asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_20) : "v10");
            asm volatile("vfmacc.vf v13, %0, v26" :: "f"(dq_scalar_21) : "v13");
            asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_22) : "v16");
            asm volatile("vfmacc.vf v19, %0, v26" :: "f"(dq_scalar_23) : "v19");
            asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_24) : "v22");
            asm volatile("vfmacc.vf v1, %0, v24" :: "f"(dq_scalar_25) : "v1");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_26) : "v4");
            asm volatile("vfmacc.vf v7, %0, v24" :: "f"(dq_scalar_27) : "v7");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_28) : "v10");
            asm volatile("vfmacc.vf v13, %0, v24" :: "f"(dq_scalar_29) : "v13");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_30) : "v16");
            asm volatile("vfmacc.vf v19, %0, v24" :: "f"(dq_scalar_31) : "v19");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_32) : "v22");
            asm volatile("vfmacc.vf v1, %0, v25" :: "f"(W[t11][t14][1][2]) : "v1");
            asm volatile("vfmacc.vf v4, %0, v25" :: "f"(W[t11 + 1][t14][1][2]) : "v4");
            asm volatile("vfmacc.vf v7, %0, v25" :: "f"(W[t11 + 2][t14][1][2]) : "v7");
            asm volatile("vfmacc.vf v10, %0, v25" :: "f"(W[t11 + 3][t14][1][2]) : "v10");
            asm volatile("vfmacc.vf v13, %0, v25" :: "f"(W[t11 + 4][t14][1][2]) : "v13");
            asm volatile("vfmacc.vf v16, %0, v25" :: "f"(W[t11 + 5][t14][1][2]) : "v16");
            asm volatile("vfmacc.vf v19, %0, v25" :: "f"(W[t11 + 6][t14][1][2]) : "v19");
            asm volatile("vfmacc.vf v22, %0, v25" :: "f"(W[t11 + 7][t14][1][2]) : "v22");
            asm volatile("vfmacc.vf v2, %0, v27" :: "f"(dq_scalar_17) : "v2");
            asm volatile("vfslide1down.vf v24, v27, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v26, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v26");
            asm volatile("vfmacc.vf v5, %0, v27" :: "f"(dq_scalar_18) : "v5");
            asm volatile("vfmacc.vf v8, %0, v27" :: "f"(dq_scalar_19) : "v8");
            asm volatile("vfmacc.vf v11, %0, v27" :: "f"(dq_scalar_20) : "v11");
            asm volatile("vfmacc.vf v14, %0, v27" :: "f"(dq_scalar_21) : "v14");
            asm volatile("vfmacc.vf v17, %0, v27" :: "f"(dq_scalar_22) : "v17");
            asm volatile("vfmacc.vf v20, %0, v27" :: "f"(dq_scalar_23) : "v20");
            asm volatile("vfmacc.vf v23, %0, v27" :: "f"(dq_scalar_24) : "v23");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_25) : "v2");
            asm volatile("vfmacc.vf v5, %0, v24" :: "f"(dq_scalar_26) : "v5");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_27) : "v8");
            asm volatile("vfmacc.vf v11, %0, v24" :: "f"(dq_scalar_28) : "v11");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_29) : "v14");
            asm volatile("vfmacc.vf v17, %0, v24" :: "f"(dq_scalar_30) : "v17");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_31) : "v20");
            asm volatile("vfmacc.vf v23, %0, v24" :: "f"(dq_scalar_32) : "v23");
            asm volatile("vfmacc.vf v2, %0, v25" :: "f"(W[t11][t14][1][2]) : "v2");
            asm volatile("vfmacc.vf v5, %0, v25" :: "f"(W[t11 + 1][t14][1][2]) : "v5");
            asm volatile("vfmacc.vf v8, %0, v25" :: "f"(W[t11 + 2][t14][1][2]) : "v8");
            asm volatile("vfmacc.vf v11, %0, v25" :: "f"(W[t11 + 3][t14][1][2]) : "v11");
            asm volatile("vfmacc.vf v14, %0, v25" :: "f"(W[t11 + 4][t14][1][2]) : "v14");
            asm volatile("vfmacc.vf v17, %0, v25" :: "f"(W[t11 + 5][t14][1][2]) : "v17");
            asm volatile("vfmacc.vf v20, %0, v25" :: "f"(W[t11 + 6][t14][1][2]) : "v20");
            asm volatile("vfmacc.vf v23, %0, v25" :: "f"(W[t11 + 7][t14][1][2]) : "v23");
            float dq_scalar_33 = W[t11][t14][2][0];
            asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_33) : "v0");
            asm volatile("vfslide1down.vf v24, v26, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v27, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 2)) + 0]) : "memory", "v27");
            float dq_scalar_34 = W[t11 + 1][t14][2][0];
            asm volatile("vfmacc.vf v3, %0, v26" :: "f"(dq_scalar_34) : "v3");
            float dq_scalar_35 = W[t11 + 2][t14][2][0];
            asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_35) : "v6");
            float dq_scalar_36 = W[t11 + 3][t14][2][0];
            asm volatile("vfmacc.vf v9, %0, v26" :: "f"(dq_scalar_36) : "v9");
            float dq_scalar_37 = W[t11 + 4][t14][2][0];
            asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_37) : "v12");
            float dq_scalar_38 = W[t11 + 5][t14][2][0];
            asm volatile("vfmacc.vf v15, %0, v26" :: "f"(dq_scalar_38) : "v15");
            float dq_scalar_39 = W[t11 + 6][t14][2][0];
            asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_39) : "v18");
            float dq_scalar_40 = W[t11 + 7][t14][2][0];
            asm volatile("vfmacc.vf v21, %0, v26" :: "f"(dq_scalar_40) : "v21");
            float dq_scalar_41 = W[t11][t14][2][1];
            asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_41) : "v0");
            float dq_scalar_42 = W[t11 + 1][t14][2][1];
            asm volatile("vfmacc.vf v3, %0, v24" :: "f"(dq_scalar_42) : "v3");
            float dq_scalar_43 = W[t11 + 2][t14][2][1];
            asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_43) : "v6");
            float dq_scalar_44 = W[t11 + 3][t14][2][1];
            asm volatile("vfmacc.vf v9, %0, v24" :: "f"(dq_scalar_44) : "v9");
            float dq_scalar_45 = W[t11 + 4][t14][2][1];
            asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_45) : "v12");
            float dq_scalar_46 = W[t11 + 5][t14][2][1];
            asm volatile("vfmacc.vf v15, %0, v24" :: "f"(dq_scalar_46) : "v15");
            float dq_scalar_47 = W[t11 + 6][t14][2][1];
            asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_47) : "v18");
            float dq_scalar_48 = W[t11 + 7][t14][2][1];
            asm volatile("vfmacc.vf v21, %0, v24" :: "f"(dq_scalar_48) : "v21");
            asm volatile("vfmacc.vf v0, %0, v25" :: "f"(W[t11][t14][2][2]) : "v0");
            asm volatile("vfmacc.vf v3, %0, v25" :: "f"(W[t11 + 1][t14][2][2]) : "v3");
            asm volatile("vfmacc.vf v6, %0, v25" :: "f"(W[t11 + 2][t14][2][2]) : "v6");
            asm volatile("vfmacc.vf v9, %0, v25" :: "f"(W[t11 + 3][t14][2][2]) : "v9");
            asm volatile("vfmacc.vf v12, %0, v25" :: "f"(W[t11 + 4][t14][2][2]) : "v12");
            asm volatile("vfmacc.vf v15, %0, v25" :: "f"(W[t11 + 5][t14][2][2]) : "v15");
            asm volatile("vfmacc.vf v18, %0, v25" :: "f"(W[t11 + 6][t14][2][2]) : "v18");
            asm volatile("vfmacc.vf v21, %0, v25" :: "f"(W[t11 + 7][t14][2][2]) : "v21");
            asm volatile("vfmacc.vf v1, %0, v27" :: "f"(dq_scalar_33) : "v1");
            asm volatile("vfslide1down.vf v24, v27, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v25");
            asm volatile("vle32.v v26, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 2)) + 0]) : "memory", "v26");
            asm volatile("vfmacc.vf v4, %0, v27" :: "f"(dq_scalar_34) : "v4");
            asm volatile("vfmacc.vf v7, %0, v27" :: "f"(dq_scalar_35) : "v7");
            asm volatile("vfmacc.vf v10, %0, v27" :: "f"(dq_scalar_36) : "v10");
            asm volatile("vfmacc.vf v13, %0, v27" :: "f"(dq_scalar_37) : "v13");
            asm volatile("vfmacc.vf v16, %0, v27" :: "f"(dq_scalar_38) : "v16");
            asm volatile("vfmacc.vf v19, %0, v27" :: "f"(dq_scalar_39) : "v19");
            asm volatile("vfmacc.vf v22, %0, v27" :: "f"(dq_scalar_40) : "v22");
            asm volatile("vfmacc.vf v1, %0, v24" :: "f"(dq_scalar_41) : "v1");
            asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_42) : "v4");
            asm volatile("vfmacc.vf v7, %0, v24" :: "f"(dq_scalar_43) : "v7");
            asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_44) : "v10");
            asm volatile("vfmacc.vf v13, %0, v24" :: "f"(dq_scalar_45) : "v13");
            asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_46) : "v16");
            asm volatile("vfmacc.vf v19, %0, v24" :: "f"(dq_scalar_47) : "v19");
            asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_48) : "v22");
            asm volatile("vfmacc.vf v1, %0, v25" :: "f"(W[t11][t14][2][2]) : "v1");
            asm volatile("vfmacc.vf v4, %0, v25" :: "f"(W[t11 + 1][t14][2][2]) : "v4");
            asm volatile("vfmacc.vf v7, %0, v25" :: "f"(W[t11 + 2][t14][2][2]) : "v7");
            asm volatile("vfmacc.vf v10, %0, v25" :: "f"(W[t11 + 3][t14][2][2]) : "v10");
            asm volatile("vfmacc.vf v13, %0, v25" :: "f"(W[t11 + 4][t14][2][2]) : "v13");
            asm volatile("vfmacc.vf v16, %0, v25" :: "f"(W[t11 + 5][t14][2][2]) : "v16");
            asm volatile("vfmacc.vf v19, %0, v25" :: "f"(W[t11 + 6][t14][2][2]) : "v19");
            asm volatile("vfmacc.vf v22, %0, v25" :: "f"(W[t11 + 7][t14][2][2]) : "v22");
            asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_33) : "v2");
            asm volatile("vfslide1down.vf v24, v26, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v24");
            asm volatile("vfslide1down.vf v25, v24, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v25");
            asm volatile("vfmacc.vf v5, %0, v26" :: "f"(dq_scalar_34) : "v5");
            asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_35) : "v8");
            asm volatile("vfmacc.vf v11, %0, v26" :: "f"(dq_scalar_36) : "v11");
            asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_37) : "v14");
            asm volatile("vfmacc.vf v17, %0, v26" :: "f"(dq_scalar_38) : "v17");
            asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_39) : "v20");
            asm volatile("vfmacc.vf v23, %0, v26" :: "f"(dq_scalar_40) : "v23");
            asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_41) : "v2");
            asm volatile("vfmacc.vf v5, %0, v24" :: "f"(dq_scalar_42) : "v5");
            asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_43) : "v8");
            asm volatile("vfmacc.vf v11, %0, v24" :: "f"(dq_scalar_44) : "v11");
            asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_45) : "v14");
            asm volatile("vfmacc.vf v17, %0, v24" :: "f"(dq_scalar_46) : "v17");
            asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_47) : "v20");
            asm volatile("vfmacc.vf v23, %0, v24" :: "f"(dq_scalar_48) : "v23");
            asm volatile("vfmacc.vf v2, %0, v25" :: "f"(W[t11][t14][2][2]) : "v2");
            asm volatile("vfmacc.vf v5, %0, v25" :: "f"(W[t11 + 1][t14][2][2]) : "v5");
            asm volatile("vfmacc.vf v8, %0, v25" :: "f"(W[t11 + 2][t14][2][2]) : "v8");
            asm volatile("vfmacc.vf v11, %0, v25" :: "f"(W[t11 + 3][t14][2][2]) : "v11");
            asm volatile("vfmacc.vf v14, %0, v25" :: "f"(W[t11 + 4][t14][2][2]) : "v14");
            asm volatile("vfmacc.vf v17, %0, v25" :: "f"(W[t11 + 5][t14][2][2]) : "v17");
            asm volatile("vfmacc.vf v20, %0, v25" :: "f"(W[t11 + 6][t14][2][2]) : "v20");
            asm volatile("vfmacc.vf v23, %0, v25" :: "f"(W[t11 + 7][t14][2][2]) : "v23");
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v1, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v1, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v2, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v3, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v3, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v4, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v5, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v5, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v6, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v6, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v7, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v7, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v8, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v8, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v9, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v9, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v10, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v10, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v11, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v11, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v12, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v12, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v13, (%0)" :: "r"(&D[t9 + 1][t11 + 4][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v13, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v14, (%0)" :: "r"(&D[t9 + 2][t11 + 4][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v14, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v15, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v15, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v16, (%0)" :: "r"(&D[t9 + 1][t11 + 5][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v16, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v17, (%0)" :: "r"(&D[t9 + 2][t11 + 5][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v17, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v18, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v18, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v19, (%0)" :: "r"(&D[t9 + 1][t11 + 6][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v19, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v20, (%0)" :: "r"(&D[t9 + 2][t11 + 6][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v20, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v21, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v21, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v22, (%0)" :: "r"(&D[t9 + 1][t11 + 7][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v22, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v23, (%0)" :: "r"(&D[t9 + 2][t11 + 7][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v23, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
      for (; t11 <= 63; t11++) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v3, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v3");
            float dq_scalar_49 = W[t11][t14][0][0];
            asm volatile("vfmacc.vf v0, %0, v3" :: "f"(dq_scalar_49) : "v0");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v4");
            asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v5");
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 0)) + 0]) : "memory", "v6");
            float dq_scalar_50 = W[t11][t14][0][1];
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_50) : "v0");
            float dq_scalar_51 = W[t11][t14][0][2];
            asm volatile("vfmacc.vf v0, %0, v5" :: "f"(dq_scalar_51) : "v0");
            asm volatile("vfmacc.vf v1, %0, v6" :: "f"(dq_scalar_49) : "v1");
            asm volatile("vfslide1down.vf v3, v6, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v5, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 0)) + 0]) : "memory", "v5");
            asm volatile("vfmacc.vf v1, %0, v3" :: "f"(dq_scalar_50) : "v1");
            asm volatile("vfmacc.vf v1, %0, v4" :: "f"(dq_scalar_51) : "v1");
            asm volatile("vfmacc.vf v2, %0, v5" :: "f"(dq_scalar_49) : "v2");
            asm volatile("vfslide1down.vf v3, v5, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v6");
            asm volatile("vfmacc.vf v2, %0, v3" :: "f"(dq_scalar_50) : "v2");
            asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_51) : "v2");
            float dq_scalar_52 = W[t11][t14][1][0];
            asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_52) : "v0");
            asm volatile("vfslide1down.vf v3, v6, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v5, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 1)) + 0]) : "memory", "v5");
            float dq_scalar_53 = W[t11][t14][1][1];
            asm volatile("vfmacc.vf v0, %0, v3" :: "f"(dq_scalar_53) : "v0");
            float dq_scalar_54 = W[t11][t14][1][2];
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_54) : "v0");
            asm volatile("vfmacc.vf v1, %0, v5" :: "f"(dq_scalar_52) : "v1");
            asm volatile("vfslide1down.vf v3, v5, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 1)) + 0]) : "memory", "v6");
            asm volatile("vfmacc.vf v1, %0, v3" :: "f"(dq_scalar_53) : "v1");
            asm volatile("vfmacc.vf v1, %0, v4" :: "f"(dq_scalar_54) : "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_52) : "v2");
            asm volatile("vfslide1down.vf v3, v6, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v5, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v5");
            asm volatile("vfmacc.vf v2, %0, v3" :: "f"(dq_scalar_53) : "v2");
            asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_54) : "v2");
            float dq_scalar_55 = W[t11][t14][2][0];
            asm volatile("vfmacc.vf v0, %0, v5" :: "f"(dq_scalar_55) : "v0");
            asm volatile("vfslide1down.vf v3, v5, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v6, (%0)" :: "r"(&I[t9 + 1][t14][(di_x + (18 * 2)) + 0]) : "memory", "v6");
            float dq_scalar_56 = W[t11][t14][2][1];
            asm volatile("vfmacc.vf v0, %0, v3" :: "f"(dq_scalar_56) : "v0");
            float dq_scalar_57 = W[t11][t14][2][2];
            asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_57) : "v0");
            asm volatile("vfmacc.vf v1, %0, v6" :: "f"(dq_scalar_55) : "v1");
            asm volatile("vfslide1down.vf v3, v6, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 1][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v4");
            asm volatile("vle32.v v5, (%0)" :: "r"(&I[t9 + 2][t14][(di_x + (18 * 2)) + 0]) : "memory", "v5");
            asm volatile("vfmacc.vf v1, %0, v3" :: "f"(dq_scalar_56) : "v1");
            asm volatile("vfmacc.vf v1, %0, v4" :: "f"(dq_scalar_57) : "v1");
            asm volatile("vfmacc.vf v2, %0, v5" :: "f"(dq_scalar_55) : "v2");
            asm volatile("vfslide1down.vf v3, v5, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v3");
            asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(*(&I[t9 + 2][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v4");
            asm volatile("vfmacc.vf v2, %0, v3" :: "f"(dq_scalar_56) : "v2");
            asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_57) : "v2");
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v1, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v1, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 1][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v2, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9 + 2][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
    }
    for (; t9 <= min(31, (12 * t2) + 11); t9++) {
      for (t11 = 0; t11 <= (63 - 7); t11 += 8) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
          asm volatile("vmv.v.i v0, 0" ::: "v0");
          asm volatile("vmv.v.i v1, 0" ::: "v1");
          asm volatile("vmv.v.i v2, 0" ::: "v2");
          asm volatile("vmv.v.i v3, 0" ::: "v3");
          asm volatile("vmv.v.i v4, 0" ::: "v4");
          asm volatile("vmv.v.i v5, 0" ::: "v5");
          asm volatile("vmv.v.i v6, 0" ::: "v6");
          asm volatile("vmv.v.i v7, 0" ::: "v7");
          for (t14 = 0; t14 <= 63; t14++) {
            asm volatile("vle32.v v8, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 0)) + 0]) : "memory", "v8");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][0][0]) : "v0");
            asm volatile("vfslide1down.vf v9, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 1] + vl - 1)) : "v9");
            asm volatile("vfslide1down.vf v10, v9, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 0)) + 2] + vl - 1)) : "v10");
            asm volatile("vle32.v v11, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 1)) + 0]) : "memory", "v11");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(W[t11 + 1][t14][0][0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 2][t14][0][0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(W[t11 + 3][t14][0][0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 4][t14][0][0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(W[t11 + 5][t14][0][0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 6][t14][0][0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v8" :: "f"(W[t11 + 7][t14][0][0]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(W[t11][t14][0][1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(W[t11 + 1][t14][0][1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(W[t11 + 2][t14][0][1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(W[t11 + 3][t14][0][1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(W[t11 + 4][t14][0][1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(W[t11 + 5][t14][0][1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(W[t11 + 6][t14][0][1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(W[t11 + 7][t14][0][1]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t11][t14][0][2]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v10" :: "f"(W[t11 + 1][t14][0][2]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t11 + 2][t14][0][2]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v10" :: "f"(W[t11 + 3][t14][0][2]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[t11 + 4][t14][0][2]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v10" :: "f"(W[t11 + 5][t14][0][2]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[t11 + 6][t14][0][2]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v10" :: "f"(W[t11 + 7][t14][0][2]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v11" :: "f"(W[t11][t14][1][0]) : "v0");
            asm volatile("vfslide1down.vf v8, v11, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 1] + vl - 1)) : "v8");
            asm volatile("vfslide1down.vf v9, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 1)) + 2] + vl - 1)) : "v9");
            asm volatile("vle32.v v10, (%0)" :: "r"(&I[t9][t14][(di_x + (18 * 2)) + 0]) : "memory", "v10");
            asm volatile("vfmacc.vf v1, %0, v11" :: "f"(W[t11 + 1][t14][1][0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v11" :: "f"(W[t11 + 2][t14][1][0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v11" :: "f"(W[t11 + 3][t14][1][0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v11" :: "f"(W[t11 + 4][t14][1][0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v11" :: "f"(W[t11 + 5][t14][1][0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v11" :: "f"(W[t11 + 6][t14][1][0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v11" :: "f"(W[t11 + 7][t14][1][0]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][1][1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(W[t11 + 1][t14][1][1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 2][t14][1][1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(W[t11 + 3][t14][1][1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 4][t14][1][1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(W[t11 + 5][t14][1][1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 6][t14][1][1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v8" :: "f"(W[t11 + 7][t14][1][1]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(W[t11][t14][1][2]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(W[t11 + 1][t14][1][2]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(W[t11 + 2][t14][1][2]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(W[t11 + 3][t14][1][2]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(W[t11 + 4][t14][1][2]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(W[t11 + 5][t14][1][2]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(W[t11 + 6][t14][1][2]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(W[t11 + 7][t14][1][2]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[t11][t14][2][0]) : "v0");
            asm volatile("vfslide1down.vf v8, v10, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 1] + vl - 1)) : "v8");
            asm volatile("vfslide1down.vf v9, v8, %0" :: "f"(*(&I[t9][t14][(di_x + (18 * 2)) + 2] + vl - 1)) : "v9");
            asm volatile("vfmacc.vf v1, %0, v10" :: "f"(W[t11 + 1][t14][2][0]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[t11 + 2][t14][2][0]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v10" :: "f"(W[t11 + 3][t14][2][0]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[t11 + 4][t14][2][0]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v10" :: "f"(W[t11 + 5][t14][2][0]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[t11 + 6][t14][2][0]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v10" :: "f"(W[t11 + 7][t14][2][0]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[t11][t14][2][1]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v8" :: "f"(W[t11 + 1][t14][2][1]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[t11 + 2][t14][2][1]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v8" :: "f"(W[t11 + 3][t14][2][1]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[t11 + 4][t14][2][1]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v8" :: "f"(W[t11 + 5][t14][2][1]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v8" :: "f"(W[t11 + 6][t14][2][1]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v8" :: "f"(W[t11 + 7][t14][2][1]) : "v7");
            asm volatile("vfmacc.vf v0, %0, v9" :: "f"(W[t11][t14][2][2]) : "v0");
            asm volatile("vfmacc.vf v1, %0, v9" :: "f"(W[t11 + 1][t14][2][2]) : "v1");
            asm volatile("vfmacc.vf v2, %0, v9" :: "f"(W[t11 + 2][t14][2][2]) : "v2");
            asm volatile("vfmacc.vf v3, %0, v9" :: "f"(W[t11 + 3][t14][2][2]) : "v3");
            asm volatile("vfmacc.vf v4, %0, v9" :: "f"(W[t11 + 4][t14][2][2]) : "v4");
            asm volatile("vfmacc.vf v5, %0, v9" :: "f"(W[t11 + 5][t14][2][2]) : "v5");
            asm volatile("vfmacc.vf v6, %0, v9" :: "f"(W[t11 + 6][t14][2][2]) : "v6");
            asm volatile("vfmacc.vf v7, %0, v9" :: "f"(W[t11 + 7][t14][2][2]) : "v7");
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v1, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v1, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 1][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v2, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v2, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 2][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v3, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v3, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 3][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v4, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v4, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 4][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v5, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v5, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 5][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v6, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v6, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 6][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              {
                size_t fc_pending=fc_off;
                if(!fc_pending) {
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v7, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v7, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11 + 7][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
      for (; t11 <= 63; t11++) {
        for (di_x = 0; di_x <= (287); di_x += (long)vl) {
          size_t di_avl = (size_t)((287) - di_x + 1);
          asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(di_avl) : "memory");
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
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
                  asm volatile("vse32.v v0, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory");
                } else {
                  size_t fc_shift=fc_pending & -fc_pending;
                  fc_pending-=fc_shift;
                  asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                  asm volatile("vslidedown.vx v31, v0, %0" :: "r"(fc_shift) : "v31", "memory");
                  unsigned fc_bank=0;
                  while(fc_pending) {
                    fc_shift=fc_pending & -fc_pending;
                    fc_pending-=fc_shift;
                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                    if(!fc_bank) { asm volatile("vslidedown.vx v30, v31, %0" :: "r"(fc_shift) : "v30", "memory"); }
                    else { asm volatile("vslidedown.vx v31, v30, %0" :: "r"(fc_shift) : "v31", "memory"); }
                    fc_bank^=1;
                  }
                  if(!fc_bank) { asm volatile("vse32.v v31, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                  else { asm volatile("vse32.v v30, (%0)" :: "r"(&D[t9][t11][fc_t/FC_WP][fc_col]) : "memory"); }
                }
              }
              fc_off+=fc_len;
            }
            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"((size_t)(vl)) : "memory");
          }
        }
      }
    }
  }
}

void run_case(void) { compute(); }
