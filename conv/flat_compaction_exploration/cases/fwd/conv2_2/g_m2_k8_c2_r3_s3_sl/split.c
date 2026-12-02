// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "common.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=2 Uk=8 Uc=2 Ur=3 Us=3 input=slides: 8 sums in v0..v14, inputs from v16
void compute(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  (void)r; (void)s;
  for (k = 0; k + 8 <= K; k += 8) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
      asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl) : "memory");
      asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]) : "v0", "v1", "memory");
      asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k + 1]) : "v2", "v3", "memory");
      asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k + 2]) : "v4", "v5", "memory");
      asm volatile("vfmv.v.f v6, %0" :: "f"(bias[k + 3]) : "v6", "v7", "memory");
      asm volatile("vfmv.v.f v8, %0" :: "f"(bias[k + 4]) : "v8", "v9", "memory");
      asm volatile("vfmv.v.f v10, %0" :: "f"(bias[k + 5]) : "v10", "v11", "memory");
      asm volatile("vfmv.v.f v12, %0" :: "f"(bias[k + 6]) : "v12", "v13", "memory");
      asm volatile("vfmv.v.f v14, %0" :: "f"(bias[k + 7]) : "v14", "v15", "memory");
      for (c = 0; c + 2 <= C; c += 2) {
        asm volatile("vle32.v v16, (%0)" :: "r"(&I[0][c][lbv + WP * (0) + (0)]) : "v16", "v17", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][0][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c][(lbv + WP * (0) + (0)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vfslide1down.vf v20, v18, %0" :: "f"(I[0][c][(lbv + WP * (0) + (1)) + (long)vl]) : "v20", "v21", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(&I[0][c][lbv + WP * (1) + (0)]) : "v22", "v23", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c][0][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c][0][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c][0][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c][0][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c][0][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c][0][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c][0][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][0][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c][0][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c][0][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c][0][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c][0][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c][0][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c][0][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c][0][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c][0][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v20" :: "f"(W[k + 1][c][0][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 2][c][0][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v20" :: "f"(W[k + 3][c][0][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v20" :: "f"(W[k + 4][c][0][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v20" :: "f"(W[k + 5][c][0][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v20" :: "f"(W[k + 6][c][0][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v20" :: "f"(W[k + 7][c][0][2]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v22" :: "f"(W[k][c][1][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v16, v22, %0" :: "f"(I[0][c][(lbv + WP * (1) + (0)) + (long)vl]) : "v16", "v17", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c][(lbv + WP * (1) + (1)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%0)" :: "r"(&I[0][c][lbv + WP * (2) + (0)]) : "v20", "v21", "memory");
        asm volatile("vfmacc.vf v2, %0, v22" :: "f"(W[k + 1][c][1][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v22" :: "f"(W[k + 2][c][1][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v22" :: "f"(W[k + 3][c][1][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v22" :: "f"(W[k + 4][c][1][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v22" :: "f"(W[k + 5][c][1][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v22" :: "f"(W[k + 6][c][1][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v22" :: "f"(W[k + 7][c][1][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][1][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c][1][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c][1][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c][1][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c][1][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c][1][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c][1][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c][1][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][1][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c][1][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c][1][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c][1][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c][1][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c][1][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c][1][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c][1][2]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c][2][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v16, v20, %0" :: "f"(I[0][c][(lbv + WP * (2) + (0)) + (long)vl]) : "v16", "v17", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c][(lbv + WP * (2) + (1)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (0) + (0)]) : "v22", "v23", "memory");
        asm volatile("vfmacc.vf v2, %0, v20" :: "f"(W[k + 1][c][2][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 2][c][2][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v20" :: "f"(W[k + 3][c][2][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v20" :: "f"(W[k + 4][c][2][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v20" :: "f"(W[k + 5][c][2][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v20" :: "f"(W[k + 6][c][2][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v20" :: "f"(W[k + 7][c][2][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][2][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c][2][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c][2][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c][2][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c][2][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c][2][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c][2][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c][2][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][2][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c][2][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c][2][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c][2][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c][2][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c][2][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c][2][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c][2][2]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v22" :: "f"(W[k][c + 1][0][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v16, v22, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (0)) + (long)vl]) : "v16", "v17", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (1)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (1) + (0)]) : "v20", "v21", "memory");
        asm volatile("vfmacc.vf v2, %0, v22" :: "f"(W[k + 1][c + 1][0][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v22" :: "f"(W[k + 2][c + 1][0][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v22" :: "f"(W[k + 3][c + 1][0][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v22" :: "f"(W[k + 4][c + 1][0][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v22" :: "f"(W[k + 5][c + 1][0][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v22" :: "f"(W[k + 6][c + 1][0][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v22" :: "f"(W[k + 7][c + 1][0][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 1][0][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c + 1][0][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c + 1][0][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c + 1][0][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c + 1][0][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c + 1][0][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c + 1][0][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c + 1][0][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c + 1][0][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c + 1][0][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c + 1][0][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c + 1][0][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c + 1][0][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c + 1][0][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c + 1][0][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c + 1][0][2]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 1][1][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v16, v20, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (0)) + (long)vl]) : "v16", "v17", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (1)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vle32.v v22, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (2) + (0)]) : "v22", "v23", "memory");
        asm volatile("vfmacc.vf v2, %0, v20" :: "f"(W[k + 1][c + 1][1][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 2][c + 1][1][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v20" :: "f"(W[k + 3][c + 1][1][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v20" :: "f"(W[k + 4][c + 1][1][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v20" :: "f"(W[k + 5][c + 1][1][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v20" :: "f"(W[k + 6][c + 1][1][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v20" :: "f"(W[k + 7][c + 1][1][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 1][1][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c + 1][1][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c + 1][1][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c + 1][1][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c + 1][1][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c + 1][1][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c + 1][1][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c + 1][1][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c + 1][1][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c + 1][1][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c + 1][1][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c + 1][1][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c + 1][1][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c + 1][1][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c + 1][1][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c + 1][1][2]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v22" :: "f"(W[k][c + 1][2][0]) : "v0", "v1", "memory");
        asm volatile("vfslide1down.vf v16, v22, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (0)) + (long)vl]) : "v16", "v17", "memory");
        asm volatile("vfslide1down.vf v18, v16, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (1)) + (long)vl]) : "v18", "v19", "memory");
        asm volatile("vfmacc.vf v2, %0, v22" :: "f"(W[k + 1][c + 1][2][0]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v22" :: "f"(W[k + 2][c + 1][2][0]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v22" :: "f"(W[k + 3][c + 1][2][0]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v22" :: "f"(W[k + 4][c + 1][2][0]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v22" :: "f"(W[k + 5][c + 1][2][0]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v22" :: "f"(W[k + 6][c + 1][2][0]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v22" :: "f"(W[k + 7][c + 1][2][0]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 1][2][1]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 1][c + 1][2][1]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 2][c + 1][2][1]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 3][c + 1][2][1]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 4][c + 1][2][1]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 5][c + 1][2][1]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 6][c + 1][2][1]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 7][c + 1][2][1]) : "v14", "v15", "memory");
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c + 1][2][2]) : "v0", "v1", "memory");
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 1][c + 1][2][2]) : "v2", "v3", "memory");
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 2][c + 1][2][2]) : "v4", "v5", "memory");
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 3][c + 1][2][2]) : "v6", "v7", "memory");
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 4][c + 1][2][2]) : "v8", "v9", "memory");
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 5][c + 1][2][2]) : "v10", "v11", "memory");
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 6][c + 1][2][2]) : "v12", "v13", "memory");
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 7][c + 1][2][2]) : "v14", "v15", "memory");
      }
      {
        size_t fc_start=(size_t)(lbv);
        size_t fc_off=0;
        while(fc_off<vl) {
          size_t fc_t=fc_start+fc_off;
          size_t fc_col=fc_t%FC_WP;
          size_t fc_len=FC_WP-fc_col;
          if(fc_len>vl-fc_off)fc_len=vl-fc_off;
          if(fc_col>=FC_H){fc_off+=fc_len;continue;}
          if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v0, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v0, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v2, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v2, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 1][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v4, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v4, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 2][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v6, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v6, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 3][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v8, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v8, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 4][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v10, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v10, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 5][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v12, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v12, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 6][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          {
            size_t fc_pending=fc_off;
            if(!fc_pending) {
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len)) : "memory");
              asm volatile("vse32.v v14, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory");
            } else {
              size_t fc_shift=fc_pending & -fc_pending;
              fc_pending-=fc_shift;
              asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
              asm volatile("vslidedown.vx v30, v14, %0" :: "r"(fc_shift) : "v30", "v31", "memory");
              unsigned fc_bank=0;
              while(fc_pending) {
                fc_shift=fc_pending & -fc_pending;
                fc_pending-=fc_shift;
                asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(fc_len+fc_pending)) : "memory");
                if(!fc_bank) { asm volatile("vslidedown.vx v28, v30, %0" :: "r"(fc_shift) : "v28", "v29", "memory"); }
                else { asm volatile("vslidedown.vx v30, v28, %0" :: "r"(fc_shift) : "v30", "v31", "memory"); }
                fc_bank^=1;
              }
              if(!fc_bank) { asm volatile("vse32.v v30, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory"); }
              else { asm volatile("vse32.v v28, (%0)" :: "r"(&D[0][k + 7][fc_t/FC_WP][fc_col]) : "memory"); }
            }
          }
          fc_off+=fc_len;
        }
        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"((size_t)(vl)) : "memory");
      }
    }
  }
}

void run_case(void) { compute(); }
