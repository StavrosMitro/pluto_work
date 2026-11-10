// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "../dse.h"
#if K != 64 || C != 64 || P != 16
#error "wrong convolution shape"
#endif
// LMUL=1 Uk=3 Up=5 Uc=1 input=slides: 15 sums in v0..v14, inputs from v15
void dse_g_m1_k3_p5_c1_sl(void)
{
  int k, oj, c;
  long lbv;
  size_t avl, vl;
  for (k = 0; k + 3 <= K; k += 3) {
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v1, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v3, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v5, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v6, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v7, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v8, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v9, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v10, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v11, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v12, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v13, %0" :: "f"(bias[k + 2]));
        asm volatile("vfmv.v.f v14, %0" :: "f"(bias[k + 2]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v15, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v15" :: "f"(W[k][c][0][0]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v17, v16, %0" :: "f"(I[0][c][oj][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v18, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v5, %0, v15" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v15" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][1][0]));
          asm volatile("vfslide1down.vf v15, v18, %0" :: "f"(I[0][c][oj + 1][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 1][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v17, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v5, %0, v18" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v15" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v1, %0, v15" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v5, %0, v15" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v6, %0, v15" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v15" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v11, %0, v15" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v15, v17, %0" :: "f"(I[0][c][oj + 2][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 2][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v18, (%0)" :: "r"(&I[0][c][oj + 3][lbv]));
          asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v15" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v1, %0, v15" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v15" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v5, %0, v15" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v6, %0, v15" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v7, %0, v15" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v10, %0, v15" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v11, %0, v15" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v12, %0, v15" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v15, v18, %0" :: "f"(I[0][c][oj + 3][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 3][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v17, (%0)" :: "r"(&I[0][c][oj + 4][lbv]));
          asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v7, %0, v18" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v1, %0, v15" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v15" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v3, %0, v15" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v6, %0, v15" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v7, %0, v15" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v8, %0, v15" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v11, %0, v15" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v12, %0, v15" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v13, %0, v15" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v15, v17, %0" :: "f"(I[0][c][oj + 4][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 4][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v18, (%0)" :: "r"(&I[0][c][oj + 5][lbv]));
          asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v2, %0, v15" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v3, %0, v15" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v4, %0, v15" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v7, %0, v15" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v8, %0, v15" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v9, %0, v15" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v12, %0, v15" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v13, %0, v15" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v14, %0, v15" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v15, v18, %0" :: "f"(I[0][c][oj + 5][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 5][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v17, (%0)" :: "r"(&I[0][c][oj + 6][lbv]));
          asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v9, %0, v18" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v3, %0, v15" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v15" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v8, %0, v15" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v9, %0, v15" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v13, %0, v15" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v14, %0, v15" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[k + 2][c][2][2]));
          asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v15, v17, %0" :: "f"(I[0][c][oj + 6][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v16, v15, %0" :: "f"(I[0][c][oj + 6][(lbv + 1) + (long)vl]));
          asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v4, %0, v15" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v9, %0, v15" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v14, %0, v15" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 2][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v1, (%0)" :: "r"(&O[0][k][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v3, (%0)" :: "r"(&O[0][k][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&O[0][k][oj + 4][lbv]));
        asm volatile("vse" SEWS ".v v5, (%0)" :: "r"(&O[0][k + 1][oj][lbv]));
        asm volatile("vse" SEWS ".v v6, (%0)" :: "r"(&O[0][k + 1][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v7, (%0)" :: "r"(&O[0][k + 1][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v8, (%0)" :: "r"(&O[0][k + 1][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v9, (%0)" :: "r"(&O[0][k + 1][oj + 4][lbv]));
        asm volatile("vse" SEWS ".v v10, (%0)" :: "r"(&O[0][k + 2][oj][lbv]));
        asm volatile("vse" SEWS ".v v11, (%0)" :: "r"(&O[0][k + 2][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v12, (%0)" :: "r"(&O[0][k + 2][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v13, (%0)" :: "r"(&O[0][k + 2][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v14, (%0)" :: "r"(&O[0][k + 2][oj + 4][lbv]));
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v1, %0" :: "f"(bias[k + 1]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k + 2]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v3, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[k][c][0][0]));
          asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(I[0][c][oj][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c][oj][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v1, %0, v3" :: "f"(W[k + 1][c][0][0]));
          asm volatile("vfmacc.vf v2, %0, v3" :: "f"(W[k + 2][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][0][1]));
          asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c][0][2]));
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][1][0]));
          asm volatile("vfslide1down.vf v3, v6, %0" :: "f"(I[0][c][oj + 1][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(I[0][c][oj + 1][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v5, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k + 1][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 2][c][1][0]));
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v1, %0, v3" :: "f"(W[k + 1][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v3" :: "f"(W[k + 2][c][1][1]));
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][1][2]));
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v3, v5, %0" :: "f"(I[0][c][oj + 2][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v4, v3, %0" :: "f"(I[0][c][oj + 2][(lbv + 1) + (long)vl]));
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c][2][0]));
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c][2][0]));
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v1, %0, v3" :: "f"(W[k + 1][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v3" :: "f"(W[k + 2][c][2][1]));
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v1, (%0)" :: "r"(&O[0][k + 1][oj][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k + 2][oj][lbv]));
      }
    }
  }
  for (; k < K; k++) { // the last K % 3 channels, one at a time
    for (oj = 0; oj + 5 <= P; oj += 5) {
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v1, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v3, %0" :: "f"(bias[k]));
        asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v5, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][0][0]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v7, v6, %0" :: "f"(I[0][c][oj][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v8, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v7" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c][1][0]));
          asm volatile("vfslide1down.vf v5, v8, %0" :: "f"(I[0][c][oj + 1][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 1][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v1, %0, v8" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v7" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v5, v7, %0" :: "f"(I[0][c][oj + 2][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 2][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v8, (%0)" :: "r"(&I[0][c][oj + 3][lbv]));
          asm volatile("vfmacc.vf v1, %0, v7" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v2, %0, v7" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v1, %0, v8" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v5, v8, %0" :: "f"(I[0][c][oj + 3][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 3][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c][oj + 4][lbv]));
          asm volatile("vfmacc.vf v2, %0, v8" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v3, %0, v8" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v2, %0, v7" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v5, v7, %0" :: "f"(I[0][c][oj + 4][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 4][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v8, (%0)" :: "r"(&I[0][c][oj + 5][lbv]));
          asm volatile("vfmacc.vf v3, %0, v7" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v4, %0, v7" :: "f"(W[k][c][0][0]));
          asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v4, %0, v5" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v3, %0, v8" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v5, v8, %0" :: "f"(I[0][c][oj + 5][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 5][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c][oj + 6][lbv]));
          asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k][c][1][0]));
          asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v5" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k][c][2][2]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v4, %0, v7" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v5, v7, %0" :: "f"(I[0][c][oj + 6][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][oj + 6][(lbv + 1) + (long)vl]));
          asm volatile("vfmacc.vf v4, %0, v5" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v4, %0, v6" :: "f"(W[k][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
        asm volatile("vse" SEWS ".v v1, (%0)" :: "r"(&O[0][k][oj + 1][lbv]));
        asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&O[0][k][oj + 2][lbv]));
        asm volatile("vse" SEWS ".v v3, (%0)" :: "r"(&O[0][k][oj + 3][lbv]));
        asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&O[0][k][oj + 4][lbv]));
      }
    }
    for (; oj < P; oj++) { // the last P % 5 rows, one at a time
      for (lbv = 0; lbv < Q; lbv += (long)vl) {
        avl = (size_t)(Q - lbv);
        asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
        asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
        for (c = 0; c < C; c++) {
          asm volatile("vle" SEWS ".v v1, (%0)" :: "r"(&I[0][c][oj][lbv]));
          asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[k][c][0][0]));
          asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(I[0][c][oj][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v3, v2, %0" :: "f"(I[0][c][oj][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v4, (%0)" :: "r"(&I[0][c][oj + 1][lbv]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][0][1]));
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[k][c][0][2]));
          asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][1][0]));
          asm volatile("vfslide1down.vf v1, v4, %0" :: "f"(I[0][c][oj + 1][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(I[0][c][oj + 1][(lbv + 1) + (long)vl]));
          asm volatile("vle" SEWS ".v v3, (%0)" :: "r"(&I[0][c][oj + 2][lbv]));
          asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[k][c][1][1]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][1][2]));
          asm volatile("vfmacc.vf v0, %0, v3" :: "f"(W[k][c][2][0]));
          asm volatile("vfslide1down.vf v1, v3, %0" :: "f"(I[0][c][oj + 2][(lbv) + (long)vl]));
          asm volatile("vfslide1down.vf v2, v1, %0" :: "f"(I[0][c][oj + 2][(lbv + 1) + (long)vl]));
          asm volatile("vfmacc.vf v0, %0, v1" :: "f"(W[k][c][2][1]));
          asm volatile("vfmacc.vf v0, %0, v2" :: "f"(W[k][c][2][2]));
        }
        asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
      }
    }
  }
}
