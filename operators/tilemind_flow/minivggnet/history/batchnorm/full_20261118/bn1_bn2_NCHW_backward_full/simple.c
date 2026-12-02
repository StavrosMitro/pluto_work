#include <math.h>
#include <stddef.h>

/* Handwritten FP32 full backward. Retain the tool's two-channel LLC tile.
 * Fuse independent reductions back onto their shared inputs, as in the
 * supplied scalar. Each of the four ordered sums keeps its original order.
 * Scalar channel work and sqrt/reciprocal remain C. No FMA or vector divide. */
void kernel(const float d_output[restrict 32][32][1024],
            const float x_norm[restrict 32][32][1024],
            const float gamma[restrict 32], const float variance[restrict 32],
            float dxnorm[restrict 32][32][1024], float d_gamma[restrict 32],
            float d_beta[restrict 32], float S1[restrict 32],
            float S2[restrict 32], float d_input[restrict 32][32][1024],
            float inv[restrict 32]) {
  const float zero = 0.0f;
  const float inv_m = 1.0f / 32768.0f;
  size_t vl;
  for (int tile_c = 0; tile_c < 32; tile_c += 2) {
    for (int c = tile_c; c < tile_c + 2; c++) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)1024));
      asm volatile("vfmv.s.f v28, %[zero]\n\t"
                   "vfmv.s.f v29, %[zero]\n\t"
                   "vfmv.s.f v30, %[zero]\n\t"
                   "vfmv.s.f v31, %[zero]\n\t"
                   :
                   : [zero] "f"(zero)
                   : "v28", "v29", "v30", "v31", "memory");
      for (int n = 0; n < 32; n++) {
        for (size_t s = 0; s < 1024; s += vl) {
          asm volatile(
              "vle32.v v0, (%[dy])\n\t"
              "vle32.v v1, (%[xn])\n\t"
              "vfmul.vv v2, v1, v0\n\t"
              "vfredosum.vs v28, v2, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dxn])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v2, v0, v1\n\t"
              "vfredosum.vs v31, v2, v31\n\t"
              :
              : [dy] "r"(&d_output[n][c][s]), [xn] "r"(&x_norm[n][c][s]),
                [dxn] "r"(&dxnorm[n][c][s]), [gamma] "f"(gamma[c])
              : "v0", "v1", "v2", "v28", "v29", "v30", "v31", "memory");
        }
      }
      float dg, db, a, b;
      asm volatile("vfmv.f.s %[dg], v28\n\t"
                   "vfmv.f.s %[db], v29\n\t"
                   "vfmv.f.s %[a], v30\n\t"
                   "vfmv.f.s %[b], v31\n\t"
                   : [dg] "=f"(dg), [db] "=f"(db), [a] "=f"(a), [b] "=f"(b)
                   :
                   : "memory");
      d_gamma[c] = dg;
      d_beta[c] = db;
      S1[c] = a;
      S2[c] = b;
    }
    for (int c = tile_c; c < tile_c + 2; c++) {
      inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
    }
    for (int c = tile_c; c < tile_c + 2; c++) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)1024));
      for (int n = 0; n < 32; n++) {
        for (size_t s = 0; s < 1024; s += vl) {
          asm volatile(
              "vle32.v v0, (%[dxn])\n\t"
              "vle32.v v1, (%[xn])\n\t"
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dx])\n\t"
              :
              : [dxn] "r"(&dxnorm[n][c][s]), [xn] "r"(&x_norm[n][c][s]),
                [dx] "r"(&d_input[n][c][s]), [s1] "f"(S1[c]), [s2] "f"(S2[c]),
                [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
        }
      }
    }
  }
}
