#include <math.h>
#include <stddef.h>

/* Handwritten full NC backward: ordered reductions across the 32 samples.
 * Restore the supplied coupled reduction loop, retaining the whole-feature
 * LLC tile. Same scalar arithmetic, no FMA, one sqrt/reciprocal per feature. */
void kernel(const float d_output[restrict 32][512],
            const float x_norm[restrict 32][512],
            const float gamma[restrict 512], const float variance[restrict 512],
            float dxnorm[restrict 32][512], float d_gamma[restrict 512],
            float d_beta[restrict 512], float S1[restrict 512],
            float S2[restrict 512], float d_input[restrict 32][512],
            float inv[restrict 512]) {
  const float zero = 0.0f;
  const float inv_m = 1.0f / 32.0f;
  const ptrdiff_t stride = 512 * sizeof(float);
  size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)32));
  for (int c = 0; c < 512; c++) {
    asm volatile("vfmv.s.f v28, %[zero]\n\t"
                 "vfmv.s.f v29, %[zero]\n\t"
                 "vfmv.s.f v30, %[zero]\n\t"
                 "vfmv.s.f v31, %[zero]\n\t"
                 :
                 : [zero] "f"(zero)
                 : "v28", "v29", "v30", "v31", "memory");
    for (size_t n = 0; n < 32; n += vl) {
      asm volatile("vlse32.v v0, (%[dy]), %[stride]\n\t"
                   "vlse32.v v1, (%[xn]), %[stride]\n\t"
                   "vfmul.vv v2, v1, v0\n\t"
                   "vfredosum.vs v28, v2, v28\n\t"
                   "vfredosum.vs v29, v0, v29\n\t"
                   "vfmul.vf v0, v0, %[gamma]\n\t"
                   "vsse32.v v0, (%[dxn]), %[stride]\n\t"
                   "vfredosum.vs v30, v0, v30\n\t"
                   "vfmul.vv v2, v0, v1\n\t"
                   "vfredosum.vs v31, v2, v31\n\t"
                   :
                   : [dy] "r"(&d_output[n][c]), [xn] "r"(&x_norm[n][c]),
                     [dxn] "r"(&dxnorm[n][c]), [gamma] "f"(gamma[c]),
                     [stride] "r"(stride)
                   : "v0", "v1", "v2", "v28", "v29", "v30", "v31", "memory");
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
  for (int c = 0; c < 512; c++) {
    inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
  }
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)32));
  for (int c = 0; c < 512; c++) {
    for (size_t n = 0; n < 32; n += vl) {
      asm volatile(
          "vlse32.v v0, (%[dxn]), %[stride]\n\t"
          "vlse32.v v1, (%[xn]), %[stride]\n\t"
          "vfmul.vf v1, v1, %[s2]\n\t"
          "vfadd.vf v1, v1, %[s1]\n\t"
          "vfmul.vf v1, v1, %[inv_m]\n\t"
          "vfsub.vv v0, v0, v1\n\t"
          "vfmul.vf v0, v0, %[inverse]\n\t"
          "vsse32.v v0, (%[dx]), %[stride]\n\t"
          :
          : [dxn] "r"(&dxnorm[n][c]), [xn] "r"(&x_norm[n][c]),
            [dx] "r"(&d_input[n][c]), [s1] "f"(S1[c]), [s2] "f"(S2[c]),
            [inv_m] "f"(inv_m), [inverse] "f"(inv[c]), [stride] "r"(stride)
          : "v0", "v1", "memory");
    }
  }
}
