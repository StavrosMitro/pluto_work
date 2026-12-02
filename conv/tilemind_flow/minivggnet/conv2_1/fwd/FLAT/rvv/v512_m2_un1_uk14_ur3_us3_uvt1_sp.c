#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][326];
extern float W[64][32][3][3];
extern float O[32][64][288];
extern float bias[64];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
  for(t1 = 0;t1 <= 1;t1++) {
    for(t4 = 16 * t1;t4 <= ((16 * t1) + 15);t4++) {
      for(t5 = 0;t5 <= (63 - 13);t5 += 14) {
        for(v_origin=0;v_origin<=256;v_origin+=32) {
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1");
          asm volatile("vfmv.v.f v2, %0" :  : "f"(bias[t5 + 1]) : "v2", "v3");
          asm volatile("vfmv.v.f v4, %0" :  : "f"(bias[t5 + 2]) : "v4", "v5");
          asm volatile("vfmv.v.f v6, %0" :  : "f"(bias[t5 + 3]) : "v6", "v7");
          asm volatile("vfmv.v.f v8, %0" :  : "f"(bias[t5 + 4]) : "v8", "v9");
          asm volatile("vfmv.v.f v10, %0" :  : "f"(bias[t5 + 5]) : "v10", "v11");
          asm volatile("vfmv.v.f v12, %0" :  : "f"(bias[t5 + 6]) : "v12", "v13");
          asm volatile("vfmv.v.f v14, %0" :  : "f"(bias[t5 + 7]) : "v14", "v15");
          asm volatile("vfmv.v.f v16, %0" :  : "f"(bias[t5 + 8]) : "v16", "v17");
          asm volatile("vfmv.v.f v18, %0" :  : "f"(bias[t5 + 9]) : "v18", "v19");
          asm volatile("vfmv.v.f v20, %0" :  : "f"(bias[t5 + 10]) : "v20", "v21");
          asm volatile("vfmv.v.f v22, %0" :  : "f"(bias[t5 + 11]) : "v22", "v23");
          asm volatile("vfmv.v.f v24, %0" :  : "f"(bias[t5 + 12]) : "v24", "v25");
          asm volatile("vfmv.v.f v26, %0" :  : "f"(bias[t5 + 13]) : "v26", "v27");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][0][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][0][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][0][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][0][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][0][0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][0][0]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][0][0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][0][0]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][0][0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][0][0]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][0][0]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][0][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 1) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][0][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][0][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][0][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][0][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][0][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][0][1]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][0][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][0][1]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][0][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][0][1]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][0][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][0][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 2) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][0][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][0][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][0][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][0][2]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][0][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][0][2]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][0][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][0][2]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][0][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][0][2]) : "v26", "v27");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5 + 2][t6][1][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 3][t6][1][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5 + 4][t6][1][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 5][t6][1][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5 + 6][t6][1][0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 7][t6][1][0]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5 + 8][t6][1][0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 9][t6][1][0]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5 + 10][t6][1][0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 11][t6][1][0]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5 + 12][t6][1][0]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 13][t6][1][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 1) + v_origin]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5 + 2][t6][1][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 3][t6][1][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5 + 4][t6][1][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 5][t6][1][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5 + 6][t6][1][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 7][t6][1][1]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5 + 8][t6][1][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 9][t6][1][1]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5 + 10][t6][1][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 11][t6][1][1]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5 + 12][t6][1][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 13][t6][1][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 2) + v_origin]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5 + 2][t6][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 3][t6][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5 + 4][t6][1][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 5][t6][1][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5 + 6][t6][1][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 7][t6][1][2]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5 + 8][t6][1][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 9][t6][1][2]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5 + 10][t6][1][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 11][t6][1][2]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5 + 12][t6][1][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 13][t6][1][2]) : "v26", "v27");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][2][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][2][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][2][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][2][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][2][0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][2][0]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][2][0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][2][0]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][2][0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][2][0]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][2][0]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][2][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 1) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][2][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][2][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][2][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][2][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][2][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][2][1]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][2][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][2][1]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][2][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][2][1]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][2][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][2][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 2) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5 + 2][t6][2][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 3][t6][2][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5 + 4][t6][2][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 5][t6][2][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5 + 6][t6][2][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 7][t6][2][2]) : "v14", "v15");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5 + 8][t6][2][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 9][t6][2][2]) : "v18", "v19");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5 + 10][t6][2][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 11][t6][2][2]) : "v22", "v23");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5 + 12][t6][2][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 13][t6][2][2]) : "v26", "v27");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
          asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t4][t5 + 2][v_origin]) : "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t4][t5 + 3][v_origin]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4][t5 + 4][v_origin]) : "memory");
          asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t4][t5 + 5][v_origin]) : "memory");
          asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t4][t5 + 6][v_origin]) : "memory");
          asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t4][t5 + 7][v_origin]) : "memory");
          asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t4][t5 + 8][v_origin]) : "memory");
          asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t4][t5 + 9][v_origin]) : "memory");
          asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t4][t5 + 10][v_origin]) : "memory");
          asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t4][t5 + 11][v_origin]) : "memory");
          asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t4][t5 + 12][v_origin]) : "memory");
          asm volatile("vse32.v v26, (%0)" :  : "r"(&O[t4][t5 + 13][v_origin]) : "memory");
        }
      }
      for(;t5 <= 63;t5++) {
        for(v_origin=0;v_origin<=256;v_origin+=32) {
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
        }
      }
    }
  }
}
