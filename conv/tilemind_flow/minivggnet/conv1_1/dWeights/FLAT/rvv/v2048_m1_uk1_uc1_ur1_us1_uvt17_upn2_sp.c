#include <stddef.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
extern float I[32][3][1158];
extern float W[32][32][1088];
extern float O[32][3][3][3];
void kernel(void) {
  int t1,t2,t3,t4,t5,t6,t7,t8,t9,t10,t11;
  long v_origin; size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"((size_t)(64)) : "memory");
  for(t5 = 0;t5 <= 3;t5++) {
    for(t6 = 0;t6 <= 31;t6++) {
      for(t7 = 0;t7 <= 2;t7++) {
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
            for(t10 = 8 * t5;t10 <= (((8 * t5) + 7) - 1);t10 += 2) {
              for(v_origin=0;v_origin<=0;v_origin+=1088) {
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + v_origin]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v0, v18, v17" :  :  : "v0");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + v_origin]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin]) : "v17", "memory");
                asm volatile("vfmacc.vv v0, v19, v17" :  :  : "v0");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 64]) : "v17", "memory");
                asm volatile("vfmacc.vv v1, v18, v17" :  :  : "v1");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 64)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 64]) : "v17", "memory");
                asm volatile("vfmacc.vv v1, v19, v17" :  :  : "v1");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 128]) : "v17", "memory");
                asm volatile("vfmacc.vv v2, v18, v17" :  :  : "v2");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 128)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 128]) : "v17", "memory");
                asm volatile("vfmacc.vv v2, v19, v17" :  :  : "v2");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 192]) : "v17", "memory");
                asm volatile("vfmacc.vv v3, v18, v17" :  :  : "v3");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 192)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 192]) : "v17", "memory");
                asm volatile("vfmacc.vv v3, v19, v17" :  :  : "v3");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 256]) : "v17", "memory");
                asm volatile("vfmacc.vv v4, v18, v17" :  :  : "v4");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 256)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 256]) : "v17", "memory");
                asm volatile("vfmacc.vv v4, v19, v17" :  :  : "v4");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 320)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 320]) : "v17", "memory");
                asm volatile("vfmacc.vv v5, v18, v17" :  :  : "v5");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 320)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 320]) : "v17", "memory");
                asm volatile("vfmacc.vv v5, v19, v17" :  :  : "v5");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 384]) : "v17", "memory");
                asm volatile("vfmacc.vv v6, v18, v17" :  :  : "v6");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 384)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 384]) : "v17", "memory");
                asm volatile("vfmacc.vv v6, v19, v17" :  :  : "v6");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 448)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 448]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v18, v17" :  :  : "v7");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 448)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 448]) : "v17", "memory");
                asm volatile("vfmacc.vv v7, v19, v17" :  :  : "v7");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 512]) : "v17", "memory");
                asm volatile("vfmacc.vv v8, v18, v17" :  :  : "v8");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 512)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 512]) : "v17", "memory");
                asm volatile("vfmacc.vv v8, v19, v17" :  :  : "v8");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 576)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 576]) : "v17", "memory");
                asm volatile("vfmacc.vv v9, v18, v17" :  :  : "v9");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 576)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 576]) : "v17", "memory");
                asm volatile("vfmacc.vv v9, v19, v17" :  :  : "v9");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 640]) : "v17", "memory");
                asm volatile("vfmacc.vv v10, v18, v17" :  :  : "v10");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 640)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 640]) : "v17", "memory");
                asm volatile("vfmacc.vv v10, v19, v17" :  :  : "v10");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 704)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 704]) : "v17", "memory");
                asm volatile("vfmacc.vv v11, v18, v17" :  :  : "v11");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 704)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 704]) : "v17", "memory");
                asm volatile("vfmacc.vv v11, v19, v17" :  :  : "v11");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 768]) : "v17", "memory");
                asm volatile("vfmacc.vv v12, v18, v17" :  :  : "v12");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 768)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 768]) : "v17", "memory");
                asm volatile("vfmacc.vv v12, v19, v17" :  :  : "v12");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 832)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 832]) : "v17", "memory");
                asm volatile("vfmacc.vv v13, v18, v17" :  :  : "v13");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 832)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 832]) : "v17", "memory");
                asm volatile("vfmacc.vv v13, v19, v17" :  :  : "v13");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 896)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 896]) : "v17", "memory");
                asm volatile("vfmacc.vv v14, v18, v17" :  :  : "v14");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 896)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 896]) : "v17", "memory");
                asm volatile("vfmacc.vv v14, v19, v17" :  :  : "v14");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 960)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 960]) : "v17", "memory");
                asm volatile("vfmacc.vv v15, v18, v17" :  :  : "v15");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 960)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 960]) : "v17", "memory");
                asm volatile("vfmacc.vv v15, v19, v17" :  :  : "v15");
                asm volatile("vle32.v v18, (%0)" :  : "r"(&I[t10][t7][((34 * t8) + t9) + (v_origin + 1024)]) : "v18", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10][t6][v_origin + 1024]) : "v17", "memory");
                asm volatile("vfmacc.vv v16, v18, v17" :  :  : "v16");
                asm volatile("vle32.v v19, (%0)" :  : "r"(&I[t10 + 1][t7][((34 * t8) + t9) + (v_origin + 1024)]) : "v19", "memory");
                asm volatile("vle32.v v17, (%0)" :  : "r"(&W[t10 + 1][t6][v_origin + 1024]) : "v17", "memory");
                asm volatile("vfmacc.vv v16, v19, v17" :  :  : "v16");
              }
            }
            asm volatile("vmv.s.x v18, zero" :  :  : "v18");
            float sum_0=0.0f;
            float reduced_0_0;
            asm volatile("vfredusum.vs v19, v0, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_0) :  : "v19");
            sum_0+=reduced_0_0;
            float reduced_0_1;
            asm volatile("vfredusum.vs v19, v1, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_1) :  : "v19");
            sum_0+=reduced_0_1;
            float reduced_0_2;
            asm volatile("vfredusum.vs v19, v2, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_2) :  : "v19");
            sum_0+=reduced_0_2;
            float reduced_0_3;
            asm volatile("vfredusum.vs v19, v3, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_3) :  : "v19");
            sum_0+=reduced_0_3;
            float reduced_0_4;
            asm volatile("vfredusum.vs v19, v4, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_4) :  : "v19");
            sum_0+=reduced_0_4;
            float reduced_0_5;
            asm volatile("vfredusum.vs v19, v5, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_5) :  : "v19");
            sum_0+=reduced_0_5;
            float reduced_0_6;
            asm volatile("vfredusum.vs v19, v6, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_6) :  : "v19");
            sum_0+=reduced_0_6;
            float reduced_0_7;
            asm volatile("vfredusum.vs v19, v7, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_7) :  : "v19");
            sum_0+=reduced_0_7;
            float reduced_0_8;
            asm volatile("vfredusum.vs v19, v8, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_8) :  : "v19");
            sum_0+=reduced_0_8;
            float reduced_0_9;
            asm volatile("vfredusum.vs v19, v9, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_9) :  : "v19");
            sum_0+=reduced_0_9;
            float reduced_0_10;
            asm volatile("vfredusum.vs v19, v10, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_10) :  : "v19");
            sum_0+=reduced_0_10;
            float reduced_0_11;
            asm volatile("vfredusum.vs v19, v11, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_11) :  : "v19");
            sum_0+=reduced_0_11;
            float reduced_0_12;
            asm volatile("vfredusum.vs v19, v12, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_12) :  : "v19");
            sum_0+=reduced_0_12;
            float reduced_0_13;
            asm volatile("vfredusum.vs v19, v13, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_13) :  : "v19");
            sum_0+=reduced_0_13;
            float reduced_0_14;
            asm volatile("vfredusum.vs v19, v14, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_14) :  : "v19");
            sum_0+=reduced_0_14;
            float reduced_0_15;
            asm volatile("vfredusum.vs v19, v15, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_15) :  : "v19");
            sum_0+=reduced_0_15;
            float reduced_0_16;
            asm volatile("vfredusum.vs v19, v16, v18\n\tvfmv.f.s %0, v19" : "=f"(reduced_0_16) :  : "v19");
            sum_0+=reduced_0_16;
            O[t6][t7][t8][t9]=(t5 == 0) ? sum_0 : O[t6][t7][t8][t9]+sum_0;
          }
        }
      }
    }
  }
}
