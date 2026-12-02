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
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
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
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v21, v20" :  :  : "v0");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v1, v21, v20" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v22, v20" :  :  : "v2");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v3, v22, v20" :  :  : "v3");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v21, v20" :  :  : "v0");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v1, v21, v20" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v22, v20" :  :  : "v2");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v3, v22, v20" :  :  : "v3");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v21", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v20", "memory");
                asm volatile("vfmacc.vv v4, v21, v20" :  :  : "v4");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 64)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v5, v21, v20" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v22, v20" :  :  : "v6");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v21", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v7, v22, v20" :  :  : "v7");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v20", "memory");
                asm volatile("vfmacc.vv v4, v21, v20" :  :  : "v4");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 64)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v5, v21, v20" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v22, v20" :  :  : "v6");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v7, v22, v20" :  :  : "v7");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v21", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v20", "memory");
                asm volatile("vfmacc.vv v8, v21, v20" :  :  : "v8");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v9, v21, v20" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v22, v20" :  :  : "v10");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v21", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v11, v22, v20" :  :  : "v11");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v20", "memory");
                asm volatile("vfmacc.vv v8, v21, v20" :  :  : "v8");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v9, v21, v20" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v22, v20" :  :  : "v10");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v11, v22, v20" :  :  : "v11");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v21", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v20", "memory");
                asm volatile("vfmacc.vv v12, v21, v20" :  :  : "v12");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 192)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v13, v21, v20" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v22, v20" :  :  : "v14");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v21", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v15, v22, v20" :  :  : "v15");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v20", "memory");
                asm volatile("vfmacc.vv v12, v21, v20" :  :  : "v12");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 192)]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v13, v21, v20" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v22, v20" :  :  : "v14");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v15, v22, v20" :  :  : "v15");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v16, v21, v20" :  :  : "v16");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v17, v21, v20" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v22, v20" :  :  : "v18");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v19, v22, v20" :  :  : "v19");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v16, v21, v20" :  :  : "v16");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v22", "memory");
                asm volatile("vfslide1down.vf v21, v21, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v21");
                asm volatile("vfmacc.vv v17, v21, v20" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v22, v20" :  :  : "v18");
                asm volatile("vfslide1down.vf v22, v22, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v22");
                asm volatile("vfmacc.vv v19, v22, v20" :  :  : "v19");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v21, zero" :  :  : "v21");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v22, v0, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_0) :  : "v22");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v22, v4, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_1) :  : "v22");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v22, v8, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_2) :  : "v22");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v22, v12, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_3) :  : "v22");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v22, v16, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_0_4) :  : "v22");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v22, v1, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_1_0) :  : "v22");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v22, v5, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_1_1) :  : "v22");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v22, v9, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_1_2) :  : "v22");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v22, v13, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_1_3) :  : "v22");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v22, v17, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_1_4) :  : "v22");
            sum_1+=reduced_1_4;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v22, v2, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_2_0) :  : "v22");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v22, v6, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_2_1) :  : "v22");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v22, v10, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_2_2) :  : "v22");
            sum_2+=reduced_2_2;
            float reduced_2_3;
            asm volatile("vfredusum.vs v22, v14, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_2_3) :  : "v22");
            sum_2+=reduced_2_3;
            float reduced_2_4;
            asm volatile("vfredusum.vs v22, v18, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_2_4) :  : "v22");
            sum_2+=reduced_2_4;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v22, v3, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_3_0) :  : "v22");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v22, v7, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_3_1) :  : "v22");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v22, v11, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_3_2) :  : "v22");
            sum_3+=reduced_3_2;
            float reduced_3_3;
            asm volatile("vfredusum.vs v22, v15, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_3_3) :  : "v22");
            sum_3+=reduced_3_3;
            float reduced_3_4;
            asm volatile("vfredusum.vs v22, v19, v21\n\tvfmv.f.s %0, v22" : "=f"(reduced_3_4) :  : "v22");
            sum_3+=reduced_3_4;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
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
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v11, v10" :  :  : "v0");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v1, v12, v10" :  :  : "v1");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v11, v10" :  :  : "v0");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v1, v12, v10" :  :  : "v1");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v11, v10" :  :  : "v2");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 64)]) : "v12", "memory");
                asm volatile("vfmacc.vv v3, v12, v10" :  :  : "v3");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v11, v10" :  :  : "v2");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 64)]) : "v12", "memory");
                asm volatile("vfmacc.vv v3, v12, v10" :  :  : "v3");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v11, v10" :  :  : "v4");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v12", "memory");
                asm volatile("vfmacc.vv v5, v12, v10" :  :  : "v5");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v11, v10" :  :  : "v4");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v12", "memory");
                asm volatile("vfmacc.vv v5, v12, v10" :  :  : "v5");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v11, v10" :  :  : "v6");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + (v_origin + 192)]) : "v12", "memory");
                asm volatile("vfmacc.vv v7, v12, v10" :  :  : "v7");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v11, v10" :  :  : "v6");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + (v_origin + 192)]) : "v12", "memory");
                asm volatile("vfmacc.vv v7, v12, v10" :  :  : "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v11, v10" :  :  : "v8");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v9, v12, v10" :  :  : "v9");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v11, v10" :  :  : "v8");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * (t8 + 1)) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v9, v12, v10" :  :  : "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v11, zero" :  :  : "v11");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v12, v0, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_0) :  : "v12");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v12, v2, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_1) :  : "v12");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v12, v4, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_2) :  : "v12");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v12, v6, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_3) :  : "v12");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v12, v8, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_4) :  : "v12");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v12, v1, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_0) :  : "v12");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v12, v3, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_1) :  : "v12");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v12, v5, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_2) :  : "v12");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v12, v7, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_3) :  : "v12");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v12, v9, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_4) :  : "v12");
            sum_1+=reduced_1_4;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
          }
        }
        for(;t8 <= 2;t8++) {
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
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v11, v10" :  :  : "v0");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfslide1down.vf v11, v11, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v11");
                asm volatile("vfmacc.vv v1, v11, v10" :  :  : "v1");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v12, v10" :  :  : "v0");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v12");
                asm volatile("vfmacc.vv v1, v12, v10" :  :  : "v1");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v11, v10" :  :  : "v2");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v12", "memory");
                asm volatile("vfslide1down.vf v11, v11, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v11");
                asm volatile("vfmacc.vv v3, v11, v10" :  :  : "v3");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v10", "memory");
                asm volatile("vfmacc.vv v2, v12, v10" :  :  : "v2");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 64)]+vl-1)) : "v12");
                asm volatile("vfmacc.vv v3, v12, v10" :  :  : "v3");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v11, v10" :  :  : "v4");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v12", "memory");
                asm volatile("vfslide1down.vf v11, v11, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v11");
                asm volatile("vfmacc.vv v5, v11, v10" :  :  : "v5");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v10", "memory");
                asm volatile("vfmacc.vv v4, v12, v10" :  :  : "v4");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v12");
                asm volatile("vfmacc.vv v5, v12, v10" :  :  : "v5");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v11, v10" :  :  : "v6");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v12", "memory");
                asm volatile("vfslide1down.vf v11, v11, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v11");
                asm volatile("vfmacc.vv v7, v11, v10" :  :  : "v7");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v10", "memory");
                asm volatile("vfmacc.vv v6, v12, v10" :  :  : "v6");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + (v_origin + 192)]+vl-1)) : "v12");
                asm volatile("vfmacc.vv v7, v12, v10" :  :  : "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v11, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v11", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v11, v10" :  :  : "v8");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v12", "memory");
                asm volatile("vfslide1down.vf v11, v11, %0" :  : "f"(*(&I[t10][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v11");
                asm volatile("vfmacc.vv v9, v11, v10" :  :  : "v9");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v8, v12, v10" :  :  : "v8");
                asm volatile("vfslide1down.vf v12, v12, %0" :  : "f"(*(&I[t10 + 1][t7][((18 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v12");
                asm volatile("vfmacc.vv v9, v12, v10" :  :  : "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v11, zero" :  :  : "v11");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v12, v0, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_0) :  : "v12");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v12, v2, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_1) :  : "v12");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v12, v4, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_2) :  : "v12");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v12, v6, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_3) :  : "v12");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v12, v8, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_0_4) :  : "v12");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v12, v1, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_0) :  : "v12");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v12, v3, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_1) :  : "v12");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v12, v5, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_2) :  : "v12");
            sum_1+=reduced_1_2;
            float reduced_1_3;
            asm volatile("vfredusum.vs v12, v7, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_3) :  : "v12");
            sum_1+=reduced_1_3;
            float reduced_1_4;
            asm volatile("vfredusum.vs v12, v9, v11\n\tvfmv.f.s %0, v12" : "=f"(reduced_1_4) :  : "v12");
            sum_1+=reduced_1_4;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=0;
              {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v0, v6, v5" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v0, v7, v5" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v6", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v6, v5" :  :  : "v1");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v7, v5" :  :  : "v1");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v6", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v6, v5" :  :  : "v2");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v7, v5" :  :  : "v2");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v6", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v5", "memory");
                asm volatile("vfmacc.vv v3, v6, v5" :  :  : "v3");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 192)]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v5", "memory");
                asm volatile("vfmacc.vv v3, v7, v5" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v4, v6, v5" :  :  : "v4");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v4, v7, v5" :  :  : "v4");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v6, zero" :  :  : "v6");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v7, v0, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_0) :  : "v7");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v7, v1, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_1) :  : "v7");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v7, v2, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_2) :  : "v7");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v7, v3, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_3) :  : "v7");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v7, v4, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_4) :  : "v7");
            sum_0+=reduced_0_4;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
