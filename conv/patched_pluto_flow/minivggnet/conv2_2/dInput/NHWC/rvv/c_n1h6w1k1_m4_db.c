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
void dp_c_n1h6w1k1_m4_db(void);
void dp_c_n1h6w1k1_m4_db(void) {
size_t vl; long di_x;
asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"((size_t)64));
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
      for (t13 = 0; t13 <= (15 - 5); t13 += 6) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::: "v12", "v13", "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::: "v20", "v21", "v22", "v23");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v24", "v25", "v26", "v27");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v28", "v29", "v30", "v31");
              float dq_scalar_1 = I[t11][(t13 + 1) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_1) : "v4", "v5", "v6", "v7");
              float dq_scalar_2 = I[t11][(t13 + 2) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_2) : "v8", "v9", "v10", "v11");
              float dq_scalar_3 = I[t11][(t13 + 3) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_3) : "v12", "v13", "v14", "v15");
              float dq_scalar_4 = I[t11][(t13 + 4) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_4) : "v16", "v17", "v18", "v19");
              float dq_scalar_5 = I[t11][(t13 + 5) + 0][t15 + 0][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_5) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v24", "v25", "v26", "v27");
              float dq_scalar_6 = I[t11][(t13 + 1) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_6) : "v4", "v5", "v6", "v7");
              float dq_scalar_7 = I[t11][(t13 + 2) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_7) : "v8", "v9", "v10", "v11");
              float dq_scalar_8 = I[t11][(t13 + 3) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_8) : "v12", "v13", "v14", "v15");
              float dq_scalar_9 = I[t11][(t13 + 4) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_9) : "v16", "v17", "v18", "v19");
              float dq_scalar_10 = I[t11][(t13 + 5) + 0][t15 + 1][t18];
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_10) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v28", "v29", "v30", "v31");
              float dq_scalar_11 = I[t11][(t13 + 1) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_11) : "v4", "v5", "v6", "v7");
              float dq_scalar_12 = I[t11][(t13 + 2) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_12) : "v8", "v9", "v10", "v11");
              float dq_scalar_13 = I[t11][(t13 + 3) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_13) : "v12", "v13", "v14", "v15");
              float dq_scalar_14 = I[t11][(t13 + 4) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_14) : "v16", "v17", "v18", "v19");
              float dq_scalar_15 = I[t11][(t13 + 5) + 0][t15 + 2][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_15) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_1) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v24", "v25", "v26", "v27");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_2) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_3) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_4) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_5) : "v16", "v17", "v18", "v19");
              float dq_scalar_16 = I[t11][(t13 + 5) + 1][t15 + 0][t18];
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_16) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_6) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v28", "v29", "v30", "v31");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_7) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_8) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_9) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_10) : "v16", "v17", "v18", "v19");
              float dq_scalar_17 = I[t11][(t13 + 5) + 1][t15 + 1][t18];
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(dq_scalar_17) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_11) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v24", "v25", "v26", "v27");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_12) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_13) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_14) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_15) : "v16", "v17", "v18", "v19");
              float dq_scalar_18 = I[t11][(t13 + 5) + 1][t15 + 2][t18];
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(dq_scalar_18) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_2) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v28, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v28", "v29", "v30", "v31");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_3) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_4) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_5) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_16) : "v16", "v17", "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(I[t11][(t13 + 5) + 2][t15 + 0][t18]) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v28" :: "f"(dq_scalar_7) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v24, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v24", "v25", "v26", "v27");
              asm volatile("vfmacc.vf v4, %0, v28" :: "f"(dq_scalar_8) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :: "f"(dq_scalar_9) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :: "f"(dq_scalar_10) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :: "f"(dq_scalar_17) : "v16", "v17", "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :: "f"(I[t11][(t13 + 5) + 2][t15 + 1][t18]) : "v20", "v21", "v22", "v23");
              asm volatile("vfmacc.vf v0, %0, v24" :: "f"(dq_scalar_12) : "v0", "v1", "v2", "v3");
              asm volatile("vfmacc.vf v4, %0, v24" :: "f"(dq_scalar_13) : "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v8, %0, v24" :: "f"(dq_scalar_14) : "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v12, %0, v24" :: "f"(dq_scalar_15) : "v12", "v13", "v14", "v15");
              asm volatile("vfmacc.vf v16, %0, v24" :: "f"(dq_scalar_18) : "v16", "v17", "v18", "v19");
              asm volatile("vfmacc.vf v20, %0, v24" :: "f"(I[t11][(t13 + 5) + 2][t15 + 2][t18]) : "v20", "v21", "v22", "v23");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
            asm volatile("vse32.v v4, (%0)" :: "r"(&O[t11][t13 + 1][t15][di_x]) : "memory");
            asm volatile("vse32.v v8, (%0)" :: "r"(&O[t11][t13 + 2][t15][di_x]) : "memory");
            asm volatile("vse32.v v12, (%0)" :: "r"(&O[t11][t13 + 3][t15][di_x]) : "memory");
            asm volatile("vse32.v v16, (%0)" :: "r"(&O[t11][t13 + 4][t15][di_x]) : "memory");
            asm volatile("vse32.v v20, (%0)" :: "r"(&O[t11][t13 + 5][t15][di_x]) : "memory");
          }
        }
      }
      for (; t13 <= 15; t13++) {
        for (t15 = 0; t15 <= 15; t15++) {
          for (di_x = 0; di_x <= (63); di_x += (long)vl) {
            asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
            for (t18 = 0; t18 <= 63; t18++) {
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][0][t18][di_x]) : "memory", "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 0][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[0][1][t18][di_x]) : "memory", "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 0][t15 + 1][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[0][2][t18][di_x]) : "memory", "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 0][t15 + 2][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[1][0][t18][di_x]) : "memory", "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 1][t15 + 0][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[1][1][t18][di_x]) : "memory", "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 1][t15 + 1][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[1][2][t18][di_x]) : "memory", "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 1][t15 + 2][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][0][t18][di_x]) : "memory", "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 2][t15 + 0][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v8, (%0)" :: "r"(&W[2][1][t18][di_x]) : "memory", "v8", "v9", "v10", "v11");
              asm volatile("vfmacc.vf v0, %0, v8" :: "f"(I[t11][t13 + 2][t15 + 1][t18]) : "v0", "v1", "v2", "v3");
              asm volatile("vle32.v v4, (%0)" :: "r"(&W[2][2][t18][di_x]) : "memory", "v4", "v5", "v6", "v7");
              asm volatile("vfmacc.vf v0, %0, v4" :: "f"(I[t11][t13 + 2][t15 + 2][t18]) : "v0", "v1", "v2", "v3");
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&O[t11][t13][t15][di_x]) : "memory");
          }
        }
      }
    }
  }
}
