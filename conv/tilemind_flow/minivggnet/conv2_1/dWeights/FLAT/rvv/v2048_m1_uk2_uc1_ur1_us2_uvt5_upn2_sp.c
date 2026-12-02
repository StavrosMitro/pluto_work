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
    for(t6 = 0;t6 <= (63 - 1);t6 += 2) {
      for(t7 = 0;t7 <= 31;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            asm volatile("vmv.v.i v15, 0" :  :  : "v15");
            asm volatile("vmv.v.i v16, 0" :  :  : "v16");
            asm volatile("vmv.v.i v17, 0" :  :  : "v17");
            asm volatile("vmv.v.i v18, 0" :  :  : "v18");
            asm volatile("vmv.v.i v19, 0" :  :  : "v19");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v22, v20" :  :  : "v0");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v23", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v2, v22, v21" :  :  : "v2");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v1, v22, v20" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v22, v21" :  :  : "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v23, v20" :  :  : "v0");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v2, v23, v21" :  :  : "v2");
                asm volatile("vfslide1down.vf v23, v23, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v23");
                asm volatile("vfmacc.vv v1, v23, v20" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v23, v21" :  :  : "v3");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v22", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v20", "memory");
                asm volatile("vfmacc.vv v4, v22, v20" :  :  : "v4");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v23", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 64]) : "v21", "memory");
                asm volatile("vfmacc.vv v6, v22, v21" :  :  : "v6");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v5, v22, v20" :  :  : "v5");
                asm volatile("vfmacc.vv v7, v22, v21" :  :  : "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v20", "memory");
                asm volatile("vfmacc.vv v4, v23, v20" :  :  : "v4");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 64]) : "v21", "memory");
                asm volatile("vfmacc.vv v6, v23, v21" :  :  : "v6");
                asm volatile("vfslide1down.vf v23, v23, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v23");
                asm volatile("vfmacc.vv v5, v23, v20" :  :  : "v5");
                asm volatile("vfmacc.vv v7, v23, v21" :  :  : "v7");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v22", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v20", "memory");
                asm volatile("vfmacc.vv v8, v22, v20" :  :  : "v8");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v23", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v21", "memory");
                asm volatile("vfmacc.vv v10, v22, v21" :  :  : "v10");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v9, v22, v20" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v22, v21" :  :  : "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v20", "memory");
                asm volatile("vfmacc.vv v8, v23, v20" :  :  : "v8");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v21", "memory");
                asm volatile("vfmacc.vv v10, v23, v21" :  :  : "v10");
                asm volatile("vfslide1down.vf v23, v23, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v23");
                asm volatile("vfmacc.vv v9, v23, v20" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v23, v21" :  :  : "v11");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v22", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v20", "memory");
                asm volatile("vfmacc.vv v12, v22, v20" :  :  : "v12");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v23", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 192]) : "v21", "memory");
                asm volatile("vfmacc.vv v14, v22, v21" :  :  : "v14");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v13, v22, v20" :  :  : "v13");
                asm volatile("vfmacc.vv v15, v22, v21" :  :  : "v15");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v20", "memory");
                asm volatile("vfmacc.vv v12, v23, v20" :  :  : "v12");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 192]) : "v21", "memory");
                asm volatile("vfmacc.vv v14, v23, v21" :  :  : "v14");
                asm volatile("vfslide1down.vf v23, v23, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v23");
                asm volatile("vfmacc.vv v13, v23, v20" :  :  : "v13");
                asm volatile("vfmacc.vv v15, v23, v21" :  :  : "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v16, v22, v20" :  :  : "v16");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v23", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v18, v22, v21" :  :  : "v18");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v17, v22, v20" :  :  : "v17");
                asm volatile("vfmacc.vv v19, v22, v21" :  :  : "v19");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v16, v23, v20" :  :  : "v16");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v18, v23, v21" :  :  : "v18");
                asm volatile("vfslide1down.vf v23, v23, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v23");
                asm volatile("vfmacc.vv v17, v23, v20" :  :  : "v17");
                asm volatile("vfmacc.vv v19, v23, v21" :  :  : "v19");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v22, zero" :  :  : "v22");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v23, v0, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_0_0) :  : "v23");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v23, v4, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_0_1) :  : "v23");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v23, v8, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_0_2) :  : "v23");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v23, v12, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_0_3) :  : "v23");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v23, v16, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_0_4) :  : "v23");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v23, v1, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_1_0) :  : "v23");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v23, v5, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_1_1) :  : "v23");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v23, v9, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_1_2) :  : "v23");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v23, v13, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_1_3) :  : "v23");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v23, v17, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_1_4) :  : "v23");
            sum_1+=reduced_1_4;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v23, v2, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_2_0) :  : "v23");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v23, v6, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_2_1) :  : "v23");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v23, v10, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_2_2) :  : "v23");
            sum_2+=reduced_2_2;
            float reduced_2_3;
            asm volatile("vfredusum.vs v23, v14, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_2_3) :  : "v23");
            sum_2+=reduced_2_3;
            float reduced_2_4;
            asm volatile("vfredusum.vs v23, v18, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_2_4) :  : "v23");
            sum_2+=reduced_2_4;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 1][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v23, v3, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_3_0) :  : "v23");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v23, v7, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_3_1) :  : "v23");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v23, v11, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_3_2) :  : "v23");
            sum_3+=reduced_3_2;
            float reduced_3_3;
            asm volatile("vfredusum.vs v23, v15, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_3_3) :  : "v23");
            sum_3+=reduced_3_3;
            float reduced_3_4;
            asm volatile("vfredusum.vs v23, v19, v22\n\tvfmv.f.s %0, v23" : "=f"(reduced_3_4) :  : "v23");
            sum_3+=reduced_3_4;
            O[t6 + 1][t7][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6 + 1][t7][t8][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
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
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v12, v10" :  :  : "v0");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v13", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v12, v11" :  :  : "v1");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v13, v10" :  :  : "v0");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v13, v11" :  :  : "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v12", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v12, v10" :  :  : "v2");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v13", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 64]) : "v11", "memory");
                asm volatile("vfmacc.vv v3, v12, v11" :  :  : "v3");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v13, v10" :  :  : "v2");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 64]) : "v11", "memory");
                asm volatile("vfmacc.vv v3, v13, v11" :  :  : "v3");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v12", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v12, v10" :  :  : "v4");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v13", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v11", "memory");
                asm volatile("vfmacc.vv v5, v12, v11" :  :  : "v5");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v13, v10" :  :  : "v4");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v11", "memory");
                asm volatile("vfmacc.vv v5, v13, v11" :  :  : "v5");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v12", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v12, v10" :  :  : "v6");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v13", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 192]) : "v11", "memory");
                asm volatile("vfmacc.vv v7, v12, v11" :  :  : "v7");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v13, v10" :  :  : "v6");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 192]) : "v11", "memory");
                asm volatile("vfmacc.vv v7, v13, v11" :  :  : "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v12, v10" :  :  : "v8");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v13", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v9, v12, v11" :  :  : "v9");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v13, v10" :  :  : "v8");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v9, v13, v11" :  :  : "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v12, zero" :  :  : "v12");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v13, v0, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_0_0) :  : "v13");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v13, v2, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_0_1) :  : "v13");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v13, v4, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_0_2) :  : "v13");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v13, v6, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_0_3) :  : "v13");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v13, v8, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_0_4) :  : "v13");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v13, v1, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_1_0) :  : "v13");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v13, v3, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_1_1) :  : "v13");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v13, v5, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_1_2) :  : "v13");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v13, v7, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_1_3) :  : "v13");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v13, v9, v12\n\tvfmv.f.s %0, v13" : "=f"(reduced_1_4) :  : "v13");
            sum_1+=reduced_1_4;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
          }
        }
      }
    }
  }
}
