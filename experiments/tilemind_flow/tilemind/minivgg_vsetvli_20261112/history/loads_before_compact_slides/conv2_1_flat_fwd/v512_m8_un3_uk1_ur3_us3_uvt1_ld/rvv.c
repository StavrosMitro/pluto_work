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
  for(t1 = 0;t1 <= 1;t1++) {
    for(t4 = 16 * t1;t4 <= (((16 * t1) + 15) - 2);t4 += 3) {
      for(t5 = 0;t5 <= 63;t5++) {
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
        for(v_origin=0;v_origin<=128;v_origin+=128) {
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          asm volatile("vfmv.v.f v8, %0" :  : "f"(bias[t5]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
          asm volatile("vfmv.v.f v16, %0" :  : "f"(bias[t5]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4 + 1][t5][v_origin]) : "memory");
          asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t4 + 2][t5][v_origin]) : "memory");
        }
        v_origin=256;
        {
          asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          asm volatile("vfmv.v.f v8, %0" :  : "f"(bias[t5]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
          asm volatile("vfmv.v.f v16, %0" :  : "f"(bias[t5]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 0) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][0][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 1) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][1][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 0) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][0]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 1) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][1]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v0, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 1][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v8, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&I[t4 + 2][t6][((18 * 2) + 2) + v_origin]) : "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31", "memory");
            asm volatile("vfmacc.vf v16, %0, v24" :  : "f"(W[t5][t6][2][2]) : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4 + 1][t5][v_origin]) : "memory");
          asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t4 + 2][t5][v_origin]) : "memory");
        }
      }
    }
    for(;t4 <= ((16 * t1) + 15);t4++) {
      for(t5 = 0;t5 <= 63;t5++) {
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
        for(v_origin=0;v_origin<=128;v_origin+=128) {
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
        }
        v_origin=256;
        {
          asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][0][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][1][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][0]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 1) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][1]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 2) + v_origin]) : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v8" :  : "f"(W[t5][t6][2][2]) : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
        }
      }
    }
  }
}
