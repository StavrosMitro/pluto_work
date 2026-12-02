#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= (31 - 1);t6 += 2) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5", "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9", "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13", "v14", "v15");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=768;v_origin+=256) {
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v28", "v29", "v30", "v31", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v20" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v28, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfmacc.vv v12, v28, v20" :  :  : "v12", "v13", "v14", "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v28", "v29", "v30", "v31", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v20" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v28, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vfmacc.vv v12, v28, v20" :  :  : "v12", "v13", "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v28", "v29", "v30", "v31", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v20" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v28, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfmacc.vv v12, v28, v20" :  :  : "v12", "v13", "v14", "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v28", "v29", "v30", "v31", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v20" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v28, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vfmacc.vv v12, v28, v20" :  :  : "v12", "v13", "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
            asm volatile("vmv.s.x v24, zero" :  :  : "v24", "v25", "v26", "v27");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v28, v0, v24\n\tvfmv.f.s %0, v28" : "=f"(reduced_0_0) :  : "v28", "v29", "v30", "v31");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v28, v4, v24\n\tvfmv.f.s %0, v28" : "=f"(reduced_1_0) :  : "v28", "v29", "v30", "v31");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v28, v8, v24\n\tvfmv.f.s %0, v28" : "=f"(reduced_2_0) :  : "v28", "v29", "v30", "v31");
            sum_2+=reduced_2_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v28, v12, v24\n\tvfmv.f.s %0, v28" : "=f"(reduced_3_0) :  : "v28", "v29", "v30", "v31");
            sum_3+=reduced_3_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_3 : O[t6 + 1][t7 + 1][t8][t9]+sum_3;
          }
        }
      }
      for(;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5", "v6", "v7");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=768;v_origin+=256) {
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v16, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vfmacc.vv v4, v16, v12" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v20, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vfmacc.vv v4, v20, v12" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v16, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vfmacc.vv v4, v16, v12" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v20, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vfmacc.vv v4, v20, v12" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
            asm volatile("vmv.s.x v16, zero" :  :  : "v16", "v17", "v18", "v19");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v20, v0, v16\n\tvfmv.f.s %0, v20" : "=f"(reduced_0_0) :  : "v20", "v21", "v22", "v23");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v20, v4, v16\n\tvfmv.f.s %0, v20" : "=f"(reduced_1_0) :  : "v20", "v21", "v22", "v23");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
          }
        }
      }
    }
  }
}
