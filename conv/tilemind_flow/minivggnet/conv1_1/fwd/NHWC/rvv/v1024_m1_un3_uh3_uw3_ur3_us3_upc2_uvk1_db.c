#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][34][34][3];
extern float W[3][3][3][32];
extern float O[32][32][32][32];
extern float bias[32];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
  for(t3 = 0;t3 <= 3;t3++) {
    for(t5 = 0;t5 <= (31 - 2);t5 += 3) {
      for(t6 = 0;t6 <= (31 - 2);t6 += 3) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            asm volatile("vmv.v.v v3, v0" :  :  : "v3");
            asm volatile("vmv.v.v v4, v0" :  :  : "v4");
            asm volatile("vmv.v.v v5, v0" :  :  : "v5");
            asm volatile("vmv.v.v v6, v0" :  :  : "v6");
            asm volatile("vmv.v.v v7, v0" :  :  : "v7");
            asm volatile("vmv.v.v v8, v0" :  :  : "v8");
            asm volatile("vmv.v.v v9, v0" :  :  : "v9");
            asm volatile("vmv.v.v v10, v0" :  :  : "v10");
            asm volatile("vmv.v.v v11, v0" :  :  : "v11");
            asm volatile("vmv.v.v v12, v0" :  :  : "v12");
            asm volatile("vmv.v.v v13, v0" :  :  : "v13");
            asm volatile("vmv.v.v v14, v0" :  :  : "v14");
            asm volatile("vmv.v.v v15, v0" :  :  : "v15");
            asm volatile("vmv.v.v v16, v0" :  :  : "v16");
            asm volatile("vmv.v.v v17, v0" :  :  : "v17");
            asm volatile("vmv.v.v v18, v0" :  :  : "v18");
            asm volatile("vmv.v.v v19, v0" :  :  : "v19");
            asm volatile("vmv.v.v v20, v0" :  :  : "v20");
            asm volatile("vmv.v.v v21, v0" :  :  : "v21");
            asm volatile("vmv.v.v v22, v0" :  :  : "v22");
            asm volatile("vmv.v.v v23, v0" :  :  : "v23");
            asm volatile("vmv.v.v v24, v0" :  :  : "v24");
            asm volatile("vmv.v.v v25, v0" :  :  : "v25");
            asm volatile("vmv.v.v v26, v0" :  :  : "v26");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v26");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v28, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v28", "memory");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v26");
              asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v28" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v28" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v28" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v28" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1]) : "v26");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v27, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v27", "memory");
              asm volatile("vfmacc.vf v0, %0, v27" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v27" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v27" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v27" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v9, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v9");
              asm volatile("vfmacc.vf v10, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v10");
              asm volatile("vfmacc.vf v11, %0, v27" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v11");
              asm volatile("vfmacc.vf v12, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10]) : "v12");
              asm volatile("vfmacc.vf v13, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v13");
              asm volatile("vfmacc.vf v14, %0, v27" :  : "f"(I[t5 + 1][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v14");
              asm volatile("vfmacc.vf v15, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10]) : "v15");
              asm volatile("vfmacc.vf v16, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v16");
              asm volatile("vfmacc.vf v17, %0, v27" :  : "f"(I[t5 + 2][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v17");
              asm volatile("vfmacc.vf v18, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v18");
              asm volatile("vfmacc.vf v19, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v19");
              asm volatile("vfmacc.vf v20, %0, v27" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v20");
              asm volatile("vfmacc.vf v21, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10]) : "v21");
              asm volatile("vfmacc.vf v22, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v22");
              asm volatile("vfmacc.vf v23, %0, v27" :  : "f"(I[t5 + 1][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v23");
              asm volatile("vfmacc.vf v24, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10]) : "v24");
              asm volatile("vfmacc.vf v25, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v25");
              asm volatile("vfmacc.vf v26, %0, v27" :  : "f"(I[t5 + 2][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v26");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5 + 2][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 2][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5 + 2][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v15, (%0)" :  : "r"(&O[t5 + 2][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t5 + 2][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v17, (%0)" :  : "r"(&O[t5 + 2][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t5][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v19, (%0)" :  : "r"(&O[t5][t6 + 2][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t5][t6 + 2][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v21, (%0)" :  : "r"(&O[t5 + 1][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t5 + 1][t6 + 2][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v23, (%0)" :  : "r"(&O[t5 + 1][t6 + 2][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t5 + 2][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v25, (%0)" :  : "r"(&O[t5 + 2][t6 + 2][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v26, (%0)" :  : "r"(&O[t5 + 2][t6 + 2][t7 + 2][v_origin]) : "memory");
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            asm volatile("vmv.v.v v3, v0" :  :  : "v3");
            asm volatile("vmv.v.v v4, v0" :  :  : "v4");
            asm volatile("vmv.v.v v5, v0" :  :  : "v5");
            asm volatile("vmv.v.v v6, v0" :  :  : "v6");
            asm volatile("vmv.v.v v7, v0" :  :  : "v7");
            asm volatile("vmv.v.v v8, v0" :  :  : "v8");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 0][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 0][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 0][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 0][t7 + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 1][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 1][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 1][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 1][t7 + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][(t6 + 1) + 2][t7 + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 2][(t6 + 1) + 2][t7 + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 1][(t6 + 2) + 2][t7 + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][(t6 + 2) + 2][t7 + 2][t10]) : "v8");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5 + 2][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5 + 2][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5 + 2][t6 + 2][t7][v_origin]) : "memory");
          }
        }
      }
      for(;t6 <= 31;t6++) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            asm volatile("vmv.v.v v3, v0" :  :  : "v3");
            asm volatile("vmv.v.v v4, v0" :  :  : "v4");
            asm volatile("vmv.v.v v5, v0" :  :  : "v5");
            asm volatile("vmv.v.v v6, v0" :  :  : "v6");
            asm volatile("vmv.v.v v7, v0" :  :  : "v7");
            asm volatile("vmv.v.v v8, v0" :  :  : "v8");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 0][(t7 + 2) + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 1][(t7 + 2) + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5 + 1][t6 + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5 + 2][t6 + 2][(t7 + 2) + 2][t10]) : "v8");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5 + 2][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 2][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5 + 2][t6][t7 + 2][v_origin]) : "memory");
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 0][t7 + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 1][t7 + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5 + 1][t6 + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5 + 2][t6 + 2][t7 + 2][t10]) : "v2");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5 + 2][t6][t7][v_origin]) : "memory");
          }
        }
      }
    }
    for(;t5 <= 31;t5++) {
      for(t6 = 0;t6 <= (31 - 2);t6 += 3) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            asm volatile("vmv.v.v v3, v0" :  :  : "v3");
            asm volatile("vmv.v.v v4, v0" :  :  : "v4");
            asm volatile("vmv.v.v v5, v0" :  :  : "v5");
            asm volatile("vmv.v.v v6, v0" :  :  : "v6");
            asm volatile("vmv.v.v v7, v0" :  :  : "v7");
            asm volatile("vmv.v.v v8, v0" :  :  : "v8");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 0][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 0][(t7 + 2) + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 1][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 1][(t7 + 2) + 2][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 0][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 0][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 0][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 0][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 1][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 1][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 1][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 1][t10]) : "v8");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v10", "memory");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v8");
              asm volatile("vfmacc.vf v0, %0, v10" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v10" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10 + 1]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v10" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10 + 1]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10 + 1]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v10" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10 + 1]) : "v8");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v9, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v9", "memory");
              asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v3");
              asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 1) + 2][t10]) : "v4");
              asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t5][(t6 + 1) + 2][(t7 + 2) + 2][t10]) : "v5");
              asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v6");
              asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 1) + 2][t10]) : "v7");
              asm volatile("vfmacc.vf v8, %0, v9" :  : "f"(I[t5][(t6 + 2) + 2][(t7 + 2) + 2][t10]) : "v8");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5][t6 + 2][t7][v_origin]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5][t6 + 2][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5][t6 + 2][t7 + 2][v_origin]) : "memory");
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 0][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 0][t7 + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 1][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 1][t7 + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][(t6 + 1) + 2][t7 + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][(t6 + 2) + 2][t7 + 2][t10]) : "v2");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6 + 2][t7][v_origin]) : "memory");
          }
        }
      }
      for(;t6 <= 31;t6++) {
        for(t7 = 8 * t3;t7 <= (((8 * t3) + 7) - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            asm volatile("vmv.v.v v1, v0" :  :  : "v1");
            asm volatile("vmv.v.v v2, v0" :  :  : "v2");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 0][(t7 + 2) + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 1][(t7 + 2) + 2][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 0][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 0][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 1][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 1][t10]) : "v2");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v4", "memory");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
              asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10 + 1]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10 + 1]) : "v2");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v3, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v3", "memory");
              asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 1) + 2][t10]) : "v1");
              asm volatile("vfmacc.vf v2, %0, v3" :  : "f"(I[t5][t6 + 2][(t7 + 2) + 2][t10]) : "v2");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
          }
        }
        for(;t7 <= ((8 * t3) + 7);t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=32) {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&bias[v_origin+0]) : "v0", "memory");
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[0][0][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 0][t7 + 0][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 0][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[0][1][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 0][t7 + 1][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 1][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[0][2][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 0][t7 + 2][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[0][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 0][t7 + 2][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[1][0][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 1][t7 + 0][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 0][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[1][1][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 1][t7 + 1][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 1][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[1][2][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 1][t7 + 2][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[1][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 1][t7 + 2][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[2][0][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 2][t7 + 0][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][0][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 0][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[2][1][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 2][t7 + 1][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][1][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 1][t10]) : "v0");
            }
            for(t10 = 0;t10 <= (2 - 1);t10 += 2) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&W[2][2][t10 + 1][v_origin]) : "v2", "memory");
              asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t5][t6 + 2][t7 + 2][t10 + 1]) : "v0");
            }
            for(;t10 <= 2;t10++) {
              asm volatile("vle32.v v1, (%0)" :  : "r"(&W[2][2][t10][v_origin]) : "v1", "memory");
              asm volatile("vfmacc.vf v0, %0, v1" :  : "f"(I[t5][t6 + 2][t7 + 2][t10]) : "v0");
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
          }
        }
      }
    }
  }
}
