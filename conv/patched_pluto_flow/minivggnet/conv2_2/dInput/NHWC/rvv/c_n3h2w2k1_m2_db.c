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
void dp_c_n3h2w2k1_m2_db(void);
void dp_c_n3h2w2k1_m2_db(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)64));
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
    for (t11 = 13 * t2; t11 <= (min(31, (13 * t2) + 12) - 2); t11 += 3) {
      for (t13 = 0; t13 <= (15 - 1); t13 += 2) {
        for (t15 = 0; t15 <= (15 - 1); t15 += 2) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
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
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v24", "v25");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(I[t11 + 1][t13 + 0][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(I[t11 + 2][t13 + 0][t15 + 0][t18]) : "v4", "v5");
              float dq_scalar_1 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_1) : "v6", "v7");
              float dq_scalar_2 = I[t11 + 1][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_2) : "v8", "v9");
              float dq_scalar_3 = I[t11 + 2][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_3) : "v10", "v11");
              float dq_scalar_4 = I[t11][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_4) : "v12", "v13");
              float dq_scalar_5 = I[t11 + 1][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_5) : "v14", "v15");
              float dq_scalar_6 = I[t11 + 2][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_6) : "v16", "v17");
              float dq_scalar_7 = I[t11][(t13 + 1) + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_7) : "v18", "v19");
              float dq_scalar_8 = I[t11 + 1][(t13 + 1) + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_8) : "v20", "v21");
              float dq_scalar_9 = I[t11 + 2][(t13 + 1) + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_9) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_4) : "v0", "v1");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v24", "v25");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_5) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_6) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_7) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_8) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_9) : "v10", "v11");
              float dq_scalar_10 = I[t11][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_10) : "v12", "v13");
              float dq_scalar_11 = I[t11 + 1][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_11) : "v14", "v15");
              float dq_scalar_12 = I[t11 + 2][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_12) : "v16", "v17");
              float dq_scalar_13 = I[t11][(t13 + 1) + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_13) : "v18", "v19");
              float dq_scalar_14 = I[t11 + 1][(t13 + 1) + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_14) : "v20", "v21");
              float dq_scalar_15 = I[t11 + 2][(t13 + 1) + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_15) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_10) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_11) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_12) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_13) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_14) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_15) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(I[t11][t13 + 0][(t15 + 1) + 2][t18]) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(I[t11 + 1][t13 + 0][(t15 + 1) + 2][t18]) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(I[t11 + 2][t13 + 0][(t15 + 1) + 2][t18]) : "v16", "v17");
              float dq_scalar_16 = I[t11][(t13 + 1) + 0][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_16) : "v18", "v19");
              float dq_scalar_17 = I[t11 + 1][(t13 + 1) + 0][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_17) : "v20", "v21");
              float dq_scalar_18 = I[t11 + 2][(t13 + 1) + 0][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_18) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_1) : "v0", "v1");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v24", "v25");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_2) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_3) : "v4", "v5");
              float dq_scalar_19 = I[t11][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_19) : "v6", "v7");
              float dq_scalar_20 = I[t11 + 1][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_20) : "v8", "v9");
              float dq_scalar_21 = I[t11 + 2][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_21) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_7) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_8) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_9) : "v16", "v17");
              float dq_scalar_22 = I[t11][(t13 + 1) + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_22) : "v18", "v19");
              float dq_scalar_23 = I[t11 + 1][(t13 + 1) + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_23) : "v20", "v21");
              float dq_scalar_24 = I[t11 + 2][(t13 + 1) + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_24) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_7) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_8) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_9) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_22) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_23) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_24) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_13) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_14) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_15) : "v16", "v17");
              float dq_scalar_25 = I[t11][(t13 + 1) + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_25) : "v18", "v19");
              float dq_scalar_26 = I[t11 + 1][(t13 + 1) + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_26) : "v20", "v21");
              float dq_scalar_27 = I[t11 + 2][(t13 + 1) + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_27) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_13) : "v0", "v1");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v24", "v25");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_14) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_15) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_25) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_26) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_27) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_16) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_17) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_18) : "v16", "v17");
              float dq_scalar_28 = I[t11][(t13 + 1) + 1][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_28) : "v18", "v19");
              float dq_scalar_29 = I[t11 + 1][(t13 + 1) + 1][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_29) : "v20", "v21");
              float dq_scalar_30 = I[t11 + 2][(t13 + 1) + 1][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_30) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_19) : "v0", "v1");
              asm volatile("vle32.v v26, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v26", "v27");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_20) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_21) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(I[t11][(t13 + 1) + 2][t15 + 0][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(I[t11 + 1][(t13 + 1) + 2][t15 + 0][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(I[t11 + 2][(t13 + 1) + 2][t15 + 0][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_22) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_23) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_24) : "v16", "v17");
              float dq_scalar_31 = I[t11][(t13 + 1) + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(dq_scalar_31) : "v18", "v19");
              float dq_scalar_32 = I[t11 + 1][(t13 + 1) + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_32) : "v20", "v21");
              float dq_scalar_33 = I[t11 + 2][(t13 + 1) + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(dq_scalar_33) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v26" :: "f"(dq_scalar_22) : "v0", "v1");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v24", "v25");
              asm volatile("vfmacc.vf v2, %0, v26" :: "f"(dq_scalar_23) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v26" :: "f"(dq_scalar_24) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v26" :: "f"(dq_scalar_31) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v26" :: "f"(dq_scalar_32) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v26" :: "f"(dq_scalar_33) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v26" :: "f"(dq_scalar_25) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v26" :: "f"(dq_scalar_26) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v26" :: "f"(dq_scalar_27) : "v16", "v17");
              float dq_scalar_34 = I[t11][(t13 + 1) + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v18, %0, v26" :: "f"(dq_scalar_34) : "v18", "v19");
              float dq_scalar_35 = I[t11 + 1][(t13 + 1) + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v20, %0, v26" :: "f"(dq_scalar_35) : "v20", "v21");
              float dq_scalar_36 = I[t11 + 2][(t13 + 1) + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v22, %0, v26" :: "f"(dq_scalar_36) : "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_25) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v24" :: "f"(dq_scalar_26) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_27) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v24" :: "f"(dq_scalar_34) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_35) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v24" :: "f"(dq_scalar_36) : "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_28) : "v12", "v13");
              asm volatile("vfmacc.vf v14, %0, v24" :: "f"(dq_scalar_29) : "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_30) : "v16", "v17");
              asm volatile("vfmacc.vf v18, %0, v24" :: "f"(I[t11][(t13 + 1) + 2][(t15 + 1) + 2][t18]) : "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(I[t11 + 1][(t13 + 1) + 2][(t15 + 1) + 2][t18]) : "v20", "v21");
              asm volatile("vfmacc.vf v22, %0, v24" :: "f"(I[t11 + 2][(t13 + 1) + 2][(t15 + 1) + 2][t18]) : "v22", "v23");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 2][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v14, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v16, (%0)" :: "r"(&O[t11 + 2][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v18, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v20, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v22, (%0)" :: "r"(&O[t11 + 2][t13 + 1][t15 + 1][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(I[t11 + 1][t13 + 0][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(I[t11 + 2][t13 + 0][t15 + 0][t18]) : "v4", "v5");
              float dq_scalar_37 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_37) : "v6", "v7");
              float dq_scalar_38 = I[t11 + 1][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_38) : "v8", "v9");
              float dq_scalar_39 = I[t11 + 2][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_39) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(I[t11 + 1][t13 + 0][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(I[t11 + 2][t13 + 0][t15 + 1][t18]) : "v4", "v5");
              float dq_scalar_40 = I[t11][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_40) : "v6", "v7");
              float dq_scalar_41 = I[t11 + 1][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_41) : "v8", "v9");
              float dq_scalar_42 = I[t11 + 2][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_42) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(I[t11 + 1][t13 + 0][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(I[t11 + 2][t13 + 0][t15 + 2][t18]) : "v4", "v5");
              float dq_scalar_43 = I[t11][(t13 + 1) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_43) : "v6", "v7");
              float dq_scalar_44 = I[t11 + 1][(t13 + 1) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_44) : "v8", "v9");
              float dq_scalar_45 = I[t11 + 2][(t13 + 1) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_45) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_37) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_38) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_39) : "v4", "v5");
              float dq_scalar_46 = I[t11][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_46) : "v6", "v7");
              float dq_scalar_47 = I[t11 + 1][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_47) : "v8", "v9");
              float dq_scalar_48 = I[t11 + 2][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_48) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_40) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_41) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_42) : "v4", "v5");
              float dq_scalar_49 = I[t11][(t13 + 1) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_49) : "v6", "v7");
              float dq_scalar_50 = I[t11 + 1][(t13 + 1) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_50) : "v8", "v9");
              float dq_scalar_51 = I[t11 + 2][(t13 + 1) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_51) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_43) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_44) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_45) : "v4", "v5");
              float dq_scalar_52 = I[t11][(t13 + 1) + 1][t15 + 2][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_52) : "v6", "v7");
              float dq_scalar_53 = I[t11 + 1][(t13 + 1) + 1][t15 + 2][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_53) : "v8", "v9");
              float dq_scalar_54 = I[t11 + 2][(t13 + 1) + 1][t15 + 2][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_54) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_46) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_47) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_48) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(I[t11][(t13 + 1) + 2][t15 + 0][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(I[t11 + 1][(t13 + 1) + 2][t15 + 0][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(I[t11 + 2][(t13 + 1) + 2][t15 + 0][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_49) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_50) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_51) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(I[t11][(t13 + 1) + 2][t15 + 1][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(I[t11 + 1][(t13 + 1) + 2][t15 + 1][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(I[t11 + 2][(t13 + 1) + 2][t15 + 1][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_52) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_53) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_54) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(I[t11][(t13 + 1) + 2][t15 + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(I[t11 + 1][(t13 + 1) + 2][t15 + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(I[t11 + 2][(t13 + 1) + 2][t15 + 2][t18]) : "v10", "v11");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11 + 1][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 2][t13 + 1][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= (15 - 1); t15 += 2) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(I[t11 + 1][t13 + 0][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(I[t11 + 2][t13 + 0][t15 + 0][t18]) : "v4", "v5");
              float dq_scalar_55 = I[t11][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_55) : "v6", "v7");
              float dq_scalar_56 = I[t11 + 1][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_56) : "v8", "v9");
              float dq_scalar_57 = I[t11 + 2][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_57) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_55) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_56) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_57) : "v4", "v5");
              float dq_scalar_58 = I[t11][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_58) : "v6", "v7");
              float dq_scalar_59 = I[t11 + 1][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_59) : "v8", "v9");
              float dq_scalar_60 = I[t11 + 2][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_60) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_58) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_59) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_60) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(I[t11][t13 + 0][(t15 + 1) + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(I[t11 + 1][t13 + 0][(t15 + 1) + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(I[t11 + 2][t13 + 0][(t15 + 1) + 2][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(I[t11 + 1][t13 + 1][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(I[t11 + 2][t13 + 1][t15 + 0][t18]) : "v4", "v5");
              float dq_scalar_61 = I[t11][t13 + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_61) : "v6", "v7");
              float dq_scalar_62 = I[t11 + 1][t13 + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_62) : "v8", "v9");
              float dq_scalar_63 = I[t11 + 2][t13 + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_63) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_61) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_62) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_63) : "v4", "v5");
              float dq_scalar_64 = I[t11][t13 + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_64) : "v6", "v7");
              float dq_scalar_65 = I[t11 + 1][t13 + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_65) : "v8", "v9");
              float dq_scalar_66 = I[t11 + 2][t13 + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_66) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_64) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_65) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_66) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(I[t11][t13 + 1][(t15 + 1) + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(I[t11 + 1][t13 + 1][(t15 + 1) + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(I[t11 + 2][t13 + 1][(t15 + 1) + 2][t18]) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v14, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v14", "v15");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(I[t11 + 1][t13 + 2][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(I[t11 + 2][t13 + 2][t15 + 0][t18]) : "v4", "v5");
              float dq_scalar_67 = I[t11][t13 + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(dq_scalar_67) : "v6", "v7");
              float dq_scalar_68 = I[t11 + 1][t13 + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(dq_scalar_68) : "v8", "v9");
              float dq_scalar_69 = I[t11 + 2][t13 + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(dq_scalar_69) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v14" :: "f"(dq_scalar_67) : "v0", "v1");
              asm volatile("vle32.v v12, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v12", "v13");
              asm volatile("vfmacc.vf v2, %0, v14" :: "f"(dq_scalar_68) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v14" :: "f"(dq_scalar_69) : "v4", "v5");
              float dq_scalar_70 = I[t11][t13 + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v14" :: "f"(dq_scalar_70) : "v6", "v7");
              float dq_scalar_71 = I[t11 + 1][t13 + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v14" :: "f"(dq_scalar_71) : "v8", "v9");
              float dq_scalar_72 = I[t11 + 2][t13 + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v10, %0, v14" :: "f"(dq_scalar_72) : "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v12" :: "f"(dq_scalar_70) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v12" :: "f"(dq_scalar_71) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v12" :: "f"(dq_scalar_72) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v12" :: "f"(I[t11][t13 + 2][(t15 + 1) + 2][t18]) : "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v12" :: "f"(I[t11 + 1][t13 + 2][(t15 + 1) + 2][t18]) : "v8", "v9");
              asm volatile("vfmacc.vf v10, %0, v12" :: "f"(I[t11 + 2][t13 + 2][(t15 + 1) + 2][t18]) : "v10", "v11");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11 + 1][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v10, (%0)" :: "r"(&O[t11 + 2][t13][t15 + 1][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11 + 1][t13 + 0][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(I[t11 + 2][t13 + 0][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(I[t11 + 1][t13 + 0][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(I[t11 + 2][t13 + 0][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11 + 1][t13 + 0][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(I[t11 + 2][t13 + 0][t15 + 2][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(I[t11 + 1][t13 + 1][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(I[t11 + 2][t13 + 1][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11 + 1][t13 + 1][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(I[t11 + 2][t13 + 1][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(I[t11 + 1][t13 + 1][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(I[t11 + 2][t13 + 1][t15 + 2][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11 + 1][t13 + 2][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(I[t11 + 2][t13 + 2][t15 + 0][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(I[t11 + 1][t13 + 2][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(I[t11 + 2][t13 + 2][t15 + 1][t18]) : "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11 + 1][t13 + 2][t15 + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v6" :: "f"(I[t11 + 2][t13 + 2][t15 + 2][t18]) : "v4", "v5");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11 + 1][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11 + 2][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
    for (; t11 <= min(31, (13 * t2) + 12); t11++) {
      for (t13 = 0; t13 <= (15 - 1); t13 += 2) {
        for (t15 = 0; t15 <= (15 - 1); t15 += 2) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v10, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v10", "v11");
              float dq_scalar_73 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_73) : "v2", "v3");
              float dq_scalar_74 = I[t11][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_74) : "v4", "v5");
              float dq_scalar_75 = I[t11][(t13 + 1) + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_75) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_74) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_75) : "v2", "v3");
              float dq_scalar_76 = I[t11][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_76) : "v4", "v5");
              float dq_scalar_77 = I[t11][(t13 + 1) + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_77) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_76) : "v0", "v1");
              asm volatile("vle32.v v10, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v10", "v11");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_77) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(I[t11][t13 + 0][(t15 + 1) + 2][t18]) : "v4", "v5");
              float dq_scalar_78 = I[t11][(t13 + 1) + 0][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_78) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_73) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v8", "v9");
              float dq_scalar_79 = I[t11][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_79) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_75) : "v4", "v5");
              float dq_scalar_80 = I[t11][(t13 + 1) + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_80) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_75) : "v0", "v1");
              asm volatile("vle32.v v10, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v10", "v11");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_80) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_77) : "v4", "v5");
              float dq_scalar_81 = I[t11][(t13 + 1) + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_81) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_77) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_81) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_78) : "v4", "v5");
              float dq_scalar_82 = I[t11][(t13 + 1) + 1][(t15 + 1) + 2][t18];
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_82) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_79) : "v0", "v1");
              asm volatile("vle32.v v10, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v10", "v11");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(I[t11][(t13 + 1) + 2][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_80) : "v4", "v5");
              float dq_scalar_83 = I[t11][(t13 + 1) + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(dq_scalar_83) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v10" :: "f"(dq_scalar_80) : "v0", "v1");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v8", "v9");
              asm volatile("vfmacc.vf v2, %0, v10" :: "f"(dq_scalar_83) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :: "f"(dq_scalar_81) : "v4", "v5");
              float dq_scalar_84 = I[t11][(t13 + 1) + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v6, %0, v10" :: "f"(dq_scalar_84) : "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(dq_scalar_81) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v8" :: "f"(dq_scalar_84) : "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v8" :: "f"(dq_scalar_82) : "v4", "v5");
              asm volatile("vfmacc.vf v6, %0, v8" :: "f"(I[t11][(t13 + 1) + 2][(t15 + 1) + 2][t18]) : "v6", "v7");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
            asm volatile("vse32.v v6, (%0)" :: "r"(&O[t11][t13 + 1][t15 + 1][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_85 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_85) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_86 = I[t11][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_86) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_87 = I[t11][(t13 + 1) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_87) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_85) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_88 = I[t11][(t13 + 1) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_88) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_86) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_89 = I[t11][(t13 + 1) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_89) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_87) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_90 = I[t11][(t13 + 1) + 1][t15 + 2][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_90) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_88) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(I[t11][(t13 + 1) + 2][t15 + 0][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_89) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11][(t13 + 1) + 2][t15 + 1][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_90) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(I[t11][(t13 + 1) + 2][t15 + 2][t18]) : "v2", "v3");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= (15 - 1); t15 += 2) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_91 = I[t11][t13 + 0][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_91) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_91) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_92 = I[t11][t13 + 0][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_92) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_92) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v6", "v7");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(I[t11][t13 + 0][(t15 + 1) + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_93 = I[t11][t13 + 1][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_93) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_93) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_94 = I[t11][t13 + 1][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_94) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_94) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(I[t11][t13 + 1][(t15 + 1) + 2][t18]) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v6, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v6", "v7");
              float dq_scalar_95 = I[t11][t13 + 2][(t15 + 1) + 0][t18];
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(dq_scalar_95) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v6" :: "f"(dq_scalar_95) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v4", "v5");
              float dq_scalar_96 = I[t11][t13 + 2][(t15 + 1) + 1][t18];
              asm volatile("vfmacc.vf v2, %0, v6" :: "f"(dq_scalar_96) : "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(dq_scalar_96) : "v0", "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :: "f"(I[t11][t13 + 2][(t15 + 1) + 2][t18]) : "v2", "v3");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&O[t11][t13][t15 + 1][di_x]) : "memory");
          }
        }
        for (; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v4", "v5");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0", "v1");
              asm volatile("vle32.v v2, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v2", "v3");
              asm volatile("vfmacc.vf v0, %0, v2" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0", "v1");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
