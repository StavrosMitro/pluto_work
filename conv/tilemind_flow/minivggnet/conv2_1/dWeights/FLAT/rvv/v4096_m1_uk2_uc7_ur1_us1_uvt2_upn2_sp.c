#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][326];
extern float W[32][64][288];
extern float O[64][32][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
  for(t5 = 0;t5 <= 1;t5++) {
    for(t6 = 0;t6 <= (63 - 1);t6 += 2) {
      for(t7 = 0;t7 <= (31 - 6);t7 += 7) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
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
            asm volatile("vmv.v.i v20, 0" :  :  : "v20");
            asm volatile("vmv.v.i v21, 0" :  :  : "v21");
            asm volatile("vmv.v.i v22, 0" :  :  : "v22");
            asm volatile("vmv.v.i v23, 0" :  :  : "v23");
            asm volatile("vmv.v.i v24, 0" :  :  : "v24");
            asm volatile("vmv.v.i v25, 0" :  :  : "v25");
            asm volatile("vmv.v.i v26, 0" :  :  : "v26");
            asm volatile("vmv.v.i v27, 0" :  :  : "v27");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=256) {
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v0, v30, v28" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v30, v29" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v31, v28" :  :  : "v2");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v3, v31, v29" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v30, v28" :  :  : "v4");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v5, v30, v29" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v31, v28" :  :  : "v6");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v7, v31, v29" :  :  : "v7");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v28" :  :  : "v10");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v11, v31, v29" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v30, v28" :  :  : "v12");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v13, v30, v29" :  :  : "v13");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v0, v31, v28" :  :  : "v0");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v31, v29" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v30, v28" :  :  : "v2");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v3, v30, v29" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v31, v28" :  :  : "v4");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v5, v31, v29" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v30, v28" :  :  : "v6");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v7, v30, v29" :  :  : "v7");
                asm volatile("vfmacc.vv v8, v31, v28" :  :  : "v8");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v9, v31, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v30, v28" :  :  : "v10");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v11, v30, v29" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v28" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v29" :  :  : "v13");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v30, v28" :  :  : "v14");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v29", "memory");
                asm volatile("vfmacc.vv v15, v30, v29" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v31, v28" :  :  : "v16");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vfmacc.vv v17, v31, v29" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v30, v28" :  :  : "v18");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v19, v30, v29" :  :  : "v19");
                asm volatile("vfmacc.vv v20, v31, v28" :  :  : "v20");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vfmacc.vv v21, v31, v29" :  :  : "v21");
                asm volatile("vfmacc.vv v22, v30, v28" :  :  : "v22");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v23, v30, v29" :  :  : "v23");
                asm volatile("vfmacc.vv v24, v31, v28" :  :  : "v24");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vfmacc.vv v25, v31, v29" :  :  : "v25");
                asm volatile("vfmacc.vv v26, v30, v28" :  :  : "v26");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v27, v30, v29" :  :  : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v31, v28" :  :  : "v14");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v29", "memory");
                asm volatile("vfmacc.vv v15, v31, v29" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v30, v28" :  :  : "v16");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v17, v30, v29" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v31, v28" :  :  : "v18");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vfmacc.vv v19, v31, v29" :  :  : "v19");
                asm volatile("vfmacc.vv v20, v30, v28" :  :  : "v20");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v21, v30, v29" :  :  : "v21");
                asm volatile("vfmacc.vv v22, v31, v28" :  :  : "v22");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + (v_origin + 128)]) : "v30", "memory");
                asm volatile("vfmacc.vv v23, v31, v29" :  :  : "v23");
                asm volatile("vfmacc.vv v24, v30, v28" :  :  : "v24");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + (v_origin + 128)]) : "v31", "memory");
                asm volatile("vfmacc.vv v25, v30, v29" :  :  : "v25");
                asm volatile("vfmacc.vv v26, v31, v28" :  :  : "v26");
                asm volatile("vfmacc.vv v27, v31, v29" :  :  : "v27");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v0, v30, v28" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v30, v29" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v31, v28" :  :  : "v2");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v3, v31, v29" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v30, v28" :  :  : "v4");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v5, v30, v29" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v31, v28" :  :  : "v6");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v7, v31, v29" :  :  : "v7");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v28" :  :  : "v10");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v11, v31, v29" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v30, v28" :  :  : "v12");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v13, v30, v29" :  :  : "v13");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v0, v31, v28" :  :  : "v0");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v31, v29" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v30, v28" :  :  : "v2");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v3, v30, v29" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v31, v28" :  :  : "v4");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v5, v31, v29" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v30, v28" :  :  : "v6");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v7, v30, v29" :  :  : "v7");
                asm volatile("vfmacc.vv v8, v31, v28" :  :  : "v8");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v9, v31, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v30, v28" :  :  : "v10");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vfmacc.vv v11, v30, v29" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v28" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v29" :  :  : "v13");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v30, zero" :  :  : "v30");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v31, v0, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_0_0) :  : "v31");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v31, v14, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_0_1) :  : "v31");
            sum_0+=reduced_0_1;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v31, v1, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_1_0) :  : "v31");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v31, v15, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_1_1) :  : "v31");
            sum_1+=reduced_1_1;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v31, v2, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_2_0) :  : "v31");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v31, v16, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_2_1) :  : "v31");
            sum_2+=reduced_2_1;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v31, v3, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_3_0) :  : "v31");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v31, v17, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_3_1) :  : "v31");
            sum_3+=reduced_3_1;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_3 : O[t6 + 1][t7 + 1][t8][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v31, v4, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_4_0) :  : "v31");
            sum_4+=reduced_4_0;
            float reduced_4_1;
            asm volatile("vfredusum.vs v31, v18, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_4_1) :  : "v31");
            sum_4+=reduced_4_1;
            O[t6][t7 + 2][t8][t9]=(t5 == 0) ? sum_4 : O[t6][t7 + 2][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v31, v5, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_5_0) :  : "v31");
            sum_5+=reduced_5_0;
            float reduced_5_1;
            asm volatile("vfredusum.vs v31, v19, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_5_1) :  : "v31");
            sum_5+=reduced_5_1;
            O[t6 + 1][t7 + 2][t8][t9]=(t5 == 0) ? sum_5 : O[t6 + 1][t7 + 2][t8][t9]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v31, v6, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_6_0) :  : "v31");
            sum_6+=reduced_6_0;
            float reduced_6_1;
            asm volatile("vfredusum.vs v31, v20, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_6_1) :  : "v31");
            sum_6+=reduced_6_1;
            O[t6][t7 + 3][t8][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 3][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v31, v7, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_7_0) :  : "v31");
            sum_7+=reduced_7_0;
            float reduced_7_1;
            asm volatile("vfredusum.vs v31, v21, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_7_1) :  : "v31");
            sum_7+=reduced_7_1;
            O[t6 + 1][t7 + 3][t8][t9]=(t5 == 0) ? sum_7 : O[t6 + 1][t7 + 3][t8][t9]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v31, v8, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_8_0) :  : "v31");
            sum_8+=reduced_8_0;
            float reduced_8_1;
            asm volatile("vfredusum.vs v31, v22, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_8_1) :  : "v31");
            sum_8+=reduced_8_1;
            O[t6][t7 + 4][t8][t9]=(t5 == 0) ? sum_8 : O[t6][t7 + 4][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v31, v9, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_9_0) :  : "v31");
            sum_9+=reduced_9_0;
            float reduced_9_1;
            asm volatile("vfredusum.vs v31, v23, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_9_1) :  : "v31");
            sum_9+=reduced_9_1;
            O[t6 + 1][t7 + 4][t8][t9]=(t5 == 0) ? sum_9 : O[t6 + 1][t7 + 4][t8][t9]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v31, v10, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_10_0) :  : "v31");
            sum_10+=reduced_10_0;
            float reduced_10_1;
            asm volatile("vfredusum.vs v31, v24, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_10_1) :  : "v31");
            sum_10+=reduced_10_1;
            O[t6][t7 + 5][t8][t9]=(t5 == 0) ? sum_10 : O[t6][t7 + 5][t8][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v31, v11, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_11_0) :  : "v31");
            sum_11+=reduced_11_0;
            float reduced_11_1;
            asm volatile("vfredusum.vs v31, v25, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_11_1) :  : "v31");
            sum_11+=reduced_11_1;
            O[t6 + 1][t7 + 5][t8][t9]=(t5 == 0) ? sum_11 : O[t6 + 1][t7 + 5][t8][t9]+sum_11;
            float sum_12=0.0f;
            float reduced_12_0;
            asm volatile("vfredusum.vs v31, v12, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_12_0) :  : "v31");
            sum_12+=reduced_12_0;
            float reduced_12_1;
            asm volatile("vfredusum.vs v31, v26, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_12_1) :  : "v31");
            sum_12+=reduced_12_1;
            O[t6][t7 + 6][t8][t9]=(t5 == 0) ? sum_12 : O[t6][t7 + 6][t8][t9]+sum_12;
            float sum_13=0.0f;
            float reduced_13_0;
            asm volatile("vfredusum.vs v31, v13, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_13_0) :  : "v31");
            sum_13+=reduced_13_0;
            float reduced_13_1;
            asm volatile("vfredusum.vs v31, v27, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_13_1) :  : "v31");
            sum_13+=reduced_13_1;
            O[t6 + 1][t7 + 6][t8][t9]=(t5 == 0) ? sum_13 : O[t6 + 1][t7 + 6][t8][t9]+sum_13;
          }
        }
      }
      for(;t7 <= 31;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=256) {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v6, v4" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v6, v5" :  :  : "v1");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v7, v4" :  :  : "v0");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v7, v5" :  :  : "v1");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v6", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v4", "memory");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin + 128]) : "v5", "memory");
                asm volatile("vfmacc.vv v3, v6, v5" :  :  : "v3");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v4", "memory");
                asm volatile("vfmacc.vv v2, v7, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin + 128]) : "v5", "memory");
                asm volatile("vfmacc.vv v3, v7, v5" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v6, v4" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v6, v5" :  :  : "v1");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v7, v4" :  :  : "v0");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v1, v7, v5" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v6, zero" :  :  : "v6");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v7, v0, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_0) :  : "v7");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v7, v2, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_1) :  : "v7");
            sum_0+=reduced_0_1;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v7, v1, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_1_0) :  : "v7");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v7, v3, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_1_1) :  : "v7");
            sum_1+=reduced_1_1;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
          }
        }
      }
    }
  }
}
