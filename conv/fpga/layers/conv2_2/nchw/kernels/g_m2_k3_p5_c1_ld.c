// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "../dse.h"
#if K != 64 || C != 64 || P != 16
#error "wrong convolution shape"
#endif
// LMUL=2 Uk=3 Up=5 Uc=1 input=loads: 15 sums in v0..v28, inputs from v30
void dse_g_m2_k3_p5_c1_ld(void)
{
  int k, oj, c;
  long lbv;
  size_t avl, vl;
  for (k = 0; k + 3 <= K; k += 3) {
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m2, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v6, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v8, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v10, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v12, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v14, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v16, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v18, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v20, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v22, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v24, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v26, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v28, %0" :: "f"(bias[k + 2]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v30" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v30" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v20, %0, v30" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 3][lbv]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 3][lbv + 1]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 3][lbv + 2]));
          asm volatile("vfmacc.vf v2, %0, v30" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v12, %0, v30" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v22, %0, v30" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 4][lbv]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 4][lbv + 1]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 4][lbv + 2]));
          asm volatile("vfmacc.vf v4, %0, v30" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v14, %0, v30" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v24, %0, v30" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 5][lbv]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 5][lbv + 1]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 5][lbv + 2]));
          asm volatile("vfmacc.vf v6, %0, v30" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v16, %0, v30" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v26, %0, v30" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 6][lbv]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 6][lbv + 1]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vle" SEWS ".v v30, (%0)" :: "r"(&I[0][c][oj + 6][lbv + 2]));
          asm volatile("vfmacc.vf v8, %0, v30" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v18, %0, v30" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v28, %0, v30" :: "f"(W[k + 2][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&O[0][k][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v6, (%0)" :: "r"(&O[0][k][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v8, (%0)" :: "r"(&O[0][k][oj + 4][lbv]));
        asm volatile("vse" SEWS ".v v10, (%0)" :: "r"(&O[0][k + 1][oj][lbv]));
        asm volatile("vse" SEWS ".v v12, (%0)" :: "r"(&O[0][k + 1][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v14, (%0)" :: "r"(&O[0][k + 1][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v16, (%0)" :: "r"(&O[0][k + 1][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v18, (%0)" :: "r"(&O[0][k + 1][oj + 4][lbv]));
        asm volatile("vse" SEWS ".v v20, (%0)" :: "r"(&O[0][k + 2][oj][lbv]));
        asm volatile("vse" SEWS ".v v22, (%0)" :: "r"(&O[0][k + 2][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v24, (%0)" :: "r"(&O[0][k + 2][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v26, (%0)" :: "r"(&O[0][k + 2][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v28, (%0)" :: "r"(&O[0][k + 2][oj + 4][lbv]));
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m2, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k + 2]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k + 2][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k + 1][oj][lbv]));
        asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&O[0][k + 2][oj][lbv]));
      }
    }
  }
  for (; k < K; k++) { // the last K % 3 channels, one at a time
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m2, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v6, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v8, %0" :: "f"(bias[k]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v10" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 3][lbv]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 3][lbv + 1]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 3][lbv + 2]));
          asm volatile("vfmacc.vf v2, %0, v10" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 4][lbv]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 4][lbv + 1]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 4][lbv + 2]));
          asm volatile("vfmacc.vf v4, %0, v10" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 5][lbv]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][2][0]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][1][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 5][lbv + 1]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][1][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 5][lbv + 2]));
          asm volatile("vfmacc.vf v6, %0, v10" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][1][2]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 6][lbv]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][2][0]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 6][lbv + 1]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][2][1]));
          asm volatile("vle" SEWS ".v v10, (%0)" :: "r"(&I[0][c][oj + 6][lbv + 2]));
          asm volatile("vfmacc.vf v8, %0, v10" :: "f"(W[k][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&O[0][k][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v6, (%0)" :: "r"(&O[0][k][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v8, (%0)" :: "r"(&O[0][k][oj + 4][lbv]));
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m2, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][0][0]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][0][1]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][0][2]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][1][0]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][1][1]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 1][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][1][2]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][2][0]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 1]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][2][1]));
          asm volatile("vle" SEWS ".v v2, (%0)" :: "r"(&I[0][c][oj + 2][lbv + 2]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
      }
    }
  }
}
