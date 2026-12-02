#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][32][1158];
extern float W[3][32][3][3];
extern float O[32][3][1088];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9;
  long v_origin; size_t vl;
  for(t3 = 0;t3 <= 3;t3++) {
    for(t4 = 0;t4 <= 31;t4++) {
      for(t5 = 0;t5 <= (2 - 1);t5 += 2) {
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
        for(v_origin=0;v_origin<=0;v_origin+=896) {
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" :  :  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13");
            asm volatile("vmv.v.i v14, 0" :  :  : "v14", "v15");
            asm volatile("vmv.v.i v16, 0" :  :  : "v16", "v17");
            asm volatile("vmv.v.i v18, 0" :  :  : "v18", "v19");
            asm volatile("vmv.v.i v20, 0" :  :  : "v20", "v21");
            asm volatile("vmv.v.i v22, 0" :  :  : "v22", "v23");
            asm volatile("vmv.v.i v24, 0" :  :  : "v24", "v25");
            asm volatile("vmv.v.i v26, 0" :  :  : "v26", "v27");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t4][t5][v_origin + 128]) : "v4", "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 128]) : "v6", "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t4][t5][v_origin + 256]) : "v8", "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 256]) : "v10", "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t4][t5][v_origin + 384]) : "v12", "v13", "memory");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 384]) : "v14", "v15", "memory");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&O[t4][t5][v_origin + 512]) : "v16", "v17", "memory");
            asm volatile("vle32.v v18, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 512]) : "v18", "v19", "memory");
            asm volatile("vle32.v v20, (%0)" :  : "r"(&O[t4][t5][v_origin + 640]) : "v20", "v21", "memory");
            asm volatile("vle32.v v22, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 640]) : "v22", "v23", "memory");
            asm volatile("vle32.v v24, (%0)" :  : "r"(&O[t4][t5][v_origin + 768]) : "v24", "v25", "memory");
            asm volatile("vle32.v v26, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 768]) : "v26", "v27", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v0, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v0, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 128)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v4", "v5");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 128)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v6", "v7");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 128)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 128)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v4", "v5");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 128)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v6", "v7");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 128)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 128)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v4, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v6", "v7");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 128)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 128)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v4, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v6, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v6", "v7");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 256)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v8", "v9");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 256)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v10", "v11");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 256)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 256)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v8", "v9");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 256)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v10", "v11");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 256)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 256)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v8, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v10", "v11");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 256)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 256)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v8, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v10, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v10", "v11");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 384)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v12", "v13");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 384)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v14", "v15");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 384)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v14", "v15");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 384)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v12", "v13");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 384)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v14", "v15");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 384)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v14", "v15");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 384)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v12, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v14", "v15");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 384)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v14", "v15");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 384)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v12, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v14, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v14", "v15");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 512)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v16", "v17");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 512)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v18", "v19");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 512)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v18", "v19");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 512)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v18", "v19");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v16", "v17");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 512)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v18", "v19");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 512)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v18", "v19");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 512)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v16, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v18", "v19");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v18", "v19");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 512)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v18", "v19");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 512)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v16, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v16", "v17");
            asm volatile("vfmacc.vf v18, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v18", "v19");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 640)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v20", "v21");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 640)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v22", "v23");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 640)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v22", "v23");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 640)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v22", "v23");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v20", "v21");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 640)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v22", "v23");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 640)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v22", "v23");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 640)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v20, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v22", "v23");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v22", "v23");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 640)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v22", "v23");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 640)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v20, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v20", "v21");
            asm volatile("vfmacc.vf v22, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v22", "v23");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 768)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][0][0]) : "v24", "v25");
            asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 768)]) : "v30", "v31", "memory");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][0][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 768)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][0][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][0][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 768)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][0][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][0][2]) : "v26", "v27");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5][t6][1][0]) : "v24", "v25");
            asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 768)]) : "v28", "v29", "memory");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 1][t6][1][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 768)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5][t6][1][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 1][t6][1][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v30, v30, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 768)]+vl-1)) : "v30", "v31");
            asm volatile("vfmacc.vf v24, %0, v30" :  : "f"(W[t5][t6][1][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v30" :  : "f"(W[t5 + 1][t6][1][2]) : "v26", "v27");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][2][0]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][2][0]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 768)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][2][1]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][2][1]) : "v26", "v27");
            asm volatile("vfslide1down.vf v28, v28, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 768)]+vl-1)) : "v28", "v29");
            asm volatile("vfmacc.vf v24, %0, v28" :  : "f"(W[t5][t6][2][2]) : "v24", "v25");
            asm volatile("vfmacc.vf v26, %0, v28" :  : "f"(W[t5 + 1][t6][2][2]) : "v26", "v27");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
          asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t4][t5][v_origin + 128]) : "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 128]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4][t5][v_origin + 256]) : "memory");
          asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 256]) : "memory");
          asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t4][t5][v_origin + 384]) : "memory");
          asm volatile("vse32.v v14, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 384]) : "memory");
          asm volatile("vse32.v v16, (%0)" :  : "r"(&O[t4][t5][v_origin + 512]) : "memory");
          asm volatile("vse32.v v18, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 512]) : "memory");
          asm volatile("vse32.v v20, (%0)" :  : "r"(&O[t4][t5][v_origin + 640]) : "memory");
          asm volatile("vse32.v v22, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 640]) : "memory");
          asm volatile("vse32.v v24, (%0)" :  : "r"(&O[t4][t5][v_origin + 768]) : "memory");
          asm volatile("vse32.v v26, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin + 768]) : "memory");
        }
        v_origin=896;
        {
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "v2", "v3", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v6", "v7", "memory");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
        }
        v_origin=1024;
        {
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "v2", "v3", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v6, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v6", "v7", "memory");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v6, v6, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v6", "v7");
            asm volatile("vfmacc.vf v0, %0, v6" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v6" :  : "f"(W[t5 + 1][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v2, %0, v4" :  : "f"(W[t5 + 1][t6][2][2]) : "v2", "v3");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5 + 1][v_origin]) : "memory");
        }
      }
      for(;t5 <= 2;t5++) {
        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(128)) : "memory");
        for(v_origin=0;v_origin<=0;v_origin+=896) {
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" :  :  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" :  :  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" :  :  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" :  :  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" :  :  : "v12", "v13");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&O[t4][t5][v_origin + 128]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&O[t4][t5][v_origin + 256]) : "v4", "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :  : "r"(&O[t4][t5][v_origin + 384]) : "v6", "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :  : "r"(&O[t4][t5][v_origin + 512]) : "v8", "v9", "memory");
            asm volatile("vle32.v v10, (%0)" :  : "r"(&O[t4][t5][v_origin + 640]) : "v10", "v11", "memory");
            asm volatile("vle32.v v12, (%0)" :  : "r"(&O[t4][t5][v_origin + 768]) : "v12", "v13", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v0, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v0, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 128)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v2", "v3");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 128)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 128)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 128)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v2", "v3");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 128)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 128)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 128)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v2, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v2", "v3");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v2", "v3");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 128)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v2", "v3");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 128)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v2, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v2", "v3");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 256)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v4", "v5");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 256)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 256)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v4", "v5");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 256)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v4", "v5");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 256)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 256)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v4", "v5");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 256)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v4, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v4", "v5");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v4", "v5");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 256)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v4", "v5");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 256)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v4, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v4", "v5");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 384)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v6", "v7");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 384)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 384)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 384)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v6", "v7");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 384)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 384)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 384)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v6, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v6", "v7");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v6", "v7");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 384)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v6", "v7");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 384)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v6, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v6", "v7");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 512)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v8", "v9");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 512)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 512)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v8", "v9");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 512)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v8", "v9");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 512)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 512)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v8", "v9");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 512)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v8, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v8", "v9");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v8", "v9");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 512)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v8", "v9");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 512)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v8, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v8", "v9");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 640)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v10", "v11");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 640)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 640)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 640)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v10", "v11");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 640)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 640)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 640)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v10, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v10", "v11");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v10", "v11");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 640)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v10", "v11");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 640)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v10, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v10", "v11");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + (v_origin + 768)]) : "v14", "v15", "memory");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][0][0]) : "v12", "v13");
            asm volatile("vle32.v v16, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + (v_origin + 768)]) : "v16", "v17", "memory");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + (v_origin + 768)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][0][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + (v_origin + 768)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][0][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5][t6][1][0]) : "v12", "v13");
            asm volatile("vle32.v v14, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + (v_origin + 768)]) : "v14", "v15", "memory");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + (v_origin + 768)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5][t6][1][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v16, v16, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + (v_origin + 768)]+vl-1)) : "v16", "v17");
            asm volatile("vfmacc.vf v12, %0, v16" :  : "f"(W[t5][t6][1][2]) : "v12", "v13");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][2][0]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + (v_origin + 768)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][2][1]) : "v12", "v13");
            asm volatile("vfslide1down.vf v14, v14, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + (v_origin + 768)]+vl-1)) : "v14", "v15");
            asm volatile("vfmacc.vf v12, %0, v14" :  : "f"(W[t5][t6][2][2]) : "v12", "v13");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
          asm volatile("vse32.v v2, (%0)" :  : "r"(&O[t4][t5][v_origin + 128]) : "memory");
          asm volatile("vse32.v v4, (%0)" :  : "r"(&O[t4][t5][v_origin + 256]) : "memory");
          asm volatile("vse32.v v6, (%0)" :  : "r"(&O[t4][t5][v_origin + 384]) : "memory");
          asm volatile("vse32.v v8, (%0)" :  : "r"(&O[t4][t5][v_origin + 512]) : "memory");
          asm volatile("vse32.v v10, (%0)" :  : "r"(&O[t4][t5][v_origin + 640]) : "memory");
          asm volatile("vse32.v v12, (%0)" :  : "r"(&O[t4][t5][v_origin + 768]) : "memory");
        }
        v_origin=896;
        {
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
        }
        v_origin=1024;
        {
          asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
          if(t3 == 0) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0", "v1");
          } else {
            asm volatile("vle32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "v0", "v1", "memory");
          }
          for(t6 = 8 * t3;t6 <= ((8 * t3) + 7);t6++) {
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((34 * 0) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][0]) : "v0", "v1");
            asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t4][t6][((34 * 1) + 0) + v_origin]) : "v4", "v5", "memory");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 0) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][0][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][0]) : "v0", "v1");
            asm volatile("vle32.v v2, (%0)" :  : "r"(&I[t4][t6][((34 * 2) + 0) + v_origin]) : "v2", "v3", "memory");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 1) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v4, v4, %0" :  : "f"(*(&I[t4][t6][((34 * 1) + 2) + v_origin]+vl-1)) : "v4", "v5");
            asm volatile("vfmacc.vf v0, %0, v4" :  : "f"(W[t5][t6][1][2]) : "v0", "v1");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][0]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 1) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][1]) : "v0", "v1");
            asm volatile("vfslide1down.vf v2, v2, %0" :  : "f"(*(&I[t4][t6][((34 * 2) + 2) + v_origin]+vl-1)) : "v2", "v3");
            asm volatile("vfmacc.vf v0, %0, v2" :  : "f"(W[t5][t6][2][2]) : "v0", "v1");
          }
          asm volatile("vse32.v v0, (%0)" :  : "r"(&O[t4][t5][v_origin]) : "memory");
        }
      }
    }
  }
}
