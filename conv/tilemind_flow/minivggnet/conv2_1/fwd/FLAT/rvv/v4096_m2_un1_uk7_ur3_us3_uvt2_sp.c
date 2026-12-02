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
    for(t4 = 16 * t1;t4 <= ((16 * t1) + 15);t4++) {
      for(t5 = 0;t5 <= (63 - 6);t5 += 7) {
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
        v_origin=0;
        {
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1");
          asm volatile("vfmv.v.f v2, %0" :  : "f"(bias[t5 + 1]) : "v2", "v3");
          asm volatile("vfmv.v.f v4, %0" :  : "f"(bias[t5 + 2]) : "v4", "v5");
          asm volatile("vfmv.v.f v6, %0" :  : "f"(bias[t5 + 3]) : "v6", "v7");
          asm volatile("vfmv.v.f v8, %0" :  : "f"(bias[t5 + 4]) : "v8", "v9");
          asm volatile("vfmv.v.f v10, %0" :  : "f"(bias[t5 + 5]) : "v10", "v11");
          asm volatile("vfmv.v.f v12, %0" :  : "f"(bias[t5 + 6]) : "v12", "v13");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v16", "v17", "memory");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 1) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 2) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][2]) : "v12", "v13");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
          asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t4][t5 + 2][v_origin]) : "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t4][t5 + 3][v_origin]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4][t5 + 4][v_origin]) : "memory");
          asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t4][t5 + 5][v_origin]) : "memory");
          asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t4][t5 + 6][v_origin]) : "memory");
        }
        v_origin=256;
        {
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
          asm volatile("vfmv.v.f v0, %0" :  : "f"(bias[t5]) : "v0", "v1");
          asm volatile("vfmv.v.f v2, %0" :  : "f"(bias[t5 + 1]) : "v2", "v3");
          asm volatile("vfmv.v.f v4, %0" :  : "f"(bias[t5 + 2]) : "v4", "v5");
          asm volatile("vfmv.v.f v6, %0" :  : "f"(bias[t5 + 3]) : "v6", "v7");
          asm volatile("vfmv.v.f v8, %0" :  : "f"(bias[t5 + 4]) : "v8", "v9");
          asm volatile("vfmv.v.f v10, %0" :  : "f"(bias[t5 + 5]) : "v10", "v11");
          asm volatile("vfmv.v.f v12, %0" :  : "f"(bias[t5 + 6]) : "v12", "v13");
          for(t6 = 0;t6 <= 31;t6++) {
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((18 * 0) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((18 * 1) + 0) + v_origin]) : "v16", "v17", "memory");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 0) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][0][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][0][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][0][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((18 * 2) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 1) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((18 * 1) + 2) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5 + 2][t6][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5 + 3][t6][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5 + 4][t6][1][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5 + 5][t6][1][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5 + 6][t6][1][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][0]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][0]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][1]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][1]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((18 * 2) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5 + 2][t6][2][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5 + 3][t6][2][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5 + 4][t6][2][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5 + 5][t6][2][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5 + 6][t6][2][2]) : "v12", "v13");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
          asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t4][t5 + 2][v_origin]) : "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t4][t5 + 3][v_origin]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4][t5 + 4][v_origin]) : "memory");
          asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t4][t5 + 5][v_origin]) : "memory");
          asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t4][t5 + 6][v_origin]) : "memory");
        }
      }
      for(;t5 <= 63;t5++) {
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(256)) : "memory");
        v_origin=0;
        {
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
        v_origin=256;
        {
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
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
