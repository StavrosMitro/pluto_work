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
    for(t6 = 0;t6 <= (31 - 9);t6 += 10) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v30, v20" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v1, v30, v21" :  :  : "v1");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v22", "memory");
                asm volatile("vfmacc.vv v2, v30, v22" :  :  : "v2");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&W[t10][t6 + 3][v_origin]) : "v23", "memory");
                asm volatile("vfmacc.vv v3, v30, v23" :  :  : "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10][t6 + 4][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v4, v30, v24" :  :  : "v4");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6 + 5][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v5, v30, v25" :  :  : "v5");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6 + 6][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6 + 7][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v7, v30, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10][t6 + 8][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10][t6 + 9][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v20" :  :  : "v10");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v11, v31, v21" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v22" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v23" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v31, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v31, v25" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v31, v26" :  :  : "v16");
                asm volatile("vfmacc.vv v17, v31, v27" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v31, v28" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v31, v29" :  :  : "v19");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v30, v20" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v1, v30, v21" :  :  : "v1");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v22", "memory");
                asm volatile("vfmacc.vv v2, v30, v22" :  :  : "v2");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&W[t10 + 1][t6 + 3][v_origin]) : "v23", "memory");
                asm volatile("vfmacc.vv v3, v30, v23" :  :  : "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10 + 1][t6 + 4][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v4, v30, v24" :  :  : "v4");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10 + 1][t6 + 5][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v5, v30, v25" :  :  : "v5");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6 + 6][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6 + 7][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v7, v30, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10 + 1][t6 + 8][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10 + 1][t6 + 9][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v20" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v31, v21" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v22" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v23" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v31, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v31, v25" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v31, v26" :  :  : "v16");
                asm volatile("vfmacc.vv v17, v31, v27" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v31, v28" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v31, v29" :  :  : "v19");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v30, v20" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10][t7 + 1][((34 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v1, v30, v21" :  :  : "v1");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v22", "memory");
                asm volatile("vfmacc.vv v2, v30, v22" :  :  : "v2");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&W[t10][t6 + 3][v_origin]) : "v23", "memory");
                asm volatile("vfmacc.vv v3, v30, v23" :  :  : "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10][t6 + 4][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v4, v30, v24" :  :  : "v4");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10][t6 + 5][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v5, v30, v25" :  :  : "v5");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6 + 6][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6 + 7][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v7, v30, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10][t6 + 8][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10][t6 + 9][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v20" :  :  : "v10");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v30", "memory");
                asm volatile("vfmacc.vv v11, v31, v21" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v22" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v23" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v31, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v31, v25" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v31, v26" :  :  : "v16");
                asm volatile("vfmacc.vv v17, v31, v27" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v31, v28" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v31, v29" :  :  : "v19");
                asm volatile("vle32.v v20, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v20", "memory");
                asm volatile("vfmacc.vv v0, v30, v20" :  :  : "v0");
                asm volatile("vle32.v v31, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((34 * t8) + t9) + v_origin]) : "v31", "memory");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v21", "memory");
                asm volatile("vfmacc.vv v1, v30, v21" :  :  : "v1");
                asm volatile("vle32.v v22, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v22", "memory");
                asm volatile("vfmacc.vv v2, v30, v22" :  :  : "v2");
                asm volatile("vle32.v v23, (%0)" :  : "r"(&W[t10 + 1][t6 + 3][v_origin]) : "v23", "memory");
                asm volatile("vfmacc.vv v3, v30, v23" :  :  : "v3");
                asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t10 + 1][t6 + 4][v_origin]) : "v24", "memory");
                asm volatile("vfmacc.vv v4, v30, v24" :  :  : "v4");
                asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t10 + 1][t6 + 5][v_origin]) : "v25", "memory");
                asm volatile("vfmacc.vv v5, v30, v25" :  :  : "v5");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6 + 6][v_origin]) : "v26", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6 + 7][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v7, v30, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&W[t10 + 1][t6 + 8][v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v30, v28" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&W[t10 + 1][t6 + 9][v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v9, v30, v29" :  :  : "v9");
                asm volatile("vfmacc.vv v10, v31, v20" :  :  : "v10");
                asm volatile("vfmacc.vv v11, v31, v21" :  :  : "v11");
                asm volatile("vfmacc.vv v12, v31, v22" :  :  : "v12");
                asm volatile("vfmacc.vv v13, v31, v23" :  :  : "v13");
                asm volatile("vfmacc.vv v14, v31, v24" :  :  : "v14");
                asm volatile("vfmacc.vv v15, v31, v25" :  :  : "v15");
                asm volatile("vfmacc.vv v16, v31, v26" :  :  : "v16");
                asm volatile("vfmacc.vv v17, v31, v27" :  :  : "v17");
                asm volatile("vfmacc.vv v18, v31, v28" :  :  : "v18");
                asm volatile("vfmacc.vv v19, v31, v29" :  :  : "v19");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v30, zero" :  :  : "v30");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v31, v0, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_0_0) :  : "v31");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v31, v1, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_1_0) :  : "v31");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v31, v2, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_2_0) :  : "v31");
            sum_2+=reduced_2_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 2][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v31, v3, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_3_0) :  : "v31");
            sum_3+=reduced_3_0;
            O[t6 + 3][t7][t8][t9]=(t5 == 0) ? sum_3 : O[t6 + 3][t7][t8][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v31, v4, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_4_0) :  : "v31");
            sum_4+=reduced_4_0;
            O[t6 + 4][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 4][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v31, v5, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_5_0) :  : "v31");
            sum_5+=reduced_5_0;
            O[t6 + 5][t7][t8][t9]=(t5 == 0) ? sum_5 : O[t6 + 5][t7][t8][t9]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v31, v6, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_6_0) :  : "v31");
            sum_6+=reduced_6_0;
            O[t6 + 6][t7][t8][t9]=(t5 == 0) ? sum_6 : O[t6 + 6][t7][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v31, v7, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_7_0) :  : "v31");
            sum_7+=reduced_7_0;
            O[t6 + 7][t7][t8][t9]=(t5 == 0) ? sum_7 : O[t6 + 7][t7][t8][t9]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v31, v8, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_8_0) :  : "v31");
            sum_8+=reduced_8_0;
            O[t6 + 8][t7][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 8][t7][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v31, v9, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_9_0) :  : "v31");
            sum_9+=reduced_9_0;
            O[t6 + 9][t7][t8][t9]=(t5 == 0) ? sum_9 : O[t6 + 9][t7][t8][t9]+sum_9;
            float sum_10=0.0f;
            float reduced_10_0;
            asm volatile("vfredusum.vs v31, v10, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_10_0) :  : "v31");
            sum_10+=reduced_10_0;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_10 : O[t6][t7 + 1][t8][t9]+sum_10;
            float sum_11=0.0f;
            float reduced_11_0;
            asm volatile("vfredusum.vs v31, v11, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_11_0) :  : "v31");
            sum_11+=reduced_11_0;
            O[t6 + 1][t7 + 1][t8][t9]=(t5 == 0) ? sum_11 : O[t6 + 1][t7 + 1][t8][t9]+sum_11;
            float sum_12=0.0f;
            float reduced_12_0;
            asm volatile("vfredusum.vs v31, v12, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_12_0) :  : "v31");
            sum_12+=reduced_12_0;
            O[t6 + 2][t7 + 1][t8][t9]=(t5 == 0) ? sum_12 : O[t6 + 2][t7 + 1][t8][t9]+sum_12;
            float sum_13=0.0f;
            float reduced_13_0;
            asm volatile("vfredusum.vs v31, v13, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_13_0) :  : "v31");
            sum_13+=reduced_13_0;
            O[t6 + 3][t7 + 1][t8][t9]=(t5 == 0) ? sum_13 : O[t6 + 3][t7 + 1][t8][t9]+sum_13;
            float sum_14=0.0f;
            float reduced_14_0;
            asm volatile("vfredusum.vs v31, v14, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_14_0) :  : "v31");
            sum_14+=reduced_14_0;
            O[t6 + 4][t7 + 1][t8][t9]=(t5 == 0) ? sum_14 : O[t6 + 4][t7 + 1][t8][t9]+sum_14;
            float sum_15=0.0f;
            float reduced_15_0;
            asm volatile("vfredusum.vs v31, v15, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_15_0) :  : "v31");
            sum_15+=reduced_15_0;
            O[t6 + 5][t7 + 1][t8][t9]=(t5 == 0) ? sum_15 : O[t6 + 5][t7 + 1][t8][t9]+sum_15;
            float sum_16=0.0f;
            float reduced_16_0;
            asm volatile("vfredusum.vs v31, v16, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_16_0) :  : "v31");
            sum_16+=reduced_16_0;
            O[t6 + 6][t7 + 1][t8][t9]=(t5 == 0) ? sum_16 : O[t6 + 6][t7 + 1][t8][t9]+sum_16;
            float sum_17=0.0f;
            float reduced_17_0;
            asm volatile("vfredusum.vs v31, v17, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_17_0) :  : "v31");
            sum_17+=reduced_17_0;
            O[t6 + 7][t7 + 1][t8][t9]=(t5 == 0) ? sum_17 : O[t6 + 7][t7 + 1][t8][t9]+sum_17;
            float sum_18=0.0f;
            float reduced_18_0;
            asm volatile("vfredusum.vs v31, v18, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_18_0) :  : "v31");
            sum_18+=reduced_18_0;
            O[t6 + 8][t7 + 1][t8][t9]=(t5 == 0) ? sum_18 : O[t6 + 8][t7 + 1][t8][t9]+sum_18;
            float sum_19=0.0f;
            float reduced_19_0;
            asm volatile("vfredusum.vs v31, v19, v30\n\tvfmv.f.s %0, v31" : "=f"(reduced_19_0) :  : "v31");
            sum_19+=reduced_19_0;
            O[t6 + 9][t7 + 1][t8][t9]=(t5 == 0) ? sum_19 : O[t6 + 9][t7 + 1][t8][t9]+sum_19;
          }
        }
      }
      for(;t7 <= 2;t7++) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=896;v_origin+=128) {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v20", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v20, v10" :  :  : "v0");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v20, v11" :  :  : "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v2, v20, v12" :  :  : "v2");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 3][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v3, v20, v13" :  :  : "v3");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 4][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v20, v14" :  :  : "v4");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6 + 5][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v5, v20, v15" :  :  : "v5");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6 + 6][v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v20, v16" :  :  : "v6");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6 + 7][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v20, v17" :  :  : "v7");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6 + 8][v_origin]) : "v18", "memory");
                asm volatile("vfmacc.vv v8, v20, v18" :  :  : "v8");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&W[t10][t6 + 9][v_origin]) : "v19", "memory");
                asm volatile("vfmacc.vv v9, v20, v19" :  :  : "v9");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v21, v10" :  :  : "v0");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v21, v11" :  :  : "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v2, v21, v12" :  :  : "v2");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 3][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v3, v21, v13" :  :  : "v3");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 4][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v21, v14" :  :  : "v4");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6 + 5][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v5, v21, v15" :  :  : "v5");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6 + 6][v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v21, v16" :  :  : "v6");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6 + 7][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v21, v17" :  :  : "v7");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6 + 8][v_origin]) : "v18", "memory");
                asm volatile("vfmacc.vv v8, v21, v18" :  :  : "v8");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&W[t10 + 1][t6 + 9][v_origin]) : "v19", "memory");
                asm volatile("vfmacc.vv v9, v21, v19" :  :  : "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              v_origin=1024;
              {
                asm volatile("vle32.v v20, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v20", "memory");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v20, v10" :  :  : "v0");
                asm volatile("vle32.v v21, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v21", "memory");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v20, v11" :  :  : "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10][t6 + 2][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v2, v20, v12" :  :  : "v2");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10][t6 + 3][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v3, v20, v13" :  :  : "v3");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10][t6 + 4][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v20, v14" :  :  : "v4");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10][t6 + 5][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v5, v20, v15" :  :  : "v5");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10][t6 + 6][v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v20, v16" :  :  : "v6");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6 + 7][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v20, v17" :  :  : "v7");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10][t6 + 8][v_origin]) : "v18", "memory");
                asm volatile("vfmacc.vv v8, v20, v18" :  :  : "v8");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&W[t10][t6 + 9][v_origin]) : "v19", "memory");
                asm volatile("vfmacc.vv v9, v20, v19" :  :  : "v9");
                asm volatile("vle32.v v10, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v10", "memory");
                asm volatile("vfmacc.vv v0, v21, v10" :  :  : "v0");
                asm volatile("vle32.v v11, (%0)" :  : "r"(&W[t10 + 1][t6 + 1][v_origin]) : "v11", "memory");
                asm volatile("vfmacc.vv v1, v21, v11" :  :  : "v1");
                asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t10 + 1][t6 + 2][v_origin]) : "v12", "memory");
                asm volatile("vfmacc.vv v2, v21, v12" :  :  : "v2");
                asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t10 + 1][t6 + 3][v_origin]) : "v13", "memory");
                asm volatile("vfmacc.vv v3, v21, v13" :  :  : "v3");
                asm volatile("vle32.v v14, (%0)" :  : "r"(&W[t10 + 1][t6 + 4][v_origin]) : "v14", "memory");
                asm volatile("vfmacc.vv v4, v21, v14" :  :  : "v4");
                asm volatile("vle32.v v15, (%0)" :  : "r"(&W[t10 + 1][t6 + 5][v_origin]) : "v15", "memory");
                asm volatile("vfmacc.vv v5, v21, v15" :  :  : "v5");
                asm volatile("vle32.v v16, (%0)" :  : "r"(&W[t10 + 1][t6 + 6][v_origin]) : "v16", "memory");
                asm volatile("vfmacc.vv v6, v21, v16" :  :  : "v6");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6 + 7][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v21, v17" :  :  : "v7");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&W[t10 + 1][t6 + 8][v_origin]) : "v18", "memory");
                asm volatile("vfmacc.vv v8, v21, v18" :  :  : "v8");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&W[t10 + 1][t6 + 9][v_origin]) : "v19", "memory");
                asm volatile("vfmacc.vv v9, v21, v19" :  :  : "v9");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
            asm volatile("vmv.s.x v20, zero" :  :  : "v20");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v21, v0, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_0_0) :  : "v21");
            sum_0+=reduced_0_0;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v21, v1, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_1_0) :  : "v21");
            sum_1+=reduced_1_0;
            O[t6 + 1][t7][t8][t9]=(t5 == 0) ? sum_1 : O[t6 + 1][t7][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v21, v2, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_2_0) :  : "v21");
            sum_2+=reduced_2_0;
            O[t6 + 2][t7][t8][t9]=(t5 == 0) ? sum_2 : O[t6 + 2][t7][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v21, v3, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_3_0) :  : "v21");
            sum_3+=reduced_3_0;
            O[t6 + 3][t7][t8][t9]=(t5 == 0) ? sum_3 : O[t6 + 3][t7][t8][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v21, v4, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_4_0) :  : "v21");
            sum_4+=reduced_4_0;
            O[t6 + 4][t7][t8][t9]=(t5 == 0) ? sum_4 : O[t6 + 4][t7][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v21, v5, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_5_0) :  : "v21");
            sum_5+=reduced_5_0;
            O[t6 + 5][t7][t8][t9]=(t5 == 0) ? sum_5 : O[t6 + 5][t7][t8][t9]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v21, v6, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_6_0) :  : "v21");
            sum_6+=reduced_6_0;
            O[t6 + 6][t7][t8][t9]=(t5 == 0) ? sum_6 : O[t6 + 6][t7][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v21, v7, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_7_0) :  : "v21");
            sum_7+=reduced_7_0;
            O[t6 + 7][t7][t8][t9]=(t5 == 0) ? sum_7 : O[t6 + 7][t7][t8][t9]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v21, v8, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_8_0) :  : "v21");
            sum_8+=reduced_8_0;
            O[t6 + 8][t7][t8][t9]=(t5 == 0) ? sum_8 : O[t6 + 8][t7][t8][t9]+sum_8;
            float sum_9=0.0f;
            float reduced_9_0;
            asm volatile("vfredusum.vs v21, v9, v20\n\tvfmv.f.s %0, v21" : "=f"(reduced_9_0) :  : "v21");
            sum_9+=reduced_9_0;
            O[t6 + 9][t7][t8][t9]=(t5 == 0) ? sum_9 : O[t6 + 9][t7][t8][t9]+sum_9;
          }
        }
      }
    }
    for(;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= (2 - 1);t7 += 2) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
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
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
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
