#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
  asm volatile("vmv.s.x v0, zero" :  :  : "v0");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v1, v26, v25" :  :  : "v1");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v2, v27, v25" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v28, v25" :  :  : "v3");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v4, v26, v25" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v6, v26, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v8, v26, v25" :  :  : "v8");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v25", "memory");
                asm volatile("vfmacc.vv v9, v26, v25" :  :  : "v9");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v10, v27, v25" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v28, v25" :  :  : "v11");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v27", "memory");
                asm volatile("vfmacc.vv v12, v26, v25" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v27, v25" :  :  : "v13");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v26, v25" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v28, v25" :  :  : "v15");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v16, v26, v25" :  :  : "v16");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v25", "memory");
                asm volatile("vfmacc.vv v17, v26, v25" :  :  : "v17");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v28", "memory");
                asm volatile("vfmacc.vv v18, v27, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)]) : "v27", "memory");
                asm volatile("vfmacc.vv v20, v26, v25" :  :  : "v20");
                asm volatile("vfmacc.vv v21, v27, v25" :  :  : "v21");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v28", "memory");
                asm volatile("vfmacc.vv v22, v26, v25" :  :  : "v22");
                asm volatile("vfmacc.vv v23, v28, v25" :  :  : "v23");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v24, v26, v25" :  :  : "v24");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v1, v26, v25" :  :  : "v1");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v2, v27, v25" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v28, v25" :  :  : "v3");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v4, v26, v25" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v6, v26, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v8, v26, v25" :  :  : "v8");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v25", "memory");
                asm volatile("vfmacc.vv v9, v26, v25" :  :  : "v9");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v10, v27, v25" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v28, v25" :  :  : "v11");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v27", "memory");
                asm volatile("vfmacc.vv v12, v26, v25" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v27, v25" :  :  : "v13");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v26, v25" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v28, v25" :  :  : "v15");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v16, v26, v25" :  :  : "v16");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v26, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v26", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v17, v26, v25" :  :  : "v17");
                asm volatile("vfslide1down.vf v27, v26, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v18, v27, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v20, v26, v25" :  :  : "v20");
                asm volatile("vfmacc.vv v21, v27, v25" :  :  : "v21");
                asm volatile("vfslide1down.vf v26, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v22, v26, v25" :  :  : "v22");
                asm volatile("vfmacc.vv v23, v28, v25" :  :  : "v23");
                asm volatile("vfslide1down.vf v26, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v26");
                asm volatile("vfmacc.vv v24, v26, v25" :  :  : "v24");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v26, v1, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_0) :  : "v26");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v26, v9, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_1) :  : "v26");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v26, v17, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_0_2) :  : "v26");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v26, v2, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_0) :  : "v26");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v26, v10, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_1) :  : "v26");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v26, v18, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_1_2) :  : "v26");
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v26, v3, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_0) :  : "v26");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v26, v11, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_1) :  : "v26");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v26, v19, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_2_2) :  : "v26");
            sum_2+=reduced_2_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v26, v4, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_3_0) :  : "v26");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v26, v12, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_3_1) :  : "v26");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v26, v20, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_3_2) :  : "v26");
            sum_3+=reduced_3_2;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v26, v5, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_4_0) :  : "v26");
            sum_4+=reduced_4_0;
            float reduced_4_1;
            asm volatile("vfredusum.vs v26, v13, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_4_1) :  : "v26");
            sum_4+=reduced_4_1;
            float reduced_4_2;
            asm volatile("vfredusum.vs v26, v21, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_4_2) :  : "v26");
            sum_4+=reduced_4_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_4 : O[t6][t7 + 1][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v26, v6, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_5_0) :  : "v26");
            sum_5+=reduced_5_0;
            float reduced_5_1;
            asm volatile("vfredusum.vs v26, v14, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_5_1) :  : "v26");
            sum_5+=reduced_5_1;
            float reduced_5_2;
            asm volatile("vfredusum.vs v26, v22, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_5_2) :  : "v26");
            sum_5+=reduced_5_2;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6][t7 + 1][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v26, v7, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_6_0) :  : "v26");
            sum_6+=reduced_6_0;
            float reduced_6_1;
            asm volatile("vfredusum.vs v26, v15, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_6_1) :  : "v26");
            sum_6+=reduced_6_1;
            float reduced_6_2;
            asm volatile("vfredusum.vs v26, v23, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_6_2) :  : "v26");
            sum_6+=reduced_6_2;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 1][t8 + 1][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v26, v8, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_7_0) :  : "v26");
            sum_7+=reduced_7_0;
            float reduced_7_1;
            asm volatile("vfredusum.vs v26, v16, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_7_1) :  : "v26");
            sum_7+=reduced_7_1;
            float reduced_7_2;
            asm volatile("vfredusum.vs v26, v24, v0\n\tvfmv.f.s %0, v26" : "=f"(reduced_7_2) :  : "v26");
            sum_7+=reduced_7_2;
            O[t6][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_7 : O[t6][t7 + 1][t8 + 1][t9 + 1]+sum_7;
          }
          for(;t9 <= 2;t9++) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v3, v14, v13" :  :  : "v3");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vfmacc.vv v7, v14, v13" :  :  : "v7");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v15", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v15", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)]) : "v14", "memory");
                asm volatile("vfmacc.vv v11, v14, v13" :  :  : "v11");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v15", "memory");
                asm volatile("vfmacc.vv v12, v15, v13" :  :  : "v12");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v3, v14, v13" :  :  : "v3");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vfmacc.vv v7, v14, v13" :  :  : "v7");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v15", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v11, v14, v13" :  :  : "v11");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v12, v15, v13" :  :  : "v12");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v14, v1, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_0) :  : "v14");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v14, v5, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_1) :  : "v14");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v14, v9, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_2) :  : "v14");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v14, v2, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_0) :  : "v14");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v14, v6, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_1) :  : "v14");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v14, v10, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_2) :  : "v14");
            sum_1+=reduced_1_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v14, v3, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_0) :  : "v14");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v14, v7, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_1) :  : "v14");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v14, v11, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_2) :  : "v14");
            sum_2+=reduced_2_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v14, v4, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_0) :  : "v14");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v14, v8, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_1) :  : "v14");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v14, v12, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_2) :  : "v14");
            sum_3+=reduced_3_2;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8 + 1][t9]+sum_3;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v4, v14, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v8, v14, v13" :  :  : "v8");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)]) : "v16", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v16, v13" :  :  : "v11");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v12, v14, v13" :  :  : "v12");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v4, v14, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v8, v14, v13" :  :  : "v8");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v16, v13" :  :  : "v11");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v12, v14, v13" :  :  : "v12");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v14, v1, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_0) :  : "v14");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v14, v5, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_1) :  : "v14");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v14, v9, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_2) :  : "v14");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v14, v2, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_0) :  : "v14");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v14, v6, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_1) :  : "v14");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v14, v10, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_2) :  : "v14");
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v14, v3, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_0) :  : "v14");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v14, v7, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_1) :  : "v14");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v14, v11, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_2) :  : "v14");
            sum_2+=reduced_2_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v14, v4, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_0) :  : "v14");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v14, v8, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_1) :  : "v14");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v14, v12, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_2) :  : "v14");
            sum_3+=reduced_3_2;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v9, v7" :  :  : "v4");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 256)]) : "v9", "memory");
                asm volatile("vfmacc.vv v6, v9, v7" :  :  : "v6");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + (v_origin + 128)]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v9, v7" :  :  : "v4");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v6, v9, v7" :  :  : "v6");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v8, v1, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_0) :  : "v8");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v8, v3, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_1) :  : "v8");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v8, v5, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_2) :  : "v8");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v8, v2, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_0) :  : "v8");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v8, v4, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_1) :  : "v8");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v8, v6, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_2) :  : "v8");
            sum_1+=reduced_1_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_1 : O[t6][t7 + 1][t8][t9]+sum_1;
          }
        }
      }
      for(;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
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
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v4, v14, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v8, v14, v13" :  :  : "v8");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v16", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v16, v13" :  :  : "v11");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v12, v14, v13" :  :  : "v12");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v1, v14, v13" :  :  : "v1");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v4, v14, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v13", "memory");
                asm volatile("vfmacc.vv v5, v14, v13" :  :  : "v5");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v15, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v8, v14, v13" :  :  : "v8");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v14", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v9, v14, v13" :  :  : "v9");
                asm volatile("vfslide1down.vf v15, v14, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v10, v15, v13" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v16, v13" :  :  : "v11");
                asm volatile("vfslide1down.vf v14, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v14");
                asm volatile("vfmacc.vv v12, v14, v13" :  :  : "v12");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v14, v1, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_0) :  : "v14");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v14, v5, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_1) :  : "v14");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v14, v9, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_0_2) :  : "v14");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v14, v2, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_0) :  : "v14");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v14, v6, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_1) :  : "v14");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v14, v10, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_1_2) :  : "v14");
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v14, v3, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_0) :  : "v14");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v14, v7, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_1) :  : "v14");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v14, v11, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_2_2) :  : "v14");
            sum_2+=reduced_2_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v14, v4, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_0) :  : "v14");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v14, v8, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_1) :  : "v14");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v14, v12, v0\n\tvfmv.f.s %0, v14" : "=f"(reduced_3_2) :  : "v14");
            sum_3+=reduced_3_2;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v9, v7" :  :  : "v4");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 256)]) : "v9", "memory");
                asm volatile("vfmacc.vv v6, v9, v7" :  :  : "v6");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + (v_origin + 128)]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v9, v7" :  :  : "v4");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v6, v9, v7" :  :  : "v6");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v8, v1, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_0) :  : "v8");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v8, v3, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_1) :  : "v8");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v8, v5, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_2) :  : "v8");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v8, v2, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_0) :  : "v8");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v8, v4, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_1) :  : "v8");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v8, v6, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_2) :  : "v8");
            sum_1+=reduced_1_2;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v2, v8, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v4, v8, v7" :  :  : "v4");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 256)]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v6, v8, v7" :  :  : "v6");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v8, v7" :  :  : "v1");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v2, v8, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v7", "memory");
                asm volatile("vfmacc.vv v3, v8, v7" :  :  : "v3");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + (v_origin + 128)]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v4, v8, v7" :  :  : "v4");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v8", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v5, v8, v7" :  :  : "v5");
                asm volatile("vfslide1down.vf v8, v8, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v8");
                asm volatile("vfmacc.vv v6, v8, v7" :  :  : "v6");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v8, v1, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_0) :  : "v8");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v8, v3, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_1) :  : "v8");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v8, v5, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_0_2) :  : "v8");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v8, v2, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_0) :  : "v8");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v8, v4, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_1) :  : "v8");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v8, v6, v0\n\tvfmv.f.s %0, v8" : "=f"(reduced_1_2) :  : "v8");
            sum_1+=reduced_1_2;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              for(v_origin=0;v_origin<=384;v_origin+=384) {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v4", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v4", "memory");
                asm volatile("vfmacc.vv v3, v5, v4" :  :  : "v3");
              }
              v_origin=768;
              {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v4", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= ((8 * t5) + 7);t10++) {
              v_origin=1024;
              {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v3, v5, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v5, v1, v0\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_0) :  : "v5");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v5, v2, v0\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_1) :  : "v5");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v5, v3, v0\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_2) :  : "v5");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
