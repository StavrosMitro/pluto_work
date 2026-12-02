#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= 2;t7++) {
        for(t8 = 0;t8 <= 2;t8++) {
          for(t9 = 0;t9 <= 2;t9++) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=832) {
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v0, v28, v26" :  :  : "v0", "v1");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v0, v30, v26" :  :  : "v0", "v1");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v2, v28, v26" :  :  : "v2", "v3");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v2, v30, v26" :  :  : "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v4, v28, v26" :  :  : "v4", "v5");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v4, v30, v26" :  :  : "v4", "v5");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v26" :  :  : "v6", "v7");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6", "v7");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v8, v28, v26" :  :  : "v8", "v9");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v8, v30, v26" :  :  : "v8", "v9");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 320)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 320]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v10, v28, v26" :  :  : "v10", "v11");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 320)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 320]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v10, v30, v26" :  :  : "v10", "v11");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 384]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v12, v28, v26" :  :  : "v12", "v13");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 384]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v12, v30, v26" :  :  : "v12", "v13");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 448)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 448]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v14, v28, v26" :  :  : "v14", "v15");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 448)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 448]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v14, v30, v26" :  :  : "v14", "v15");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 512]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v16, v28, v26" :  :  : "v16", "v17");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 512]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v16, v30, v26" :  :  : "v16", "v17");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 576)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 576]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v18, v28, v26" :  :  : "v18", "v19");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 576)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 576]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v18, v30, v26" :  :  : "v18", "v19");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 640]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v20, v28, v26" :  :  : "v20", "v21");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 640]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v20, v30, v26" :  :  : "v20", "v21");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 704)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 704]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v22, v28, v26" :  :  : "v22", "v23");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 704)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 704]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v22, v30, v26" :  :  : "v22", "v23");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 768]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v24, v28, v26" :  :  : "v24", "v25");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 768]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v24, v30, v26" :  :  : "v24", "v25");
              }
              v_origin=832;
              {
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v0, v28, v26" :  :  : "v0", "v1");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v0, v30, v26" :  :  : "v0", "v1");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v2, v28, v26" :  :  : "v2", "v3");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v2, v30, v26" :  :  : "v2", "v3");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v4, v28, v26" :  :  : "v4", "v5");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v4, v30, v26" :  :  : "v4", "v5");
                asm volatile("vle32.v v28, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v28", "v29", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v6, v28, v26" :  :  : "v6", "v7");
                asm volatile("vle32.v v30, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v30", "v31", "memory");
                asm volatile("vle32.v v26, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v26", "v27", "memory");
                asm volatile("vfmacc.vv v6, v30, v26" :  :  : "v6", "v7");
              }
            }
            asm volatile("vmv.s.x v28, zero" :  :  : "v28", "v29");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v30, v0, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_0) :  : "v30", "v31");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v30, v2, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_1) :  : "v30", "v31");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v30, v4, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_2) :  : "v30", "v31");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v30, v6, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_3) :  : "v30", "v31");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v30, v8, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_4) :  : "v30", "v31");
            sum_0+=reduced_0_4;
            float reduced_0_5;
            asm volatile("vfredusum.vs v30, v10, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_5) :  : "v30", "v31");
            sum_0+=reduced_0_5;
            float reduced_0_6;
            asm volatile("vfredusum.vs v30, v12, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_6) :  : "v30", "v31");
            sum_0+=reduced_0_6;
            float reduced_0_7;
            asm volatile("vfredusum.vs v30, v14, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_7) :  : "v30", "v31");
            sum_0+=reduced_0_7;
            float reduced_0_8;
            asm volatile("vfredusum.vs v30, v16, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_8) :  : "v30", "v31");
            sum_0+=reduced_0_8;
            float reduced_0_9;
            asm volatile("vfredusum.vs v30, v18, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_9) :  : "v30", "v31");
            sum_0+=reduced_0_9;
            float reduced_0_10;
            asm volatile("vfredusum.vs v30, v20, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_10) :  : "v30", "v31");
            sum_0+=reduced_0_10;
            float reduced_0_11;
            asm volatile("vfredusum.vs v30, v22, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_11) :  : "v30", "v31");
            sum_0+=reduced_0_11;
            float reduced_0_12;
            asm volatile("vfredusum.vs v30, v24, v28\n\tvfmv.f.s %0, v30" : "=f"(reduced_0_12) :  : "v30", "v31");
            sum_0+=reduced_0_12;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
