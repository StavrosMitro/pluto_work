// Regenerated for conv2_2 from the selected conv1_2 recipe.
#include "../dse.h"
#if K != 64 || C != 64
#error "wrong convolution shape"
#endif
// LMUL=4 Uk=2 Uc=4 Ur=3 Us=3 input=slides: 2 sums in v0..v4, inputs from v8
void dse_g_m4_k2_c4_r3_s3_sl(void)
{
  int k, c;
  int r = 0, s = 0;
  long lbv;
  size_t avl, vl;
  (void)r; (void)s;
  for (k = 0; k + 2 <= K; k += 2) {
    for (lbv = 0; lbv < S; lbv += (long)vl) {
      avl = (size_t)(S - lbv);
      asm volatile("vsetvli %0, %1, e" SEWS ", m4, ta, ma" : "=r"(vl) : "r"(avl));
      asm volatile("vfmv.v.f v0, %0" :: "f"(bias[k]));
      asm volatile("vfmv.v.f v4, %0" :: "f"(bias[k + 1]));
      for (c = 0; c + 4 <= C; c += 4) {
        asm volatile("vle" SEWS ".v v8, (%0)" :: "r"(&I[0][c][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c][0][0]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v16, v12, %0" :: "f"(I[0][c][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c][0][0]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c][0][1]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c][0][1]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][0][2]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c][0][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c][1][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c][1][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c][1][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c][1][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c][1][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c][1][2]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c][2][0]));
        asm volatile("vfslide1down.vf v8, v16, %0" :: "f"(I[0][c][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c][2][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c][2][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c][2][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c][2][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c][2][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 1][0][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 1][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c + 1][0][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 1][0][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 1][0][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 1][0][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 1][0][2]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 1][1][0]));
        asm volatile("vfslide1down.vf v8, v16, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 1][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c + 1][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c + 1][1][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 1][1][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 1][1][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 1][1][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 1][1][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 1][2][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 1][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c + 2][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c + 1][2][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 1][2][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 1][2][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 1][2][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 1][2][2]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 2][0][0]));
        asm volatile("vfslide1down.vf v8, v16, %0" :: "f"(I[0][c + 2][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 2][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c + 2][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c + 2][0][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 2][0][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 2][0][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 2][0][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 2][0][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 2][1][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c + 2][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 2][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c + 2][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c + 2][1][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 2][1][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 2][1][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 2][1][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 2][1][2]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 2][2][0]));
        asm volatile("vfslide1down.vf v8, v16, %0" :: "f"(I[0][c + 2][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 2][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c + 3][lbv + WP * (0) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c + 2][2][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 2][2][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 2][2][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 2][2][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 2][2][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 3][0][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c + 3][(lbv + WP * (0) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 3][(lbv + WP * (0) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(&I[0][c + 3][lbv + WP * (1) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c + 3][0][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 3][0][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 3][0][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 3][0][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 3][0][2]));
        asm volatile("vfmacc.vf v0, %0, v16" :: "f"(W[k][c + 3][1][0]));
        asm volatile("vfslide1down.vf v8, v16, %0" :: "f"(I[0][c + 3][(lbv + WP * (1) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 3][(lbv + WP * (1) + (1)) + (long)vl]));
        asm volatile("vle" SEWS ".v v20, (%0)" :: "r"(&I[0][c + 3][lbv + WP * (2) + (0)]));
        asm volatile("vfmacc.vf v4, %0, v16" :: "f"(W[k + 1][c + 3][1][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 3][1][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 3][1][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 3][1][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 3][1][2]));
        asm volatile("vfmacc.vf v0, %0, v20" :: "f"(W[k][c + 3][2][0]));
        asm volatile("vfslide1down.vf v8, v20, %0" :: "f"(I[0][c + 3][(lbv + WP * (2) + (0)) + (long)vl]));
        asm volatile("vfslide1down.vf v12, v8, %0" :: "f"(I[0][c + 3][(lbv + WP * (2) + (1)) + (long)vl]));
        asm volatile("vfmacc.vf v4, %0, v20" :: "f"(W[k + 1][c + 3][2][0]));
        asm volatile("vfmacc.vf v0, %0, v8" :: "f"(W[k][c + 3][2][1]));
        asm volatile("vfmacc.vf v4, %0, v8" :: "f"(W[k + 1][c + 3][2][1]));
        asm volatile("vfmacc.vf v0, %0, v12" :: "f"(W[k][c + 3][2][2]));
        asm volatile("vfmacc.vf v4, %0, v12" :: "f"(W[k + 1][c + 3][2][2]));
      }
      asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&F[0][k][lbv]));
      asm volatile("vse" SEWS ".v v4, (%0)" :: "r"(&F[0][k + 1][lbv]));
    }
  }
}
