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
      for(t7 = 0;t7 <= (31 - 8);t7 += 9) {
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
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=192) {
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v0, v28, v27" :  :  : "v0");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v29, v27" :  :  : "v1");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v2, v28, v27" :  :  : "v2");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v3, v29, v27" :  :  : "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v4, v28, v27" :  :  : "v4");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v5, v29, v27" :  :  : "v5");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v6, v28, v27" :  :  : "v6");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v7, v29, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 8][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v28, v27" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v0, v29, v27" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v1, v28, v27" :  :  : "v1");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v2, v29, v27" :  :  : "v2");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v3, v28, v27" :  :  : "v3");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v4, v29, v27" :  :  : "v4");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v5, v28, v27" :  :  : "v5");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v6, v29, v27" :  :  : "v6");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v7, v28, v27" :  :  : "v7");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 8][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v8, v29, v27" :  :  : "v8");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v27", "memory");
                asm volatile("vfmacc.vv v9, v28, v27" :  :  : "v9");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v10, v29, v27" :  :  : "v10");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v11, v28, v27" :  :  : "v11");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v12, v29, v27" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v13, v28, v27" :  :  : "v13");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v14, v29, v27" :  :  : "v14");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v15, v28, v27" :  :  : "v15");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 7][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v16, v29, v27" :  :  : "v16");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 8][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v17, v28, v27" :  :  : "v17");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v27", "memory");
                asm volatile("vfmacc.vv v9, v29, v27" :  :  : "v9");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v10, v28, v27" :  :  : "v10");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v11, v29, v27" :  :  : "v11");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v12, v28, v27" :  :  : "v12");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v13, v29, v27" :  :  : "v13");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v28, v27" :  :  : "v14");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v15, v29, v27" :  :  : "v15");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 7][((18 * t8) + t9) + (v_origin + 64)]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v28, v27" :  :  : "v16");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 8][((18 * t8) + t9) + (v_origin + 64)]) : "v29", "memory");
                asm volatile("vfmacc.vv v17, v29, v27" :  :  : "v17");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v27", "memory");
                asm volatile("vfmacc.vv v18, v28, v27" :  :  : "v18");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v19, v29, v27" :  :  : "v19");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v20, v28, v27" :  :  : "v20");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v21, v29, v27" :  :  : "v21");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v22, v28, v27" :  :  : "v22");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v23, v29, v27" :  :  : "v23");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v24, v28, v27" :  :  : "v24");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 7][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v25, v29, v27" :  :  : "v25");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 8][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v26, v28, v27" :  :  : "v26");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v27", "memory");
                asm volatile("vfmacc.vv v18, v29, v27" :  :  : "v18");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v19, v28, v27" :  :  : "v19");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v20, v29, v27" :  :  : "v20");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v21, v28, v27" :  :  : "v21");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v22, v29, v27" :  :  : "v22");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v23, v28, v27" :  :  : "v23");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v24, v29, v27" :  :  : "v24");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 7][((18 * t8) + t9) + (v_origin + 128)]) : "v28", "memory");
                asm volatile("vfmacc.vv v25, v28, v27" :  :  : "v25");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 8][((18 * t8) + t9) + (v_origin + 128)]) : "v29", "memory");
                asm volatile("vfmacc.vv v26, v29, v27" :  :  : "v26");
              }
              v_origin=192;
              {
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v0, v28, v27" :  :  : "v0");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v1, v29, v27" :  :  : "v1");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v2, v28, v27" :  :  : "v2");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v3, v29, v27" :  :  : "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v4, v28, v27" :  :  : "v4");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v5, v29, v27" :  :  : "v5");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v6, v28, v27" :  :  : "v6");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v7, v29, v27" :  :  : "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 8][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v8, v28, v27" :  :  : "v8");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v0, v29, v27" :  :  : "v0");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v1, v28, v27" :  :  : "v1");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v2, v29, v27" :  :  : "v2");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v3, v28, v27" :  :  : "v3");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v4, v29, v27" :  :  : "v4");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v5, v28, v27" :  :  : "v5");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v6, v29, v27" :  :  : "v6");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v7, v28, v27" :  :  : "v7");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 8][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v8, v29, v27" :  :  : "v8");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v9, v28, v27" :  :  : "v9");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 1][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v10, v29, v27" :  :  : "v10");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 2][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v11, v28, v27" :  :  : "v11");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 3][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v12, v29, v27" :  :  : "v12");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 4][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v13, v28, v27" :  :  : "v13");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 5][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v14, v29, v27" :  :  : "v14");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 6][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v15, v28, v27" :  :  : "v15");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10][t7 + 7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v16, v29, v27" :  :  : "v16");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7 + 8][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v17, v28, v27" :  :  : "v17");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vle32.v v27, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v27", "memory");
                asm volatile("vfmacc.vv v9, v29, v27" :  :  : "v9");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 1][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v10, v28, v27" :  :  : "v10");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 2][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v11, v29, v27" :  :  : "v11");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 3][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v12, v28, v27" :  :  : "v12");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 4][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v13, v29, v27" :  :  : "v13");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 5][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v14, v28, v27" :  :  : "v14");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 6][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v15, v29, v27" :  :  : "v15");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10 + 1][t7 + 7][((18 * t8) + t9) + v_origin]) : "v28", "memory");
                asm volatile("vfmacc.vv v16, v28, v27" :  :  : "v16");
                asm volatile("vle32.v v29, (%0)" :  : "r"(&I[t10 + 1][t7 + 8][((18 * t8) + t9) + v_origin]) : "v29", "memory");
                asm volatile("vfmacc.vv v17, v29, v27" :  :  : "v17");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v28, zero" :  :  : "v28");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v29, v0, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_0_0) :  : "v29");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v29, v9, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_0_1) :  : "v29");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v29, v18, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_0_2) :  : "v29");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
            float sum_1=0.0f;
            float reduced_1_0;
            asm volatile("vfredusum.vs v29, v1, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_1_0) :  : "v29");
            sum_1+=reduced_1_0;
            float reduced_1_1;
            asm volatile("vfredusum.vs v29, v10, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_1_1) :  : "v29");
            sum_1+=reduced_1_1;
            float reduced_1_2;
            asm volatile("vfredusum.vs v29, v19, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_1_2) :  : "v29");
            sum_1+=reduced_1_2;
            O[t6][t7 + 1][t8][t9]=(t5 == 0) ? sum_1 : O[t6][t7 + 1][t8][t9]+sum_1;
            float sum_2=0.0f;
            float reduced_2_0;
            asm volatile("vfredusum.vs v29, v2, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_2_0) :  : "v29");
            sum_2+=reduced_2_0;
            float reduced_2_1;
            asm volatile("vfredusum.vs v29, v11, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_2_1) :  : "v29");
            sum_2+=reduced_2_1;
            float reduced_2_2;
            asm volatile("vfredusum.vs v29, v20, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_2_2) :  : "v29");
            sum_2+=reduced_2_2;
            O[t6][t7 + 2][t8][t9]=(t5 == 0) ? sum_2 : O[t6][t7 + 2][t8][t9]+sum_2;
            float sum_3=0.0f;
            float reduced_3_0;
            asm volatile("vfredusum.vs v29, v3, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_3_0) :  : "v29");
            sum_3+=reduced_3_0;
            float reduced_3_1;
            asm volatile("vfredusum.vs v29, v12, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_3_1) :  : "v29");
            sum_3+=reduced_3_1;
            float reduced_3_2;
            asm volatile("vfredusum.vs v29, v21, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_3_2) :  : "v29");
            sum_3+=reduced_3_2;
            O[t6][t7 + 3][t8][t9]=(t5 == 0) ? sum_3 : O[t6][t7 + 3][t8][t9]+sum_3;
            float sum_4=0.0f;
            float reduced_4_0;
            asm volatile("vfredusum.vs v29, v4, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_4_0) :  : "v29");
            sum_4+=reduced_4_0;
            float reduced_4_1;
            asm volatile("vfredusum.vs v29, v13, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_4_1) :  : "v29");
            sum_4+=reduced_4_1;
            float reduced_4_2;
            asm volatile("vfredusum.vs v29, v22, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_4_2) :  : "v29");
            sum_4+=reduced_4_2;
            O[t6][t7 + 4][t8][t9]=(t5 == 0) ? sum_4 : O[t6][t7 + 4][t8][t9]+sum_4;
            float sum_5=0.0f;
            float reduced_5_0;
            asm volatile("vfredusum.vs v29, v5, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_5_0) :  : "v29");
            sum_5+=reduced_5_0;
            float reduced_5_1;
            asm volatile("vfredusum.vs v29, v14, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_5_1) :  : "v29");
            sum_5+=reduced_5_1;
            float reduced_5_2;
            asm volatile("vfredusum.vs v29, v23, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_5_2) :  : "v29");
            sum_5+=reduced_5_2;
            O[t6][t7 + 5][t8][t9]=(t5 == 0) ? sum_5 : O[t6][t7 + 5][t8][t9]+sum_5;
            float sum_6=0.0f;
            float reduced_6_0;
            asm volatile("vfredusum.vs v29, v6, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_6_0) :  : "v29");
            sum_6+=reduced_6_0;
            float reduced_6_1;
            asm volatile("vfredusum.vs v29, v15, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_6_1) :  : "v29");
            sum_6+=reduced_6_1;
            float reduced_6_2;
            asm volatile("vfredusum.vs v29, v24, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_6_2) :  : "v29");
            sum_6+=reduced_6_2;
            O[t6][t7 + 6][t8][t9]=(t5 == 0) ? sum_6 : O[t6][t7 + 6][t8][t9]+sum_6;
            float sum_7=0.0f;
            float reduced_7_0;
            asm volatile("vfredusum.vs v29, v7, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_7_0) :  : "v29");
            sum_7+=reduced_7_0;
            float reduced_7_1;
            asm volatile("vfredusum.vs v29, v16, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_7_1) :  : "v29");
            sum_7+=reduced_7_1;
            float reduced_7_2;
            asm volatile("vfredusum.vs v29, v25, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_7_2) :  : "v29");
            sum_7+=reduced_7_2;
            O[t6][t7 + 7][t8][t9]=(t5 == 0) ? sum_7 : O[t6][t7 + 7][t8][t9]+sum_7;
            float sum_8=0.0f;
            float reduced_8_0;
            asm volatile("vfredusum.vs v29, v8, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_8_0) :  : "v29");
            sum_8+=reduced_8_0;
            float reduced_8_1;
            asm volatile("vfredusum.vs v29, v17, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_8_1) :  : "v29");
            sum_8+=reduced_8_1;
            float reduced_8_2;
            asm volatile("vfredusum.vs v29, v26, v28\n\tvfmv.f.s %0, v29" : "=f"(reduced_8_2) :  : "v29");
            sum_8+=reduced_8_2;
            O[t6][t7 + 8][t8][t9]=(t5 == 0) ? sum_8 : O[t6][t7 + 8][t8][t9]+sum_8;
          }
        }
      }
      for(;t7 <= 31;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
            asm volatile("vmv.v.i v0, 0" :  :  : "v0");
            asm volatile("vmv.v.i v1, 0" :  :  : "v1");
            asm volatile("vmv.v.i v2, 0" :  :  : "v2");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=192) {
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v4, v3" :  :  : "v0");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v5, v3" :  :  : "v0");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v4", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v3", "memory");
                asm volatile("vfmacc.vv v1, v4, v3" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 64)]) : "v5", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v3", "memory");
                asm volatile("vfmacc.vv v1, v5, v3" :  :  : "v1");
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v4", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v3", "memory");
                asm volatile("vfmacc.vv v2, v4, v3" :  :  : "v2");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + (v_origin + 128)]) : "v5", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v3", "memory");
                asm volatile("vfmacc.vv v2, v5, v3" :  :  : "v2");
              }
              v_origin=192;
              {
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v4, v3" :  :  : "v0");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v0, v5, v3" :  :  : "v0");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(32)) : "memory");
            for(t10 = 16 * t5;t10 <= (((16 * t5) + 15) - 1);t10 += 2) {
              v_origin=256;
              {
                asm volatile("vle32.v v4, (%0)" :  : "r"(&I[t10][t7][((18 * t8) + t9) + v_origin]) : "v4", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v1, v4, v3" :  :  : "v1");
                asm volatile("vle32.v v5, (%0)" :  : "r"(&I[t10 + 1][t7][((18 * t8) + t9) + v_origin]) : "v5", "memory");
                asm volatile("vle32.v v3, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v3", "memory");
                asm volatile("vfmacc.vv v1, v5, v3" :  :  : "v1");
              }
            }
            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
            asm volatile("vmv.s.x v4, zero" :  :  : "v4");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v5, v0, v4\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_0) :  : "v5");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v5, v1, v4\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_1) :  : "v5");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v5, v2, v4\n\tvfmv.f.s %0, v5" : "=f"(reduced_0_2) :  : "v5");
            sum_0+=reduced_0_2;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
