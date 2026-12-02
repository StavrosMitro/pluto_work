#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][326];
extern float W[32][64][288];
extern float O[64][32][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
  for(t5 = 0;t5 <= 1;t5++) {
    for(t6 = 0;t6 <= 63;t6++) {
      for(t7 = 0;t7 <= 31;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 2);t9 += 3) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6");
            asm volatile("vmv.v.i v7, 0" :  :  : "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8");
            asm volatile("vmv.v.i v9, 0" :  :  : "v9");
            asm volatile("vmv.v.i v10, 0" :  :  : "v10");
            asm volatile("vmv.v.i v11, 0" :  :  : "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12");
            asm volatile("vmv.v.i v13, 0" :  :  : "v13");
            asm volatile("vmv.v.i v14, 0" :  :  : "v14");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v0, v16, v15" :  :  : "v0");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v17", "memory");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v1, v16, v15" :  :  : "v1");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 2)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v2, v16, v15" :  :  : "v2");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v0, v17, v15" :  :  : "v0");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v1, v17, v15" :  :  : "v1");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 2)) + v_origin]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v2, v17, v15" :  :  : "v2");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v16", "memory");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v16, v15" :  :  : "v3");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v17", "memory");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v4, v16, v15" :  :  : "v4");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 2)) + (v_origin + 64)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v5, v16, v15" :  :  : "v5");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v17, v15" :  :  : "v3");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v4, v17, v15" :  :  : "v4");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 2)) + (v_origin + 64)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v5, v17, v15" :  :  : "v5");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v16", "memory");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v16, v15" :  :  : "v6");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v17", "memory");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v7, v16, v15" :  :  : "v7");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 2)) + (v_origin + 128)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v8, v16, v15" :  :  : "v8");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v17, v15" :  :  : "v6");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v7, v17, v15" :  :  : "v7");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 2)) + (v_origin + 128)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v8, v17, v15" :  :  : "v8");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v16", "memory");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v15", "memory");
                asm volatile("vfmacc.vv v9, v16, v15" :  :  : "v9");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v17", "memory");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v10, v16, v15" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 2)) + (v_origin + 192)]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v11, v16, v15" :  :  : "v11");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v15", "memory");
                asm volatile("vfmacc.vv v9, v17, v15" :  :  : "v9");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v10, v17, v15" :  :  : "v10");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 2)) + (v_origin + 192)]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v11, v17, v15" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v12, v16, v15" :  :  : "v12");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v17", "memory");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v13, v16, v15" :  :  : "v13");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 2)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v14, v16, v15" :  :  : "v14");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v12, v17, v15" :  :  : "v12");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v13, v17, v15" :  :  : "v13");
                asm volatile("vfslide1down.vf v17, v17, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 2)) + v_origin]+vl-1)) : "v17");
                asm volatile("vfmacc.vv v14, v17, v15" :  :  : "v14");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v16, zero" :  :  : "v16");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v17, v0, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_0_0) :  : "v17");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v17, v3, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_0_1) :  : "v17");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v17, v6, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_0_2) :  : "v17");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v17, v9, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_0_3) :  : "v17");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v17, v12, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_0_4) :  : "v17");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v17, v1, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_1_0) :  : "v17");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v17, v4, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_1_1) :  : "v17");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v17, v7, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_1_2) :  : "v17");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v17, v10, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_1_3) :  : "v17");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v17, v13, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_1_4) :  : "v17");
            sum_1+=reduced_1_4;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v17, v2, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_2_0) :  : "v17");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v17, v5, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_2_1) :  : "v17");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v17, v8, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_2_2) :  : "v17");
            sum_2+=reduced_2_2;
            float reduced_2_3;
            asm volatile("vfredusum.vs v17, v11, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_2_3) :  : "v17");
            sum_2+=reduced_2_3;
            float reduced_2_4;
            asm volatile("vfredusum.vs v17, v14, v16\n\tvfmv.f.s %0, v17" : "=f"(reduced_2_4) :  : "v17");
            sum_2+=reduced_2_4;
            O[t6][t7][t8][t9 + 2]=(t5 == 0) ? sum_2 : O[t6][t7][t8][t9 + 2]+sum_2;
          }
        }
      }
    }
  }
}
