// Timing-only derivative of the untiled FLAT dWeights kernel.
// FLAT conv1_2: N=32, C=32, K=32, P=32, Q=32; batch untiled.
// FP32 LMUL=2; Uk=2 Uc=2 Ur=1 Us=3 Un=1; rvv view.

#include <stddef.h>
#include <math.h>
#define ceild(n,d)  (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))
#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))
#define max(x,y)    ((x) > (y)? (x) : (y))
#define min(x,y)    ((x) < (y)? (x) : (y))

extern float I[32][32][(32 +2)*(32 +2)+2];
extern float G[32][32][(32*(32 +2))];
extern float O[32][32][3][3];
void dweight(void);
extern float I[32][32][(32 +2)*(32 +2)+2];
extern float G[32][32][(32*(32 +2))];
extern float O[32][32][3][3];
void dweight(void)
{
  int n, c, k, r, s;
  for (k = 0; k < 32; k++) {
    for (c = 0; c < 32; c++) {
      for (r = 0; r < 3; r++) {
        for (s = 0; s < 3; s++) {
          O[k][c][r][s] = 0.0f;
        }
      }
    }
  }

  size_t vl_acc;
  asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl_acc) : "r"((size_t)((size_t)-1)));
  if (vl_acc > 1088) {
    asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl_acc) : "r"((size_t)(1088)));
  }

  // Fill the scratch m2 group once. Subsequent VL values never exceed vl_acc.
  const unsigned one = 0x3f800000u;
  asm volatile("vmv.v.x v30, %0" :: "r"(one) : "v30", "v31");

    for (k = 0; k <= 30; k += 2) {
      for (c = 0; c <= 30; c += 2) {
        for (r = 0; r <= 2; r++) {
          for (s = 0; s <= 0; s += 3) {
            {
              // 12 sums: v0..v22; I: v24; G: v26, v28; constant input: v30.
              size_t vl;
              vl = vl_acc;
              asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
              asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
              asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
              asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
              asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
              asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
              asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
              asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
              asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
              asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
              asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
              asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
              for (n = 0; n <= 31; n++) {
                {
                  const float *dw_p0 = &G[n][k][0];
                  const float *dw_p1 = &G[n][k + 1][0];
                  const float *dw_p2 = &I[n][c][34 * r + s];
                  asm("" : "+r"(dw_p0));
                  asm("" : "+r"(dw_p1));
                  asm("" : "+r"(dw_p2));
                  for (long lbv = 0; lbv < 1088; lbv += (long)vl) {
                    asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(1088-lbv)));
                    asm volatile("vle32.v v26, (%0)" :: "r"(dw_p0 + lbv) : "v26", "v27", "memory");
                    asm volatile("vle32.v v28, (%0)" :: "r"(dw_p1 + lbv) : "v28", "v29", "memory");
                    asm volatile("vle32.v v24, (%0)" :: "r"(dw_p2 + lbv) : "v24", "v25", "memory");
                    asm volatile("vfmacc.vv v0, v24, v26" ::: "v0", "v1");
                    asm volatile("vfmacc.vv v2, v24, v28" ::: "v2", "v3");
                    asm volatile("vfmacc.vv v8, v30, v26" ::: "v8", "v9");
                    asm volatile("vfmacc.vv v10, v30, v28" ::: "v10", "v11");
                    asm volatile("vfmacc.vv v16, v30, v26" ::: "v16", "v17");
                    asm volatile("vfmacc.vv v18, v30, v28" ::: "v18", "v19");
                    asm volatile("vfmacc.vv v4, v30, v26" ::: "v4", "v5");
                    asm volatile("vfmacc.vv v6, v30, v28" ::: "v6", "v7");
                    asm volatile("vfmacc.vv v12, v30, v26" ::: "v12", "v13");
                    asm volatile("vfmacc.vv v14, v30, v28" ::: "v14", "v15");
                    asm volatile("vfmacc.vv v20, v30, v26" ::: "v20", "v21");
                    asm volatile("vfmacc.vv v22, v30, v28" ::: "v22", "v23");
                  }
                }
              }
              asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"((size_t)(vl_acc)));
              asm volatile("vmv.s.x v24, zero" ::: "v24");
              float dw_sum0;
              asm volatile("vfredusum.vs v26, v0, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum0) :  : "v26");
              O[k][c][r][s] += dw_sum0;
              float dw_sum1;
              asm volatile("vfredusum.vs v26, v2, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum1) :  : "v26");
              O[k + 1][c][r][s] += dw_sum1;
              float dw_sum2;
              asm volatile("vfredusum.vs v26, v4, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum2) :  : "v26");
              O[k][c + 1][r][s] += dw_sum2;
              float dw_sum3;
              asm volatile("vfredusum.vs v26, v6, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum3) :  : "v26");
              O[k + 1][c + 1][r][s] += dw_sum3;
              float dw_sum4;
              asm volatile("vfredusum.vs v26, v8, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum4) :  : "v26");
              O[k][c][r][s + 1] += dw_sum4;
              float dw_sum5;
              asm volatile("vfredusum.vs v26, v10, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum5) :  : "v26");
              O[k + 1][c][r][s + 1] += dw_sum5;
              float dw_sum6;
              asm volatile("vfredusum.vs v26, v12, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum6) :  : "v26");
              O[k][c + 1][r][s + 1] += dw_sum6;
              float dw_sum7;
              asm volatile("vfredusum.vs v26, v14, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum7) :  : "v26");
              O[k + 1][c + 1][r][s + 1] += dw_sum7;
              float dw_sum8;
              asm volatile("vfredusum.vs v26, v16, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum8) :  : "v26");
              O[k][c][r][s + 2] += dw_sum8;
              float dw_sum9;
              asm volatile("vfredusum.vs v26, v18, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum9) :  : "v26");
              O[k + 1][c][r][s + 2] += dw_sum9;
              float dw_sum10;
              asm volatile("vfredusum.vs v26, v20, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum10) :  : "v26");
              O[k][c + 1][r][s + 2] += dw_sum10;
              float dw_sum11;
              asm volatile("vfredusum.vs v26, v22, v24\n\t"
                           "vfmv.f.s %0, v26" : "=f"(dw_sum11) :  : "v26");
              O[k + 1][c + 1][r][s + 2] += dw_sum11;
            }
          }
        }
      }
    }
  
}
