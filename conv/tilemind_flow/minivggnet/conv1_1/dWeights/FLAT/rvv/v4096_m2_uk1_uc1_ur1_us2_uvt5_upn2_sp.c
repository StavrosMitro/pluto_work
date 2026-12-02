#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" :  :  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13");
            asm volatile("vmv.v.i v14, 0" :  :  : "v14", "v15");
            asm volatile("vmv.v.i v16, 0" :  :  : "v16", "v17");
            asm volatile("vmv.v.i v18, 0" :  :  : "v18", "v19");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v22", "v23", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v0, v22, v20" :  :  : "v0", "v1");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v22", "v23");
                asm volatile("vfmacc.vv v2, v22, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v0, v24, v20" :  :  : "v0", "v1");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25");
                asm volatile("vfmacc.vv v2, v24, v20" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v4, v22, v20" :  :  : "v4", "v5");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v24", "v25", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v22", "v23");
                asm volatile("vfmacc.vv v6, v22, v20" :  :  : "v6", "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v4, v24, v20" :  :  : "v4", "v5");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v24", "v25");
                asm volatile("vfmacc.vv v6, v24, v20" :  :  : "v6", "v7");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 512]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v22, v20" :  :  : "v8", "v9");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v24", "v25", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 512)]+vl-1)) : "v22", "v23");
                asm volatile("vfmacc.vv v10, v22, v20" :  :  : "v10", "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 512]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v8, v24, v20" :  :  : "v8", "v9");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + (v_origin + 512)]+vl-1)) : "v24", "v25");
                asm volatile("vfmacc.vv v10, v24, v20" :  :  : "v10", "v11");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 768]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v12, v22, v20" :  :  : "v12", "v13");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v24", "v25", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 768)]+vl-1)) : "v22", "v23");
                asm volatile("vfmacc.vv v14, v22, v20" :  :  : "v14", "v15");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 768]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v12, v24, v20" :  :  : "v12", "v13");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + (v_origin + 768)]+vl-1)) : "v24", "v25");
                asm volatile("vfmacc.vv v14, v24, v20" :  :  : "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v22", "v23", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v16, v22, v20" :  :  : "v16", "v17");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v24", "v25", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v22", "v23");
                asm volatile("vfmacc.vv v18, v22, v20" :  :  : "v18", "v19");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "v21", "memory");
                asm volatile("vfmacc.vv v16, v24, v20" :  :  : "v16", "v17");
                asm volatile("vfslide1down.vf v24, v24, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v24", "v25");
                asm volatile("vfmacc.vv v18, v24, v20" :  :  : "v18", "v19");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
            asm volatile("vmv.s.x v22, zero" :  :  : "v22", "v23");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v24, v0, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_0) :  : "v24", "v25");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v24, v4, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_1) :  : "v24", "v25");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v24, v8, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_2) :  : "v24", "v25");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v24, v12, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_3) :  : "v24", "v25");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v24, v16, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_0_4) :  : "v24", "v25");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v24, v2, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_0) :  : "v24", "v25");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v24, v6, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_1) :  : "v24", "v25");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v24, v10, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_2) :  : "v24", "v25");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v24, v14, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_3) :  : "v24", "v25");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v24, v18, v22\n\tvfmv.f.s %0, v24" : "=f"(reduced_1_4) :  : "v24", "v25");
            sum_1+=reduced_1_4;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v12", "v13", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v12, v10" :  :  : "v0", "v1");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v14", "v15", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v0, v14, v10" :  :  : "v0", "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v12", "v13", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v2, v12, v10" :  :  : "v2", "v3");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v14", "v15", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v2, v14, v10" :  :  : "v2", "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v12", "v13", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 512]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v4, v12, v10" :  :  : "v4", "v5");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v14", "v15", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 512]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v4, v14, v10" :  :  : "v4", "v5");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v12", "v13", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 768]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v6, v12, v10" :  :  : "v6", "v7");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v14", "v15", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 768]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v6, v14, v10" :  :  : "v6", "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v12", "v13", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v8, v12, v10" :  :  : "v8", "v9");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v14", "v15", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "v11", "memory");
                asm volatile("vfmacc.vv v8, v14, v10" :  :  : "v8", "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
            asm volatile("vmv.s.x v12, zero" :  :  : "v12", "v13");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v14, v0, v12\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_0) :  : "v14", "v15");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v14, v2, v12\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_1) :  : "v14", "v15");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v14, v4, v12\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_2) :  : "v14", "v15");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v14, v6, v12\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_3) :  : "v14", "v15");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v14, v8, v12\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_4) :  : "v14", "v15");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
