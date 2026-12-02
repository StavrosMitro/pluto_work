#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][18][18][32];
extern float W[32][16][16][64];
extern float O[3][3][32][64];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
  for(t4 = 0;t4 <= 1;t4++) {
    for(t5 = 0;t5 <= (2 - 1);t5 += 2) {
      for(t6 = 0;t6 <= (2 - 1);t6 += 2) {
        for(t7 = 0;t7 <= (31 - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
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
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "v6", "memory");
              asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 1][v_origin]) : "v7", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "v8", "memory");
              asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "v9", "memory");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "v10", "memory");
              asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 2][v_origin]) : "v11", "memory");
              asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v12", "memory");
              asm volatile("vle32.v v13, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "v13", "memory");
              asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "v14", "memory");
              asm volatile("vle32.v v15, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin + 32]) : "v15", "memory");
              asm volatile("vle32.v v16, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "v16", "memory");
              asm volatile("vle32.v v17, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin + 32]) : "v17", "memory");
              asm volatile("vle32.v v18, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin + 32]) : "v18", "memory");
              asm volatile("vle32.v v19, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 1][v_origin + 32]) : "v19", "memory");
              asm volatile("vle32.v v20, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "v20", "memory");
              asm volatile("vle32.v v21, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin + 32]) : "v21", "memory");
              asm volatile("vle32.v v22, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin + 32]) : "v22", "memory");
              asm volatile("vle32.v v23, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 2][v_origin + 32]) : "v23", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v24", "memory");
                  asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v25", "memory");
                  asm volatile("vfmacc.vf v1, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 1]) : "v5");
                  asm volatile("vfmacc.vf v6, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 1]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7 + 1]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 2]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7 + 2]) : "v11");
                  asm volatile("vfmacc.vf v0, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v5");
                  asm volatile("vfmacc.vf v6, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 1]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v11");
                  asm volatile("vle32.v v24, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v24", "memory");
                  asm volatile("vfmacc.vf v12, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v12");
                  asm volatile("vle32.v v25, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v25", "memory");
                  asm volatile("vfmacc.vf v13, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v13");
                  asm volatile("vfmacc.vf v14, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v14");
                  asm volatile("vfmacc.vf v15, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7]) : "v15");
                  asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v16");
                  asm volatile("vfmacc.vf v17, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 1]) : "v17");
                  asm volatile("vfmacc.vf v18, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 1]) : "v18");
                  asm volatile("vfmacc.vf v19, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7 + 1]) : "v19");
                  asm volatile("vfmacc.vf v20, %0, v24" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v20");
                  asm volatile("vfmacc.vf v21, %0, v24" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 2]) : "v21");
                  asm volatile("vfmacc.vf v22, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 2]) : "v22");
                  asm volatile("vfmacc.vf v23, %0, v24" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7 + 2]) : "v23");
                  asm volatile("vfmacc.vf v12, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v12");
                  asm volatile("vfmacc.vf v13, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v13");
                  asm volatile("vfmacc.vf v14, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v14");
                  asm volatile("vfmacc.vf v15, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7]) : "v15");
                  asm volatile("vfmacc.vf v16, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v16");
                  asm volatile("vfmacc.vf v17, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v17");
                  asm volatile("vfmacc.vf v18, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 1]) : "v18");
                  asm volatile("vfmacc.vf v19, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v19");
                  asm volatile("vfmacc.vf v20, %0, v25" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v20");
                  asm volatile("vfmacc.vf v21, %0, v25" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v21");
                  asm volatile("vfmacc.vf v22, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 2]) : "v22");
                  asm volatile("vfmacc.vf v23, %0, v25" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v23");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v13, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v15, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v17, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v19, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "memory");
            asm volatile("vse32.v v21, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin + 32]) : "memory");
            asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin + 32]) : "memory");
            asm volatile("vse32.v v23, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7 + 2][v_origin + 32]) : "memory");
          }
        }
        for(;t7 <= 31;t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
              asm volatile("vmv.v.i v0, 0" :  :  : "v0");
              asm volatile("vmv.v.i v1, 0" :  :  : "v1");
              asm volatile("vmv.v.i v2, 0" :  :  : "v2");
              asm volatile("vmv.v.i v3, 0" :  :  : "v3");
              asm volatile("vmv.v.i v4, 0" :  :  : "v4");
              asm volatile("vmv.v.i v5, 0" :  :  : "v5");
              asm volatile("vmv.v.i v6, 0" :  :  : "v6");
              asm volatile("vmv.v.i v7, 0" :  :  : "v7");
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "v6", "memory");
              asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin + 32]) : "v7", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v8", "memory");
                  asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v9, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v9", "memory");
                  asm volatile("vfmacc.vf v1, %0, v8" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v8" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v8" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7]) : "v3");
                  asm volatile("vfmacc.vf v0, %0, v9" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v9" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v9" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v9" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7]) : "v3");
                  asm volatile("vle32.v v8, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v8", "memory");
                  asm volatile("vfmacc.vf v4, %0, v8" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v4");
                  asm volatile("vle32.v v9, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v9", "memory");
                  asm volatile("vfmacc.vf v5, %0, v8" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v5");
                  asm volatile("vfmacc.vf v6, %0, v8" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v8" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + t10][t7]) : "v7");
                  asm volatile("vfmacc.vf v4, %0, v9" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v9" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v5");
                  asm volatile("vfmacc.vf v6, %0, v9" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v9" :  : "f"(I[t8][(t5 + 1) + t9][(t6 + 1) + (t10 + 1)][t7]) : "v7");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6 + 1][t7][v_origin + 32]) : "memory");
          }
        }
      }
      for(;t6 <= 2;t6++) {
        for(t7 = 0;t7 <= (31 - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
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
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v6", "memory");
              asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "v7", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "v8", "memory");
              asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin + 32]) : "v9", "memory");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "v10", "memory");
              asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin + 32]) : "v11", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v12", "memory");
                  asm volatile("vfmacc.vf v0, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v13", "memory");
                  asm volatile("vfmacc.vf v1, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 1]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 2]) : "v5");
                  asm volatile("vfmacc.vf v0, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 1]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 2]) : "v5");
                  asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v12", "memory");
                  asm volatile("vfmacc.vf v6, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v6");
                  asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v13", "memory");
                  asm volatile("vfmacc.vf v7, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 1]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v12" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7 + 2]) : "v11");
                  asm volatile("vfmacc.vf v6, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 1]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v13" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7 + 2]) : "v11");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "memory");
            asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t5 + 1][t6][t7 + 2][v_origin + 32]) : "memory");
          }
        }
        for(;t7 <= 31;t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
              asm volatile("vmv.v.i v0, 0" :  :  : "v0");
              asm volatile("vmv.v.i v1, 0" :  :  : "v1");
              asm volatile("vmv.v.i v2, 0" :  :  : "v2");
              asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "v3", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v4", "memory");
                  asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v5", "memory");
                  asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v0, %0, v5" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v5" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v1");
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v4", "memory");
                  asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v2");
                  asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v5", "memory");
                  asm volatile("vfmacc.vf v3, %0, v4" :  : "f"(I[t8][(t5 + 1) + t9][t6 + t10][t7]) : "v3");
                  asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(I[t8][(t5 + 1) + t9][t6 + (t10 + 1)][t7]) : "v3");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5 + 1][t6][t7][v_origin + 32]) : "memory");
          }
        }
      }
    }
    for(;t5 <= 2;t5++) {
      for(t6 = 0;t6 <= (2 - 1);t6 += 2) {
        for(t7 = 0;t7 <= (31 - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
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
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "v5", "memory");
              asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v6", "memory");
              asm volatile("vle32.v v7, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "v7", "memory");
              asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "v8", "memory");
              asm volatile("vle32.v v9, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin + 32]) : "v9", "memory");
              asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "v10", "memory");
              asm volatile("vle32.v v11, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin + 32]) : "v11", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v12", "memory");
                  asm volatile("vfmacc.vf v0, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v13", "memory");
                  asm volatile("vfmacc.vf v1, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 1]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 2]) : "v5");
                  asm volatile("vfmacc.vf v0, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v5");
                  asm volatile("vle32.v v12, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v12", "memory");
                  asm volatile("vfmacc.vf v6, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v6");
                  asm volatile("vle32.v v13, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v13", "memory");
                  asm volatile("vfmacc.vf v7, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 1]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v12" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v12" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7 + 2]) : "v11");
                  asm volatile("vfmacc.vf v6, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v6");
                  asm volatile("vfmacc.vf v7, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v7");
                  asm volatile("vfmacc.vf v8, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v8");
                  asm volatile("vfmacc.vf v9, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 1]) : "v9");
                  asm volatile("vfmacc.vf v10, %0, v13" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v10");
                  asm volatile("vfmacc.vf v11, %0, v13" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7 + 2]) : "v11");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v7, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v9, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "memory");
            asm volatile("vse32.v v11, (%0)" :  : "r"(&O[t5][t6 + 1][t7 + 2][v_origin + 32]) : "memory");
          }
        }
        for(;t7 <= 31;t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
              asm volatile("vmv.v.i v0, 0" :  :  : "v0");
              asm volatile("vmv.v.i v1, 0" :  :  : "v1");
              asm volatile("vmv.v.i v2, 0" :  :  : "v2");
              asm volatile("vmv.v.i v3, 0" :  :  : "v3");
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "v3", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v4", "memory");
                  asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v5", "memory");
                  asm volatile("vfmacc.vf v1, %0, v4" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v1");
                  asm volatile("vfmacc.vf v0, %0, v5" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v5" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v1");
                  asm volatile("vle32.v v4, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v4", "memory");
                  asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v2");
                  asm volatile("vle32.v v5, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v5", "memory");
                  asm volatile("vfmacc.vf v3, %0, v4" :  : "f"(I[t8][t5 + t9][(t6 + 1) + t10][t7]) : "v3");
                  asm volatile("vfmacc.vf v2, %0, v5" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v2");
                  asm volatile("vfmacc.vf v3, %0, v5" :  : "f"(I[t8][t5 + t9][(t6 + 1) + (t10 + 1)][t7]) : "v3");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5][t6 + 1][t7][v_origin + 32]) : "memory");
          }
        }
      }
      for(;t6 <= 2;t6++) {
        for(t7 = 0;t7 <= (31 - 2);t7 += 3) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
              asm volatile("vmv.v.i v0, 0" :  :  : "v0");
              asm volatile("vmv.v.i v1, 0" :  :  : "v1");
              asm volatile("vmv.v.i v2, 0" :  :  : "v2");
              asm volatile("vmv.v.i v3, 0" :  :  : "v3");
              asm volatile("vmv.v.i v4, 0" :  :  : "v4");
              asm volatile("vmv.v.i v5, 0" :  :  : "v5");
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "v1", "memory");
              asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "v2", "memory");
              asm volatile("vle32.v v3, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v3", "memory");
              asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "v4", "memory");
              asm volatile("vle32.v v5, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "v5", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v6", "memory");
                  asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v7", "memory");
                  asm volatile("vfmacc.vf v1, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v2");
                  asm volatile("vfmacc.vf v0, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vfmacc.vf v1, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v1");
                  asm volatile("vfmacc.vf v2, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v2");
                  asm volatile("vle32.v v6, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v6", "memory");
                  asm volatile("vfmacc.vf v3, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v3");
                  asm volatile("vle32.v v7, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v7", "memory");
                  asm volatile("vfmacc.vf v4, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 1]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v6" :  : "f"(I[t8][t5 + t9][t6 + t10][t7 + 2]) : "v5");
                  asm volatile("vfmacc.vf v3, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v3");
                  asm volatile("vfmacc.vf v4, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 1]) : "v4");
                  asm volatile("vfmacc.vf v5, %0, v7" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7 + 2]) : "v5");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin]) : "memory");
            asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin]) : "memory");
            asm volatile("vse32.v v3, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
            asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t5][t6][t7 + 1][v_origin + 32]) : "memory");
            asm volatile("vse32.v v5, (%0)" :  : "r"(&O[t5][t6][t7 + 2][v_origin + 32]) : "memory");
          }
        }
        for(;t7 <= 31;t7++) {
          for(v_origin=0;v_origin<=0;v_origin+=64) {
            if(t4 == 0) {
              asm volatile("vmv.v.i v0, 0" :  :  : "v0");
              asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            } else {
              asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "v0", "memory");
              asm volatile("vle32.v v1, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "v1", "memory");
            }
            for(t8 = 16 * t4;t8 <= ((16 * t4) + 15);t8++) {
              for(t9 = 0;t9 <= 15;t9++) {
                for(t10 = 0;t10 <= (15 - 1);t10 += 2) {
                  asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t8][t9][t10][v_origin]) : "v2", "memory");
                  asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v0");
                  asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin]) : "v3", "memory");
                  asm volatile("vfmacc.vf v0, %0, v3" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v0");
                  asm volatile("vle32.v v2, (%0)" :  : "r"(&W[t8][t9][t10][v_origin + 32]) : "v2", "memory");
                  asm volatile("vfmacc.vf v1, %0, v2" :  : "f"(I[t8][t5 + t9][t6 + t10][t7]) : "v1");
                  asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t8][t9][t10 + 1][v_origin + 32]) : "v3", "memory");
                  asm volatile("vfmacc.vf v1, %0, v3" :  : "f"(I[t8][t5 + t9][t6 + (t10 + 1)][t7]) : "v1");
                }
              }
            }
            asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t5][t6][t7][v_origin]) : "memory");
            asm volatile("vse32.v v1, (%0)" :  : "r"(&O[t5][t6][t7][v_origin + 32]) : "memory");
          }
        }
      }
    }
  }
}
