// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "../dse.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=1 Uk=4 Uc=2 Ur=3 Us=3 input=slides: 4 sums in v0..v3, inputs from v4
void dse_g_m1_k4_c2_r3_s3_sl(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  (void)r; (void)s;
  for (k = 0; k + 4 <= K; k += 4) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
      asm volatile("vsetvli %0, %1, e" SEWS ", m1, ta, ma" : "=r"(vl) : "r"(avl));
      asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
      asm volatile("vfmv.v.f v1, %0" :: "f"(bias[k + 1]));
      asm volatile("vfmv.v.f v2, %0" :: "f"(bias[k + 2]));
      asm volatile("vfmv.v.f v3, %0" :: "f"(bias[k + 3]));
      for (c = 0; c + 2 <= C; c += 2) {
        asm volatile("vle" SEWS ".v v4, (%0)" :: "r"(&I[0][c][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][0][0]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v6, v5, %0" :: "f"(I[0][c][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][0][0]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][0][0]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c][0][0]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][0][1]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c][0][1]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c][0][1]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c][0][1]));
        asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][0][2]));
        asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k + 1][c][0][2]));
        asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 2][c][0][2]));
        asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k + 3][c][0][2]));
        asm volatile("vfmacc.vf v0, %0, v7" :: "f"(W[k][c][1][0]));
        asm volatile("vfslide1down.vf v4, v7, %0" :: "f"(I[0][c][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v1, %0, v7" :: "f"(W[k + 1][c][1][0]));
        asm volatile("vfmacc.vf v2, %0, v7" :: "f"(W[k + 2][c][1][0]));
        asm volatile("vfmacc.vf v3, %0, v7" :: "f"(W[k + 3][c][1][0]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][1][1]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][1][1]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][1][1]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c][1][1]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][1][2]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c][1][2]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c][1][2]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c][1][2]));
        asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c][2][0]));
        asm volatile("vfslide1down.vf v4, v6, %0" :: "f"(I[0][c][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k + 1][c][2][0]));
        asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 2][c][2][0]));
        asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k + 3][c][2][0]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c][2][1]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c][2][1]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c][2][1]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c][2][1]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c][2][2]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c][2][2]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c][2][2]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c][2][2]));
        asm volatile("vfmacc.vf v0, %0, v7" :: "f"(W[k][c + 1][0][0]));
        asm volatile("vfslide1down.vf v4, v7, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v6, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v1, %0, v7" :: "f"(W[k + 1][c + 1][0][0]));
        asm volatile("vfmacc.vf v2, %0, v7" :: "f"(W[k + 2][c + 1][0][0]));
        asm volatile("vfmacc.vf v3, %0, v7" :: "f"(W[k + 3][c + 1][0][0]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c + 1][0][1]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c + 1][0][1]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c + 1][0][1]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c + 1][0][1]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c + 1][0][2]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c + 1][0][2]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c + 1][0][2]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c + 1][0][2]));
        asm volatile("vfmacc.vf v0, %0, v6" :: "f"(W[k][c + 1][1][0]));
        asm volatile("vfslide1down.vf v4, v6, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v7, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v1, %0, v6" :: "f"(W[k + 1][c + 1][1][0]));
        asm volatile("vfmacc.vf v2, %0, v6" :: "f"(W[k + 2][c + 1][1][0]));
        asm volatile("vfmacc.vf v3, %0, v6" :: "f"(W[k + 3][c + 1][1][0]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c + 1][1][1]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c + 1][1][1]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c + 1][1][1]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c + 1][1][1]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c + 1][1][2]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c + 1][1][2]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c + 1][1][2]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c + 1][1][2]));
        asm volatile("vfmacc.vf v0, %0, v7" :: "f"(W[k][c + 1][2][0]));
        asm volatile("vfslide1down.vf v4, v7, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v5, v4, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vfmacc.vf v1, %0, v7" :: "f"(W[k + 1][c + 1][2][0]));
        asm volatile("vfmacc.vf v2, %0, v7" :: "f"(W[k + 2][c + 1][2][0]));
        asm volatile("vfmacc.vf v3, %0, v7" :: "f"(W[k + 3][c + 1][2][0]));
        asm volatile("vfmacc.vf v0, %0, v4" :: "f"(W[k][c + 1][2][1]));
        asm volatile("vfmacc.vf v1, %0, v4" :: "f"(W[k + 1][c + 1][2][1]));
        asm volatile("vfmacc.vf v2, %0, v4" :: "f"(W[k + 2][c + 1][2][1]));
        asm volatile("vfmacc.vf v3, %0, v4" :: "f"(W[k + 3][c + 1][2][1]));
        asm volatile("vfmacc.vf v0, %0, v5" :: "f"(W[k][c + 1][2][2]));
        asm volatile("vfmacc.vf v1, %0, v5" :: "f"(W[k + 1][c + 1][2][2]));
        asm volatile("vfmacc.vf v2, %0, v5" :: "f"(W[k + 2][c + 1][2][2]));
        asm volatile("vfmacc.vf v3, %0, v5" :: "f"(W[k + 3][c + 1][2][2]));
      }
      asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&F[0][k][lbv]));
      asm volatile("vse" SEWS ".v v1, (%0)" :: "r"(&F[0][k + 1][lbv]));
      asm volatile("vse" SEWS ".v v2, (%0)" :: "r"(&F[0][k + 2][lbv]));
      asm volatile("vse" SEWS ".v v3, (%0)" :: "r"(&F[0][k + 3][lbv]));
    }
  }
}
