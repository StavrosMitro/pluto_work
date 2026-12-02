#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= (31 - 2);t6 += 3) {
      for(t7 = 0;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" :  :  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13");
            asm volatile("vmv.v.i v14, 0" :  :  : "v14", "v15");
            asm volatile("vmv.v.i v16, 0" :  :  : "v16", "v17");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v2, v24, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v22" :  :  : "v4", "v5");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v26, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v2, v26, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v26, v22" :  :  : "v4", "v5");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v24, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v24, v20" :  :  : "v8", "v9");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin + 128]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v10, v24, v22" :  :  : "v10", "v11");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v26, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v26, v20" :  :  : "v8", "v9");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin + 128]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v10, v26, v22" :  :  : "v10", "v11");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v24, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 256]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v14, v24, v20" :  :  : "v14", "v15");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin + 256]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v16, v24, v22" :  :  : "v16", "v17");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v26, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 256]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v14, v26, v20" :  :  : "v14", "v15");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin + 256]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v16, v26, v22" :  :  : "v16", "v17");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v24, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v2, v24, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v24, v22" :  :  : "v4", "v5");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v26, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v2, v26, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v4, v26, v22" :  :  : "v4", "v5");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v24, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v24, v20" :  :  : "v8", "v9");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin + 128]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v10, v24, v22" :  :  : "v10", "v11");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v26, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v26, v20" :  :  : "v8", "v9");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin + 128]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v10, v26, v22" :  :  : "v10", "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v24, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v26", "v27", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v14, v24, v20" :  :  : "v14", "v15");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v16, v24, v22" :  :  : "v16", "v17");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v26, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v14, v26, v20" :  :  : "v14", "v15");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v22", "v23", "memory");
                asm volatile("vfmacc.vv v16, v26, v22" :  :  : "v16", "v17");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v24, zero" :  :  : "v24", "v25");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v26, v0, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_0) :  : "v26", "v27");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v26, v6, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_1) :  : "v26", "v27");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v26, v12, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_2) :  : "v26", "v27");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v26, v2, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_0) :  : "v26", "v27");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v26, v8, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_1) :  : "v26", "v27");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v26, v14, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_2) :  : "v26", "v27");
            sum_1+=reduced_1_2;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v26, v4, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_0) :  : "v26", "v27");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v26, v10, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_1) :  : "v26", "v27");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v26, v16, v24\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_2) :  : "v26", "v27");
            sum_2+=reduced_2_2;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 2][t7][t8][t9]+sum_2;
          }
        }
      }
    }
    for(;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v8, v6" :  :  : "v0", "v1");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v10, v6" :  :  : "v0", "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v2, v8, v6" :  :  : "v2", "v3");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v2, v10, v6" :  :  : "v2", "v3");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v4, v8, v6" :  :  : "v4", "v5");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v4, v10, v6" :  :  : "v4", "v5");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v8, v6" :  :  : "v0", "v1");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v10, v6" :  :  : "v0", "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v2, v8, v6" :  :  : "v2", "v3");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v2, v10, v6" :  :  : "v2", "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v4, v8, v6" :  :  : "v4", "v5");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v10", "v11", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "v7", "memory");
                asm volatile("vfmacc.vv v4, v10, v6" :  :  : "v4", "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v8, zero" :  :  : "v8", "v9");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v10, v0, v8\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_0) :  : "v10", "v11");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v10, v2, v8\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_1) :  : "v10", "v11");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v10, v4, v8\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_2) :  : "v10", "v11");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
