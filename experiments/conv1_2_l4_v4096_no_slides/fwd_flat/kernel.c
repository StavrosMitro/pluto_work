// Timing-only derivative of the FLAT forward kernel.

#include <stddef.h>

#include "legacy.h"

#if K != 32 || C != 32
#error "this kernel was generated for another layer shape"
#endif

// LMUL=1 Uk=16 Uc=1 Ur=3 Us=3 16 sums in v0..v15, real input in v16, constants in v17..v20
void dse_g_m1_k16_c1_r3_s3_sl(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  (void)r; (void)s;

  // Initialize the operand registers at VLMAX before entering the tile loop.
  const unsigned one = 0x3f800000u;
  asm volatile("vsetvli %0, zero, e" SEWS ", m1, ta, ma" : "=r"(vl));
  asm volatile("vmv.v.x v17, %0\n\t"
               "vmv.v.x v18, %0\n\t"
               "vmv.v.x v19, %0\n\t"
               "vmv.v.x v20, %0" :: "r"(one) : "v17", "v18", "v19", "v20");

  for (k = 0; k + 16 <= K; k += 16) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
      asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
      asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
      asm volatile("vfmv.v.f v1, %0" :: "f"(bias[k + 1]));
      asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k + 2]));
      asm volatile("vfmv.v.f v3, %0" :: "f"(bias[k + 3]));
      asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k + 4]));
      asm volatile("vfmv.v.f v5, %0" :: "f"(bias[k + 5]));
      asm volatile("vfmv.v.f v6, %0" :: "f"(bias[k + 6]));
      asm volatile("vfmv.v.f v7, %0" :: "f"(bias[k + 7]));
      asm volatile("vfmv.v.f v8, %0" :: "f"(bias[k + 8]));
      asm volatile("vfmv.v.f v9, %0" :: "f"(bias[k + 9]));
      asm volatile("vfmv.v.f v10, %0" :: "f"(bias[k + 10]));
      asm volatile("vfmv.v.f v11, %0" :: "f"(bias[k + 11]));
      asm volatile("vfmv.v.f v12, %0" :: "f"(bias[k + 12]));
      asm volatile("vfmv.v.f v13, %0" :: "f"(bias[k + 13]));
      asm volatile("vfmv.v.f v14, %0" :: "f"(bias[k + 14]));
      asm volatile("vfmv.v.f v15, %0" :: "f"(bias[k + 15]));
      for (c = 0; c < C; c++) {
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][0][0]));
        asm volatile("vfmacc.vf v1, %0, v16" :: "f"(W[k + 1][c][0][0]));
        asm volatile("vfmacc.vf v2, %0, v16" :: "f"(W[k + 2][c][0][0]));
        asm volatile("vfmacc.vf v3, %0, v16" :: "f"(W[k + 3][c][0][0]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 4][c][0][0]));
        asm volatile("vfmacc.vf v5, %0, v16" :: "f"(W[k + 5][c][0][0]));
        asm volatile("vfmacc.vf v6, %0, v16" :: "f"(W[k + 6][c][0][0]));
        asm volatile("vfmacc.vf v7, %0, v16" :: "f"(W[k + 7][c][0][0]));
        asm volatile("vfmacc.vf v8, %0, v16" :: "f"(W[k + 8][c][0][0]));
        asm volatile("vfmacc.vf v9, %0, v16" :: "f"(W[k + 9][c][0][0]));
        asm volatile("vfmacc.vf v10, %0, v16" :: "f"(W[k + 10][c][0][0]));
        asm volatile("vfmacc.vf v11, %0, v16" :: "f"(W[k + 11][c][0][0]));
        asm volatile("vfmacc.vf v12, %0, v16" :: "f"(W[k + 12][c][0][0]));
        asm volatile("vfmacc.vf v13, %0, v16" :: "f"(W[k + 13][c][0][0]));
        asm volatile("vfmacc.vf v14, %0, v16" :: "f"(W[k + 14][c][0][0]));
        asm volatile("vfmacc.vf v15, %0, v16" :: "f"(W[k + 15][c][0][0]));
        asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[k][c][0][1]));
        asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[k + 1][c][0][1]));
        asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[k + 2][c][0][1]));
        asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[k + 3][c][0][1]));
        asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[k + 4][c][0][1]));
        asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[k + 5][c][0][1]));
        asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[k + 6][c][0][1]));
        asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[k + 7][c][0][1]));
        asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[k + 8][c][0][1]));
        asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[k + 9][c][0][1]));
        asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[k + 10][c][0][1]));
        asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[k + 11][c][0][1]));
        asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[k + 12][c][0][1]));
        asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[k + 13][c][0][1]));
        asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[k + 14][c][0][1]));
        asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[k + 15][c][0][1]));
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][0][2]));
        asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[k + 1][c][0][2]));
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 2][c][0][2]));
        asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[k + 3][c][0][2]));
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 4][c][0][2]));
        asm volatile("vfmacc.vf v5, %0, v18" :: "f"(W[k + 5][c][0][2]));
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 6][c][0][2]));
        asm volatile("vfmacc.vf v7, %0, v18" :: "f"(W[k + 7][c][0][2]));
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 8][c][0][2]));
        asm volatile("vfmacc.vf v9, %0, v18" :: "f"(W[k + 9][c][0][2]));
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 10][c][0][2]));
        asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[k + 11][c][0][2]));
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 12][c][0][2]));
        asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[k + 13][c][0][2]));
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 14][c][0][2]));
        asm volatile("vfmacc.vf v15, %0, v18" :: "f"(W[k + 15][c][0][2]));
        asm volatile("vfmacc.vf v0, %0, v19" :: "f"(W[k][c][1][0]));
        asm volatile("vfmacc.vf v1, %0, v19" :: "f"(W[k + 1][c][1][0]));
        asm volatile("vfmacc.vf v2, %0, v19" :: "f"(W[k + 2][c][1][0]));
        asm volatile("vfmacc.vf v3, %0, v19" :: "f"(W[k + 3][c][1][0]));
        asm volatile("vfmacc.vf v4, %0, v19" :: "f"(W[k + 4][c][1][0]));
        asm volatile("vfmacc.vf v5, %0, v19" :: "f"(W[k + 5][c][1][0]));
        asm volatile("vfmacc.vf v6, %0, v19" :: "f"(W[k + 6][c][1][0]));
        asm volatile("vfmacc.vf v7, %0, v19" :: "f"(W[k + 7][c][1][0]));
        asm volatile("vfmacc.vf v8, %0, v19" :: "f"(W[k + 8][c][1][0]));
        asm volatile("vfmacc.vf v9, %0, v19" :: "f"(W[k + 9][c][1][0]));
        asm volatile("vfmacc.vf v10, %0, v19" :: "f"(W[k + 10][c][1][0]));
        asm volatile("vfmacc.vf v11, %0, v19" :: "f"(W[k + 11][c][1][0]));
        asm volatile("vfmacc.vf v12, %0, v19" :: "f"(W[k + 12][c][1][0]));
        asm volatile("vfmacc.vf v13, %0, v19" :: "f"(W[k + 13][c][1][0]));
        asm volatile("vfmacc.vf v14, %0, v19" :: "f"(W[k + 14][c][1][0]));
        asm volatile("vfmacc.vf v15, %0, v19" :: "f"(W[k + 15][c][1][0]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c][1][1]));
        asm volatile("vfmacc.vf v1, %0, v20" :: "f"(W[k + 1][c][1][1]));
        asm volatile("vfmacc.vf v2, %0, v20" :: "f"(W[k + 2][c][1][1]));
        asm volatile("vfmacc.vf v3, %0, v20" :: "f"(W[k + 3][c][1][1]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 4][c][1][1]));
        asm volatile("vfmacc.vf v5, %0, v20" :: "f"(W[k + 5][c][1][1]));
        asm volatile("vfmacc.vf v6, %0, v20" :: "f"(W[k + 6][c][1][1]));
        asm volatile("vfmacc.vf v7, %0, v20" :: "f"(W[k + 7][c][1][1]));
        asm volatile("vfmacc.vf v8, %0, v20" :: "f"(W[k + 8][c][1][1]));
        asm volatile("vfmacc.vf v9, %0, v20" :: "f"(W[k + 9][c][1][1]));
        asm volatile("vfmacc.vf v10, %0, v20" :: "f"(W[k + 10][c][1][1]));
        asm volatile("vfmacc.vf v11, %0, v20" :: "f"(W[k + 11][c][1][1]));
        asm volatile("vfmacc.vf v12, %0, v20" :: "f"(W[k + 12][c][1][1]));
        asm volatile("vfmacc.vf v13, %0, v20" :: "f"(W[k + 13][c][1][1]));
        asm volatile("vfmacc.vf v14, %0, v20" :: "f"(W[k + 14][c][1][1]));
        asm volatile("vfmacc.vf v15, %0, v20" :: "f"(W[k + 15][c][1][1]));
        asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[k][c][1][2]));
        asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[k + 1][c][1][2]));
        asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[k + 2][c][1][2]));
        asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[k + 3][c][1][2]));
        asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[k + 4][c][1][2]));
        asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[k + 5][c][1][2]));
        asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[k + 6][c][1][2]));
        asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[k + 7][c][1][2]));
        asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[k + 8][c][1][2]));
        asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[k + 9][c][1][2]));
        asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[k + 10][c][1][2]));
        asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[k + 11][c][1][2]));
        asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[k + 12][c][1][2]));
        asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[k + 13][c][1][2]));
        asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[k + 14][c][1][2]));
        asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[k + 15][c][1][2]));
        asm volatile("vfmacc.vf v0, %0, v18" :: "f"(W[k][c][2][0]));
        asm volatile("vfmacc.vf v1, %0, v18" :: "f"(W[k + 1][c][2][0]));
        asm volatile("vfmacc.vf v2, %0, v18" :: "f"(W[k + 2][c][2][0]));
        asm volatile("vfmacc.vf v3, %0, v18" :: "f"(W[k + 3][c][2][0]));
        asm volatile("vfmacc.vf v4, %0, v18" :: "f"(W[k + 4][c][2][0]));
        asm volatile("vfmacc.vf v5, %0, v18" :: "f"(W[k + 5][c][2][0]));
        asm volatile("vfmacc.vf v6, %0, v18" :: "f"(W[k + 6][c][2][0]));
        asm volatile("vfmacc.vf v7, %0, v18" :: "f"(W[k + 7][c][2][0]));
        asm volatile("vfmacc.vf v8, %0, v18" :: "f"(W[k + 8][c][2][0]));
        asm volatile("vfmacc.vf v9, %0, v18" :: "f"(W[k + 9][c][2][0]));
        asm volatile("vfmacc.vf v10, %0, v18" :: "f"(W[k + 10][c][2][0]));
        asm volatile("vfmacc.vf v11, %0, v18" :: "f"(W[k + 11][c][2][0]));
        asm volatile("vfmacc.vf v12, %0, v18" :: "f"(W[k + 12][c][2][0]));
        asm volatile("vfmacc.vf v13, %0, v18" :: "f"(W[k + 13][c][2][0]));
        asm volatile("vfmacc.vf v14, %0, v18" :: "f"(W[k + 14][c][2][0]));
        asm volatile("vfmacc.vf v15, %0, v18" :: "f"(W[k + 15][c][2][0]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c][2][1]));
        asm volatile("vfmacc.vf v1, %0, v20" :: "f"(W[k + 1][c][2][1]));
        asm volatile("vfmacc.vf v2, %0, v20" :: "f"(W[k + 2][c][2][1]));
        asm volatile("vfmacc.vf v3, %0, v20" :: "f"(W[k + 3][c][2][1]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 4][c][2][1]));
        asm volatile("vfmacc.vf v5, %0, v20" :: "f"(W[k + 5][c][2][1]));
        asm volatile("vfmacc.vf v6, %0, v20" :: "f"(W[k + 6][c][2][1]));
        asm volatile("vfmacc.vf v7, %0, v20" :: "f"(W[k + 7][c][2][1]));
        asm volatile("vfmacc.vf v8, %0, v20" :: "f"(W[k + 8][c][2][1]));
        asm volatile("vfmacc.vf v9, %0, v20" :: "f"(W[k + 9][c][2][1]));
        asm volatile("vfmacc.vf v10, %0, v20" :: "f"(W[k + 10][c][2][1]));
        asm volatile("vfmacc.vf v11, %0, v20" :: "f"(W[k + 11][c][2][1]));
        asm volatile("vfmacc.vf v12, %0, v20" :: "f"(W[k + 12][c][2][1]));
        asm volatile("vfmacc.vf v13, %0, v20" :: "f"(W[k + 13][c][2][1]));
        asm volatile("vfmacc.vf v14, %0, v20" :: "f"(W[k + 14][c][2][1]));
        asm volatile("vfmacc.vf v15, %0, v20" :: "f"(W[k + 15][c][2][1]));
        asm volatile("vfmacc.vf v0, %0, v17" :: "f"(W[k][c][2][2]));
        asm volatile("vfmacc.vf v1, %0, v17" :: "f"(W[k + 1][c][2][2]));
        asm volatile("vfmacc.vf v2, %0, v17" :: "f"(W[k + 2][c][2][2]));
        asm volatile("vfmacc.vf v3, %0, v17" :: "f"(W[k + 3][c][2][2]));
        asm volatile("vfmacc.vf v4, %0, v17" :: "f"(W[k + 4][c][2][2]));
        asm volatile("vfmacc.vf v5, %0, v17" :: "f"(W[k + 5][c][2][2]));
        asm volatile("vfmacc.vf v6, %0, v17" :: "f"(W[k + 6][c][2][2]));
        asm volatile("vfmacc.vf v7, %0, v17" :: "f"(W[k + 7][c][2][2]));
        asm volatile("vfmacc.vf v8, %0, v17" :: "f"(W[k + 8][c][2][2]));
        asm volatile("vfmacc.vf v9, %0, v17" :: "f"(W[k + 9][c][2][2]));
        asm volatile("vfmacc.vf v10, %0, v17" :: "f"(W[k + 10][c][2][2]));
        asm volatile("vfmacc.vf v11, %0, v17" :: "f"(W[k + 11][c][2][2]));
        asm volatile("vfmacc.vf v12, %0, v17" :: "f"(W[k + 12][c][2][2]));
        asm volatile("vfmacc.vf v13, %0, v17" :: "f"(W[k + 13][c][2][2]));
        asm volatile("vfmacc.vf v14, %0, v17" :: "f"(W[k + 14][c][2][2]));
        asm volatile("vfmacc.vf v15, %0, v17" :: "f"(W[k + 15][c][2][2]));
      }
      asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&F[0][k][lbv]));
      asm volatile("vse" SEWS ".v v1, (%0)" :: "r"(&F[0][k + 1][lbv]));
      asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&F[0][k + 2][lbv]));
      asm volatile("vse" SEWS ".v v3, (%0)" :: "r"(&F[0][k + 3][lbv]));
      asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&F[0][k + 4][lbv]));
      asm volatile("vse" SEWS ".v v5, (%0)" :: "r"(&F[0][k + 5][lbv]));
      asm volatile("vse" SEWS ".v v6, (%0)" :: "r"(&F[0][k + 6][lbv]));
      asm volatile("vse" SEWS ".v v7, (%0)" :: "r"(&F[0][k + 7][lbv]));
      asm volatile("vse" SEWS ".v v8, (%0)" :: "r"(&F[0][k + 8][lbv]));
      asm volatile("vse" SEWS ".v v9, (%0)" :: "r"(&F[0][k + 9][lbv]));
      asm volatile("vse" SEWS ".v v10, (%0)" :: "r"(&F[0][k + 10][lbv]));
      asm volatile("vse" SEWS ".v v11, (%0)" :: "r"(&F[0][k + 11][lbv]));
      asm volatile("vse" SEWS ".v v12, (%0)" :: "r"(&F[0][k + 12][lbv]));
      asm volatile("vse" SEWS ".v v13, (%0)" :: "r"(&F[0][k + 13][lbv]));
      asm volatile("vse" SEWS ".v v14, (%0)" :: "r"(&F[0][k + 14][lbv]));
      asm volatile("vse" SEWS ".v v15, (%0)" :: "r"(&F[0][k + 15][lbv]));
    }
  }
}
