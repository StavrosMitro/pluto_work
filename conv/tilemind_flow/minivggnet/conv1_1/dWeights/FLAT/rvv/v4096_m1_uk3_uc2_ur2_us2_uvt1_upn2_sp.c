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
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= (31 - 2);t6 += 3) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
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
            asm volatile("vmv.v.i v20, 0" :  :  : "v20");
            asm volatile("vmv.v.i v21, 0" :  :  : "v21");
            asm volatile("vmv.v.i v22, 0" :  :  : "v22");
            asm volatile("vmv.v.i v23, 0" :  :  : "v23");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v0, v27, v24" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v4, v27, v25" :  :  : "v4");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v8, v27, v26" :  :  : "v8");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v1, v27, v24" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v27, v26" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v28, v24" :  :  : "v2");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v28, v26" :  :  : "v10");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v3, v28, v24" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v28, v26" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v27, v24" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v27, v25" :  :  : "v16");
                asm volatile("vfmacc.vv v20, v27, v26" :  :  : "v20");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v13, v27, v24" :  :  : "v13");
                asm volatile("vfmacc.vv v17, v27, v25" :  :  : "v17");
                asm volatile("vfmacc.vv v21, v27, v26" :  :  : "v21");
                asm volatile("vfmacc.vv v14, v28, v24" :  :  : "v14");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v18, v28, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v22, v28, v26" :  :  : "v22");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v15, v28, v24" :  :  : "v15");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfmacc.vv v23, v28, v26" :  :  : "v23");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v0, v27, v24" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v4, v27, v25" :  :  : "v4");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v8, v27, v26" :  :  : "v8");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v1, v27, v24" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v27, v26" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v28, v24" :  :  : "v2");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v28, v26" :  :  : "v10");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v3, v28, v24" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v28, v26" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v27, v24" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v27, v25" :  :  : "v16");
                asm volatile("vfmacc.vv v20, v27, v26" :  :  : "v20");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v13, v27, v24" :  :  : "v13");
                asm volatile("vfmacc.vv v17, v27, v25" :  :  : "v17");
                asm volatile("vfmacc.vv v21, v27, v26" :  :  : "v21");
                asm volatile("vfmacc.vv v14, v28, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v18, v28, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v22, v28, v26" :  :  : "v22");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v15, v28, v24" :  :  : "v15");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfmacc.vv v23, v28, v26" :  :  : "v23");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v0, v27, v24" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v4, v27, v25" :  :  : "v4");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v8, v27, v26" :  :  : "v8");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v1, v27, v24" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v27, v26" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v28, v24" :  :  : "v2");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v28, v26" :  :  : "v10");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v3, v28, v24" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v28, v26" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v27, v24" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v27, v25" :  :  : "v16");
                asm volatile("vfmacc.vv v20, v27, v26" :  :  : "v20");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v13, v27, v24" :  :  : "v13");
                asm volatile("vfmacc.vv v17, v27, v25" :  :  : "v17");
                asm volatile("vfmacc.vv v21, v27, v26" :  :  : "v21");
                asm volatile("vfmacc.vv v14, v28, v24" :  :  : "v14");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v18, v28, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v22, v28, v26" :  :  : "v22");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v15, v28, v24" :  :  : "v15");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfmacc.vv v23, v28, v26" :  :  : "v23");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v0, v27, v24" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v4, v27, v25" :  :  : "v4");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v8, v27, v26" :  :  : "v8");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v1, v27, v24" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v27, v25" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v27, v26" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v28, v24" :  :  : "v2");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v25" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v28, v26" :  :  : "v10");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v3, v28, v24" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v28, v25" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v28, v26" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v27, v24" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v27, v25" :  :  : "v16");
                asm volatile("vfmacc.vv v20, v27, v26" :  :  : "v20");
                asm volatile("vfslide1down.vf v27, v27, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v27");
                asm volatile("vfmacc.vv v13, v27, v24" :  :  : "v13");
                asm volatile("vfmacc.vv v17, v27, v25" :  :  : "v17");
                asm volatile("vfmacc.vv v21, v27, v26" :  :  : "v21");
                asm volatile("vfmacc.vv v14, v28, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v18, v28, v25" :  :  : "v18");
                asm volatile("vfmacc.vv v22, v28, v26" :  :  : "v22");
                asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v28");
                asm volatile("vfmacc.vv v15, v28, v24" :  :  : "v15");
                asm volatile("vfmacc.vv v19, v28, v25" :  :  : "v19");
                asm volatile("vfmacc.vv v23, v28, v26" :  :  : "v23");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v27, zero" :  :  : "v27");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v28, v0, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_0_0) :  : "v28");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v28, v1, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_1_0) :  : "v28");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v28, v2, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_2_0) :  : "v28");
            sum_2+=reduced_2_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v28, v3, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_3_0) :  : "v28");
            sum_3+=reduced_3_0;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v28, v4, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_4_0) :  : "v28");
            sum_4+=reduced_4_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 1][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v28, v5, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_5_0) :  : "v28");
            sum_5+=reduced_5_0;
            O[t6 + 1][t7][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6 + 1][t7][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v28, v6, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_6_0) :  : "v28");
            sum_6+=reduced_6_0;
            O[t6 + 1][t7][t8 + 1][t9]=(t5 == 0) ? sum_6 : O[t6 + 1][t7][t8 + 1][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v28, v7, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_7_0) :  : "v28");
            sum_7+=reduced_7_0;
            O[t6 + 1][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_7 : O[t6 + 1][t7][t8 + 1][t9 + 1]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v28, v8, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_8_0) :  : "v28");
            sum_8+=reduced_8_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 2][t7][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v28, v9, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_9_0) :  : "v28");
            sum_9+=reduced_9_0;
            O[t6 + 2][t7][t8][t9 + 1]=(t5 == 0) ? sum_9 : O[t6 + 2][t7][t8][t9 + 1]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v28, v10, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_10_0) :  : "v28");
            sum_10+=reduced_10_0;
            O[t6 + 2][t7][t8 + 1][t9]=(t5 == 0) ? sum_10 : O[t6 + 2][t7][t8 + 1][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v28, v11, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_11_0) :  : "v28");
            sum_11+=reduced_11_0;
            O[t6 + 2][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_11 : O[t6 + 2][t7][t8 + 1][t9 + 1]+sum_11;
            float sum_12=0.0f;
            float reduced_12_0;
            asm volatile("vfredusum.vs v28, v12, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_12_0) :  : "v28");
            sum_12+=reduced_12_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_12 : O[t6][t7 + 1][t8][t9]+sum_12;
            float sum_13=0.0f;
            float reduced_13_0;
            asm volatile("vfredusum.vs v28, v13, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_13_0) :  : "v28");
            sum_13+=reduced_13_0;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_13 : O[t6][t7 + 1][t8][t9 + 1]+sum_13;
            float sum_14=0.0f;
            float reduced_14_0;
            asm volatile("vfredusum.vs v28, v14, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_14_0) :  : "v28");
            sum_14+=reduced_14_0;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_14 : O[t6][t7 + 1][t8 + 1][t9]+sum_14;
            float sum_15=0.0f;
            float reduced_15_0;
            asm volatile("vfredusum.vs v28, v15, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_15_0) :  : "v28");
            sum_15+=reduced_15_0;
            O[t6][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_15 : O[t6][t7 + 1][t8 + 1][t9 + 1]+sum_15;
            float sum_16=0.0f;
            float reduced_16_0;
            asm volatile("vfredusum.vs v28, v16, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_16_0) :  : "v28");
            sum_16+=reduced_16_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_16 : O[t6 + 1][t7 + 1][t8][t9]+sum_16;
            float sum_17=0.0f;
            float reduced_17_0;
            asm volatile("vfredusum.vs v28, v17, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_17_0) :  : "v28");
            sum_17+=reduced_17_0;
            O[t6 + 1][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_17 : O[t6 + 1][t7 + 1][t8][t9 + 1]+sum_17;
            float sum_18=0.0f;
            float reduced_18_0;
            asm volatile("vfredusum.vs v28, v18, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_18_0) :  : "v28");
            sum_18+=reduced_18_0;
            O[t6 + 1][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_18 : O[t6 + 1][t7 + 1][t8 + 1][t9]+sum_18;
            float sum_19=0.0f;
            float reduced_19_0;
            asm volatile("vfredusum.vs v28, v19, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_19_0) :  : "v28");
            sum_19+=reduced_19_0;
            O[t6 + 1][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_19 : O[t6 + 1][t7 + 1][t8 + 1][t9 + 1]+sum_19;
            float sum_20=0.0f;
            float reduced_20_0;
            asm volatile("vfredusum.vs v28, v20, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_20_0) :  : "v28");
            sum_20+=reduced_20_0;
            O[t6 + 2][t7 + 1][t8][t9]=(t5 == 0) ? sum_20 : O[t6 + 2][t7 + 1][t8][t9]+sum_20;
            float sum_21=0.0f;
            float reduced_21_0;
            asm volatile("vfredusum.vs v28, v21, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_21_0) :  : "v28");
            sum_21+=reduced_21_0;
            O[t6 + 2][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_21 : O[t6 + 2][t7 + 1][t8][t9 + 1]+sum_21;
            float sum_22=0.0f;
            float reduced_22_0;
            asm volatile("vfredusum.vs v28, v22, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_22_0) :  : "v28");
            sum_22+=reduced_22_0;
            O[t6 + 2][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_22 : O[t6 + 2][t7 + 1][t8 + 1][t9]+sum_22;
            float sum_23=0.0f;
            float reduced_23_0;
            asm volatile("vfredusum.vs v28, v23, v27\n\tvfmv.f.s %0, v28" : "=f"(reduced_23_0) :  : "v28");
            sum_23+=reduced_23_0;
            O[t6 + 2][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_23 : O[t6 + 2][t7 + 1][t8 + 1][t9 + 1]+sum_23;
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
            asm volatile("vmv.v.i v10, 0" :  :  : "v10");
            asm volatile("vmv.v.i v11, 0" :  :  : "v11");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v16, v12" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v16, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v15, v12" :  :  : "v6");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v15, v14" :  :  : "v10");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v16, v12" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v16, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v15, v12" :  :  : "v6");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v15, v14" :  :  : "v10");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v16, v12" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v16, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v15, v12" :  :  : "v6");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v15, v14" :  :  : "v10");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v16, v12" :  :  : "v1");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v3, v16, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v16, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v15, v12" :  :  : "v6");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v8, v15, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v15, v14" :  :  : "v10");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v15, zero" :  :  : "v15");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v16, v0, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_0_0) :  : "v16");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v16, v1, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_1_0) :  : "v16");
            sum_1+=reduced_1_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v16, v2, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_2_0) :  : "v16");
            sum_2+=reduced_2_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 1][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v16, v3, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_3_0) :  : "v16");
            sum_3+=reduced_3_0;
            O[t6 + 1][t7][t8 + 1][t9]=(t5 == 0) ? sum_3 : O[t6 + 1][t7][t8 + 1][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v16, v4, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_4_0) :  : "v16");
            sum_4+=reduced_4_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 2][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v16, v5, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_5_0) :  : "v16");
            sum_5+=reduced_5_0;
            O[t6 + 2][t7][t8 + 1][t9]=(t5 == 0) ? sum_5 : O[t6 + 2][t7][t8 + 1][t9]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v16, v6, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_6_0) :  : "v16");
            sum_6+=reduced_6_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 1][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v16, v7, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_7_0) :  : "v16");
            sum_7+=reduced_7_0;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_7 : O[t6][t7 + 1][t8 + 1][t9]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v16, v8, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_8_0) :  : "v16");
            sum_8+=reduced_8_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 1][t7 + 1][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v16, v9, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_9_0) :  : "v16");
            sum_9+=reduced_9_0;
            O[t6 + 1][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_9 : O[t6 + 1][t7 + 1][t8 + 1][t9]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v16, v10, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_10_0) :  : "v16");
            sum_10+=reduced_10_0;
            O[t6 + 2][t7 + 1][t8][t9]=(t5 == 0) ? sum_10 : O[t6 + 2][t7 + 1][t8][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v16, v11, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_11_0) :  : "v16");
            sum_11+=reduced_11_0;
            O[t6 + 2][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_11 : O[t6 + 2][t7 + 1][t8 + 1][t9]+sum_11;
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
            asm volatile("vmv.v.i v10, 0" :  :  : "v10");
            asm volatile("vmv.v.i v11, 0" :  :  : "v11");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v15, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v15, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v16, v12" :  :  : "v6");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v8, v16, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v15, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v15, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v16, v12" :  :  : "v6");
                asm volatile("vfmacc.vv v8, v16, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v15, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v15, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v16, v12" :  :  : "v6");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v8, v16, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v2, v15, v13" :  :  : "v2");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v15, v14" :  :  : "v4");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v15, v13" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v15, v14" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v16, v12" :  :  : "v6");
                asm volatile("vfmacc.vv v8, v16, v13" :  :  : "v8");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v7, v16, v12" :  :  : "v7");
                asm volatile("vfmacc.vv v9, v16, v13" :  :  : "v9");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v15, zero" :  :  : "v15");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v16, v0, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_0_0) :  : "v16");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v16, v1, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_1_0) :  : "v16");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v16, v2, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_2_0) :  : "v16");
            sum_2+=reduced_2_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 1][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v16, v3, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_3_0) :  : "v16");
            sum_3+=reduced_3_0;
            O[t6 + 1][t7][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6 + 1][t7][t8][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v16, v4, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_4_0) :  : "v16");
            sum_4+=reduced_4_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 2][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v16, v5, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_5_0) :  : "v16");
            sum_5+=reduced_5_0;
            O[t6 + 2][t7][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6 + 2][t7][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v16, v6, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_6_0) :  : "v16");
            sum_6+=reduced_6_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 1][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v16, v7, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_7_0) :  : "v16");
            sum_7+=reduced_7_0;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_7 : O[t6][t7 + 1][t8][t9 + 1]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v16, v8, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_8_0) :  : "v16");
            sum_8+=reduced_8_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 1][t7 + 1][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v16, v9, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_9_0) :  : "v16");
            sum_9+=reduced_9_0;
            O[t6 + 1][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_9 : O[t6 + 1][t7 + 1][t8][t9 + 1]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v16, v10, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_10_0) :  : "v16");
            sum_10+=reduced_10_0;
            O[t6 + 2][t7 + 1][t8][t9]=(t5 == 0) ? sum_10 : O[t6 + 2][t7 + 1][t8][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v16, v11, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_11_0) :  : "v16");
            sum_11+=reduced_11_0;
            O[t6 + 2][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_11 : O[t6 + 2][t7 + 1][t8][t9 + 1]+sum_11;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v9, v7" :  :  : "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v2, v9, v8" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v10, v6" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v10, v7" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v9, v7" :  :  : "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v2, v9, v8" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v10, v6" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v10, v7" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v9, v7" :  :  : "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v2, v9, v8" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v10, v6" :  :  : "v3");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v4, v10, v7" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v1, v9, v7" :  :  : "v1");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v2, v9, v8" :  :  : "v2");
                asm volatile("vfmacc.vv v3, v10, v6" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v10, v7" :  :  : "v4");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v9, zero" :  :  : "v9");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v10, v0, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_0) :  : "v10");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v10, v1, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_1_0) :  : "v10");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v10, v2, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_2_0) :  : "v10");
            sum_2+=reduced_2_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 2][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v10, v3, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_3_0) :  : "v10");
            sum_3+=reduced_3_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v10, v4, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_4_0) :  : "v10");
            sum_4+=reduced_4_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 1][t7 + 1][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v10, v5, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_5_0) :  : "v10");
            sum_5+=reduced_5_0;
            O[t6 + 2][t7 + 1][t8][t9]=(t5 == 0) ? sum_5 : O[t6 + 2][t7 + 1][t8][t9]+sum_5;
          }
        }
      }
      for(;t7 <= 2;t7++) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v8, v15, v14" :  :  : "v8");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v15, v13" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v15, v14" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v16, v12" :  :  : "v2");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v16, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v3, v16, v12" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v8, v15, v14" :  :  : "v8");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v15, v13" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v15, v14" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v16, v12" :  :  : "v2");
                asm volatile("vfmacc.vv v6, v16, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v3, v16, v12" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v8, v15, v14" :  :  : "v8");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v15, v13" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v15, v14" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v16, v12" :  :  : "v2");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v6, v16, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v3, v16, v12" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v0, v15, v12" :  :  : "v0");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v16", "memory");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v4, v15, v13" :  :  : "v4");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v8, v15, v14" :  :  : "v8");
                asm volatile("vfslide1down.vf v15, v15, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v15");
                asm volatile("vfmacc.vv v1, v15, v12" :  :  : "v1");
                asm volatile("vfmacc.vv v5, v15, v13" :  :  : "v5");
                asm volatile("vfmacc.vv v9, v15, v14" :  :  : "v9");
                asm volatile("vfmacc.vv v2, v16, v12" :  :  : "v2");
                asm volatile("vfmacc.vv v6, v16, v13" :  :  : "v6");
                asm volatile("vfmacc.vv v10, v16, v14" :  :  : "v10");
                asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v16");
                asm volatile("vfmacc.vv v3, v16, v12" :  :  : "v3");
                asm volatile("vfmacc.vv v7, v16, v13" :  :  : "v7");
                asm volatile("vfmacc.vv v11, v16, v14" :  :  : "v11");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v15, zero" :  :  : "v15");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v16, v0, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_0_0) :  : "v16");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v16, v1, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_1_0) :  : "v16");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v16, v2, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_2_0) :  : "v16");
            sum_2+=reduced_2_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v16, v3, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_3_0) :  : "v16");
            sum_3+=reduced_3_0;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v16, v4, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_4_0) :  : "v16");
            sum_4+=reduced_4_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 1][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v16, v5, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_5_0) :  : "v16");
            sum_5+=reduced_5_0;
            O[t6 + 1][t7][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6 + 1][t7][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v16, v6, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_6_0) :  : "v16");
            sum_6+=reduced_6_0;
            O[t6 + 1][t7][t8 + 1][t9]=(t5 == 0) ? sum_6 : O[t6 + 1][t7][t8 + 1][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v16, v7, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_7_0) :  : "v16");
            sum_7+=reduced_7_0;
            O[t6 + 1][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_7 : O[t6 + 1][t7][t8 + 1][t9 + 1]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v16, v8, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_8_0) :  : "v16");
            sum_8+=reduced_8_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 2][t7][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v16, v9, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_9_0) :  : "v16");
            sum_9+=reduced_9_0;
            O[t6 + 2][t7][t8][t9 + 1]=(t5 == 0) ? sum_9 : O[t6 + 2][t7][t8][t9 + 1]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v16, v10, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_10_0) :  : "v16");
            sum_10+=reduced_10_0;
            O[t6 + 2][t7][t8 + 1][t9]=(t5 == 0) ? sum_10 : O[t6 + 2][t7][t8 + 1][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v16, v11, v15\n\tvfmv.f.s %0, v16" : "=f"(reduced_11_0) :  : "v16");
            sum_11+=reduced_11_0;
            O[t6 + 2][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_11 : O[t6 + 2][t7][t8 + 1][t9 + 1]+sum_11;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4");
            asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v9, zero" :  :  : "v9");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v10, v0, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_0) :  : "v10");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v10, v1, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_1_0) :  : "v10");
            sum_1+=reduced_1_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v10, v2, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_2_0) :  : "v10");
            sum_2+=reduced_2_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 1][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v10, v3, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_3_0) :  : "v10");
            sum_3+=reduced_3_0;
            O[t6 + 1][t7][t8 + 1][t9]=(t5 == 0) ? sum_3 : O[t6 + 1][t7][t8 + 1][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v10, v4, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_4_0) :  : "v10");
            sum_4+=reduced_4_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 2][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v10, v5, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_5_0) :  : "v10");
            sum_5+=reduced_5_0;
            O[t6 + 2][t7][t8 + 1][t9]=(t5 == 0) ? sum_5 : O[t6 + 2][t7][t8 + 1][t9]+sum_5;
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v9, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v10, v6" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v10, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v10, v8" :  :  : "v4");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v9, v6" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v9, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v9, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v0, v10, v6" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v7", "memory");
                asm volatile("vfmacc.vv v2, v10, v7" :  :  : "v2");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v4, v10, v8" :  :  : "v4");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v1, v10, v6" :  :  : "v1");
                asm volatile("vfmacc.vv v3, v10, v7" :  :  : "v3");
                asm volatile("vfmacc.vv v5, v10, v8" :  :  : "v5");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v9, zero" :  :  : "v9");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v10, v0, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_0) :  : "v10");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v10, v1, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_1_0) :  : "v10");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v10, v2, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_2_0) :  : "v10");
            sum_2+=reduced_2_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 1][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v10, v3, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_3_0) :  : "v10");
            sum_3+=reduced_3_0;
            O[t6 + 1][t7][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6 + 1][t7][t8][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v10, v4, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_4_0) :  : "v10");
            sum_4+=reduced_4_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 2][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v10, v5, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_5_0) :  : "v10");
            sum_5+=reduced_5_0;
            O[t6 + 2][t7][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6 + 2][t7][t8][t9 + 1]+sum_5;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v6, v3" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v6, v5" :  :  : "v2");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v7, v3" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v7, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v7, v5" :  :  : "v2");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v6, v3" :  :  : "v0");
                asm volatile("vle32.v v7, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v7", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v6, v5" :  :  : "v2");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v7, v3" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v7, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v7, v5" :  :  : "v2");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v6, zero" :  :  : "v6");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v7, v0, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_0_0) :  : "v7");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v7, v1, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_1_0) :  : "v7");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v7, v2, v6\n\tvfmv.f.s %0, v7" : "=f"(reduced_2_0) :  : "v7");
            sum_2+=reduced_2_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 2][t7][t8][t9]+sum_2;
          }
        }
      }
    }
    for(;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v0, v9, v8" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v8" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v10, v8" :  :  : "v2");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v3, v10, v8" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v10, v8" :  :  : "v6");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v7, v10, v8" :  :  : "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v0, v9, v8" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v8" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v10, v8" :  :  : "v2");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v3, v10, v8" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v10, v8" :  :  : "v6");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v7, v10, v8" :  :  : "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v0, v9, v8" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v8" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v10, v8" :  :  : "v2");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v3, v10, v8" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v10, v8" :  :  : "v6");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v7, v10, v8" :  :  : "v7");
                asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v8", "memory");
                asm volatile("vfmacc.vv v0, v9, v8" :  :  : "v0");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v1, v9, v8" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v10, v8" :  :  : "v2");
                asm volatile("vle32.v v9, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v9", "memory");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v3, v10, v8" :  :  : "v3");
                asm volatile("vfmacc.vv v4, v9, v8" :  :  : "v4");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v10", "memory");
                asm volatile("vfslide1down.vf v9, v9, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v9");
                asm volatile("vfmacc.vv v5, v9, v8" :  :  : "v5");
                asm volatile("vfmacc.vv v6, v10, v8" :  :  : "v6");
                asm volatile("vfslide1down.vf v10, v10, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v10");
                asm volatile("vfmacc.vv v7, v10, v8" :  :  : "v7");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v9, zero" :  :  : "v9");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v10, v0, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_0_0) :  : "v10");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v10, v1, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_1_0) :  : "v10");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v10, v2, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_2_0) :  : "v10");
            sum_2+=reduced_2_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v10, v3, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_3_0) :  : "v10");
            sum_3+=reduced_3_0;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v10, v4, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_4_0) :  : "v10");
            sum_4+=reduced_4_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_4 : O[t6][t7 + 1][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v10, v5, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_5_0) :  : "v10");
            sum_5+=reduced_5_0;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_5 : O[t6][t7 + 1][t8][t9 + 1]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v10, v6, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_6_0) :  : "v10");
            sum_6+=reduced_6_0;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 1][t8 + 1][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v10, v7, v9\n\tvfmv.f.s %0, v10" : "=f"(reduced_7_0) :  : "v10");
            sum_7+=reduced_7_0;
            O[t6][t7 + 1][t8 + 1][t9 + 1]=(t5 == 0) ? sum_7 : O[t6][t7 + 1][t8 + 1][t9 + 1]+sum_7;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v1, v6, v4" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfmacc.vv v2, v5, v4" :  :  : "v2");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v5, zero" :  :  : "v5");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v6, v0, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_0_0) :  : "v6");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v6, v1, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_1_0) :  : "v6");
            sum_1+=reduced_1_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v6, v2, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_2_0) :  : "v6");
            sum_2+=reduced_2_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v6, v3, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_3_0) :  : "v6");
            sum_3+=reduced_3_0;
            O[t6][t7 + 1][t8 + 1][t9]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8 + 1][t9]+sum_3;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10 + 1][t7 + 1][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v5, zero" :  :  : "v5");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v6, v0, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_0_0) :  : "v6");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v6, v1, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_1_0) :  : "v6");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v6, v2, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_2_0) :  : "v6");
            sum_2+=reduced_2_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 1][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v6, v3, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_3_0) :  : "v6");
            sum_3+=reduced_3_0;
            O[t6][t7 + 1][t8][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7 + 1][t8][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v3, zero" :  :  : "v3");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v4, v0, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_0_0) :  : "v4");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v4, v1, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_1_0) :  : "v4");
            sum_1+=reduced_1_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_1 : O[t6][t7 + 1][t8][t9]+sum_1;
          }
        }
      }
      for(;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= (2 - 1);t8 += 2) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v0, v5, v4" :  :  : "v0");
                asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v6", "memory");
                asm volatile("vfslide1down.vf v5, v5, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v5");
                asm volatile("vfmacc.vv v1, v5, v4" :  :  : "v1");
                asm volatile("vfmacc.vv v2, v6, v4" :  :  : "v2");
                asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * (t8 + 1)) + (t9 + 1)) + v_origin]+vl-1)) : "v6");
                asm volatile("vfmacc.vv v3, v6, v4" :  :  : "v3");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v5, zero" :  :  : "v5");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v6, v0, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_0_0) :  : "v6");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v6, v1, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_1_0) :  : "v6");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v6, v2, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_2_0) :  : "v6");
            sum_2+=reduced_2_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_2 : O[t6][t7][t8 + 1][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v6, v3, v5\n\tvfmv.f.s %0, v6" : "=f"(reduced_3_0) :  : "v6");
            sum_3+=reduced_3_0;
            O[t6][t7][t8 + 1][t9 + 1]=(t5 == 0) ? sum_3 : O[t6][t7][t8 + 1][t9 + 1]+sum_3;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * (t8 + 1)) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v3, zero" :  :  : "v3");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v4, v0, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_0_0) :  : "v4");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v4, v1, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_1_0) :  : "v4");
            sum_1+=reduced_1_0;
            O[t6][t7][t8 + 1][t9]=(t5 == 0) ? sum_1 : O[t6][t7][t8 + 1][t9]+sum_1;
          }
        }
        for(;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= (2 - 1);t9 += 2) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v3");
                asm volatile("vfmacc.vv v1, v3, v2" :  :  : "v1");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v4, v2" :  :  : "v0");
                asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v4");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v3, v2" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vfslide1down.vf v3, v3, %0" :  : "f"(*(&I[t10][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v3");
                asm volatile("vfmacc.vv v1, v3, v2" :  :  : "v1");
                asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v2", "memory");
                asm volatile("vfmacc.vv v0, v4, v2" :  :  : "v0");
                asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t10 + 1][t7][((34 * t8) + (t9 + 1)) + v_origin]+vl-1)) : "v4");
                asm volatile("vfmacc.vv v1, v4, v2" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v3, zero" :  :  : "v3");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v4, v0, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_0_0) :  : "v4");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v4, v1, v3\n\tvfmv.f.s %0, v4" : "=f"(reduced_1_0) :  : "v4");
            sum_1+=reduced_1_0;
            O[t6][t7][t8][t9 + 1]=(t5 == 0) ? sum_1 : O[t6][t7][t8][t9 + 1]+sum_1;
          }
          for(;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v2", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v1", "memory");
                asm volatile("vfmacc.vv v0, v2, v1" :  :  : "v0");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v1", "memory");
                asm volatile("vfmacc.vv v0, v3, v1" :  :  : "v0");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v2", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v1", "memory");
                asm volatile("vfmacc.vv v0, v2, v1" :  :  : "v0");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v3", "memory");
                asm volatile("vle32.v v1, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v1", "memory");
                asm volatile("vfmacc.vv v0, v3, v1" :  :  : "v0");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v2, zero" :  :  : "v2");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v3, v0, v2\n\tvfmv.f.s %0, v3" : "=f"(reduced_0_0) :  : "v3");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
