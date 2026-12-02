#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][326];
extern float W[32][64][288];
extern float O[64][32][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
  for(t5 = 0;t5 <= 1;t5++) {
    for(t6 = 0;t6 <= 63;t6++) {
      for(t7 = 0;t7 <= 31;t7++) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5", "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9", "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13", "v14", "v15");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=128;v_origin+=128) {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v20, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfslide1down.vf v20, v20, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v20", "v21", "v22", "v23");
                asm volatile("vfmacc.vv v4, v20, v16" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v24, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25", "v26", "v27");
                asm volatile("vfmacc.vv v12, v24, v16" :  :  : "v12", "v13", "v14", "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v20, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfslide1down.vf v20, v20, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v20", "v21", "v22", "v23");
                asm volatile("vfmacc.vv v4, v20, v16" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v24, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25", "v26", "v27");
                asm volatile("vfmacc.vv v12, v24, v16" :  :  : "v12", "v13", "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v20, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfslide1down.vf v20, v20, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v20", "v21", "v22", "v23");
                asm volatile("vfmacc.vv v4, v20, v16" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v24, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v20", "v21", "v22", "v23", "memory");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25", "v26", "v27");
                asm volatile("vfmacc.vv v12, v24, v16" :  :  : "v12", "v13", "v14", "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v20, v16" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v24", "v25", "v26", "v27", "memory");
                asm volatile("vfslide1down.vf v20, v20, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v20", "v21", "v22", "v23");
                asm volatile("vfmacc.vv v4, v20, v16" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vv v8, v24, v16" :  :  : "v8", "v9", "v10", "v11");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25", "v26", "v27");
                asm volatile("vfmacc.vv v12, v24, v16" :  :  : "v12", "v13", "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v20, zero" :  :  : "v20", "v21", "v22", "v23");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v24, v0, v20\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_0) :  : "v24", "v25", "v26", "v27");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v24, v4, v20\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_0) :  : "v24", "v25", "v26", "v27");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v24, v8, v20\n\tvfmv.f.s %0, v24" : "=f"(reduced_2_0) :  : "v24", "v25", "v26", "v27");
            sum_2+=reduced_2_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v24, v12, v20\n\tvfmv.f.s %0, v24" : "=f"(reduced_3_0) :  : "v24", "v25", "v26", "v27");
            sum_3+=reduced_3_0;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5", "v6", "v7");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=128;v_origin+=128) {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v12, zero" :  :  : "v12", "v13", "v14", "v15");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v16, v0, v12\n\tvfmv.f.s %0, v16" : "=f"(reduced_0_0) :  : "v16", "v17", "v18", "v19");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v16, v4, v12\n\tvfmv.f.s %0, v16" : "=f"(reduced_1_0) :  : "v16", "v17", "v18", "v19");
            sum_1+=reduced_1_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5", "v6", "v7");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=128;v_origin+=128) {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v12", "v13", "v14", "v15");
                asm volatile("vfmacc.vv v4, v12, v8" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v16, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16", "v17", "v18", "v19");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v16", "v17", "v18", "v19", "memory");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v12", "v13", "v14", "v15");
                asm volatile("vfmacc.vv v4, v12, v8" :  :  : "v4", "v5", "v6", "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v16, v8" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16", "v17", "v18", "v19");
                asm volatile("vfmacc.vv v4, v16, v8" :  :  : "v4", "v5", "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v12, zero" :  :  : "v12", "v13", "v14", "v15");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v16, v0, v12\n\tvfmv.f.s %0, v16" : "=f"(reduced_0_0) :  : "v16", "v17", "v18", "v19");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v16, v4, v12\n\tvfmv.f.s %0, v16" : "=f"(reduced_1_0) :  : "v16", "v17", "v18", "v19");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1", "v2", "v3");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=128;v_origin+=128) {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "v5", "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v8, v4" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "v5", "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v12, v4" :  :  : "v0", "v1", "v2", "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v8", "v9", "v10", "v11", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "v5", "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v8, v4" :  :  : "v0", "v1", "v2", "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "v13", "v14", "v15", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "v5", "v6", "v7", "memory");
                asm volatile("vfmacc.vv v0, v12, v4" :  :  : "v0", "v1", "v2", "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m4, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v8, zero" :  :  : "v8", "v9", "v10", "v11");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v12, v0, v8\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_0) :  : "v12", "v13", "v14", "v15");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
