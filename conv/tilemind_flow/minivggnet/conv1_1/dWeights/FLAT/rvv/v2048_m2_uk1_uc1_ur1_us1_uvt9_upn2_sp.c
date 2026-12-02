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
    for(t6 = 0;t6 <= 31;t6++) {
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
              v_origin=0;
              {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v20, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v0, v22, v18" :  :  : "v0", "v1");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v2, v20, v18" :  :  : "v2", "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v2, v22, v18" :  :  : "v2", "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v20, v18" :  :  : "v4", "v5");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v4, v22, v18" :  :  : "v4", "v5");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 384]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v20, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 384]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v6, v22, v18" :  :  : "v6", "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 512]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v8, v20, v18" :  :  : "v8", "v9");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 512]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v8, v22, v18" :  :  : "v8", "v9");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 640]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v10, v20, v18" :  :  : "v10", "v11");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 640]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v10, v22, v18" :  :  : "v10", "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 768]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v20, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 768]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v12, v22, v18" :  :  : "v12", "v13");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 896)]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin + 896]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v14, v20, v18" :  :  : "v14", "v15");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 896)]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 896]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v14, v22, v18" :  :  : "v14", "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v20", "v21", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v16, v20, v18" :  :  : "v16", "v17");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v22", "v23", "memory");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v18", "v19", "memory");
                asm volatile("vfmacc.vv v16, v22, v18" :  :  : "v16", "v17");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v20, zero" :  :  : "v20", "v21");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v22, v0, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_0) :  : "v22", "v23");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v22, v2, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_1) :  : "v22", "v23");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v22, v4, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_2) :  : "v22", "v23");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v22, v6, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_3) :  : "v22", "v23");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v22, v8, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_4) :  : "v22", "v23");
            sum_0+=reduced_0_4;
            float reduced_0_5;
            asm volatile("vfredusum.vs v22, v10, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_5) :  : "v22", "v23");
            sum_0+=reduced_0_5;
            float reduced_0_6;
            asm volatile("vfredusum.vs v22, v12, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_6) :  : "v22", "v23");
            sum_0+=reduced_0_6;
            float reduced_0_7;
            asm volatile("vfredusum.vs v22, v14, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_7) :  : "v22", "v23");
            sum_0+=reduced_0_7;
            float reduced_0_8;
            asm volatile("vfredusum.vs v22, v16, v20\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_8) :  : "v22", "v23");
            sum_0+=reduced_0_8;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
