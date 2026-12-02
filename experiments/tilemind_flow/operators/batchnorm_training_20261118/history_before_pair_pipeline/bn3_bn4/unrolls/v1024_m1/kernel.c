#include <math.h>
#include <stddef.h>
/* Generated inner-loop register blocking from hand-maintained simple.c over the
 * retained TileMind/Pluto tiles. Ordered reductions preserve scalar FP32
 * addition order. No vector div/sqrt, no FMA, no approximations. Per-channel
 * statistics/EMA, sqrt/reciprocal, and address/loop work stay in C. inv is
 * computed once per channel. Every data asm declares its vector writes and
 * memory; vsetvli has no memory clobber. */
void kernel(const float input[restrict 32][64][256],
            float output[restrict 32][64][256],
            float x_norm[restrict 32][64][256], const float gamma[restrict 64],
            const float beta[restrict 64], float mean[restrict 64],
            float variance[restrict 64], float running_mean[restrict 64],
            float running_var[restrict 64], float sum[restrict 64],
            float sq[restrict 64], float inv[restrict 64]) {
  const float factor = 1.0f / (32 * 256);
  const float bessel = (float)(32 * 256) / ((float)(32 * 256) - 1.0f);
  size_t vl;
  for (int t2 = 0; t2 <= 31; t2++) {
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      sq[t5] = 0.0f;
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      sum[t5] = 0.0f;
    }
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(256)));
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      float sum_acc = sum[t5];
      asm volatile("vfmv.s.f v31, %[acc]\n\t"
                   :
                   : [acc] "f"(sum_acc)
                   : "v31", "memory");
      for (int t7 = 0; t7 <= 31; t7++) {
        size_t t9 = 0;
        for (; t9 + 8 * vl <= 256; t9 += 8 * vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vle32.v v1, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 1 * vl)
                       : "v1", "memory");
          asm volatile("vle32.v v2, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 2 * vl)
                       : "v2", "memory");
          asm volatile("vle32.v v3, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 3 * vl)
                       : "v3", "memory");
          asm volatile("vle32.v v4, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 4 * vl)
                       : "v4", "memory");
          asm volatile("vle32.v v5, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 5 * vl)
                       : "v5", "memory");
          asm volatile("vle32.v v6, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 6 * vl)
                       : "v6", "memory");
          asm volatile("vle32.v v7, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 7 * vl)
                       : "v7", "memory");
          asm volatile("vfredosum.vs v31, v0, v31\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfredosum.vs v31, v2, v31\n\t"
                       "vfredosum.vs v31, v3, v31\n\t"
                       "vfredosum.vs v31, v4, v31\n\t"
                       "vfredosum.vs v31, v5, v31\n\t"
                       "vfredosum.vs v31, v6, v31\n\t"
                       "vfredosum.vs v31, v7, v31\n\t"
                       :
                       :
                       : "v31", "memory");
        }
        for (; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vfredosum.vs v31, v0, v31\n\t" : : : "v31", "memory");
        }
      }
      asm volatile("vfmv.f.s %[acc], v31\n\t"
                   : [acc] "=f"(sum_acc)
                   :
                   : "memory");

      sum[t5] = sum_acc;
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      mean[t5] = sum[t5] * factor;
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      running_mean[t5] = (1.0f - 0.1f) * running_mean[t5] + 0.1f * mean[t5];
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      float sq_acc = sq[t5];
      asm volatile("vfmv.s.f v31, %[acc]\n\t"
                   :
                   : [acc] "f"(sq_acc)
                   : "v31", "memory");
      for (int t7 = 31; t7 <= 62; t7++) {
        size_t t9 = 0;
        for (; t9 + 8 * vl <= 256; t9 += 8 * vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vle32.v v1, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 1 * vl)
                       : "v1", "memory");
          asm volatile("vle32.v v2, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 2 * vl)
                       : "v2", "memory");
          asm volatile("vle32.v v3, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 3 * vl)
                       : "v3", "memory");
          asm volatile("vle32.v v4, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 4 * vl)
                       : "v4", "memory");
          asm volatile("vle32.v v5, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 5 * vl)
                       : "v5", "memory");
          asm volatile("vle32.v v6, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 6 * vl)
                       : "v6", "memory");
          asm volatile("vle32.v v7, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 7 * vl)
                       : "v7", "memory");
          asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                       "vfmul.vv v0, v0, v0\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v0", "memory");
          asm volatile("vfsub.vf v1, v1, %[avg]\n\t"
                       "vfmul.vv v1, v1, v1\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v1", "memory");
          asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                       "vfmul.vv v2, v2, v2\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v2", "memory");
          asm volatile("vfsub.vf v3, v3, %[avg]\n\t"
                       "vfmul.vv v3, v3, v3\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v3", "memory");
          asm volatile("vfsub.vf v4, v4, %[avg]\n\t"
                       "vfmul.vv v4, v4, v4\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v4", "memory");
          asm volatile("vfsub.vf v5, v5, %[avg]\n\t"
                       "vfmul.vv v5, v5, v5\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v5", "memory");
          asm volatile("vfsub.vf v6, v6, %[avg]\n\t"
                       "vfmul.vv v6, v6, v6\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v6", "memory");
          asm volatile("vfsub.vf v7, v7, %[avg]\n\t"
                       "vfmul.vv v7, v7, v7\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v7", "memory");
          asm volatile("vfredosum.vs v31, v0, v31\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfredosum.vs v31, v2, v31\n\t"
                       "vfredosum.vs v31, v3, v31\n\t"
                       "vfredosum.vs v31, v4, v31\n\t"
                       "vfredosum.vs v31, v5, v31\n\t"
                       "vfredosum.vs v31, v6, v31\n\t"
                       "vfredosum.vs v31, v7, v31\n\t"
                       :
                       :
                       : "v31", "memory");
        }
        for (; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 31][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                       "vfmul.vv v0, v0, v0\n\t"
                       :
                       : [avg] "f"(mean[t5])
                       : "v0", "memory");
          asm volatile("vfredosum.vs v31, v0, v31\n\t" : : : "v31", "memory");
        }
      }
      asm volatile("vfmv.f.s %[acc], v31\n\t"
                   : [acc] "=f"(sq_acc)
                   :
                   : "memory");

      sq[t5] = sq_acc;
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      variance[t5] = sq[t5] * factor;
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      /* Compute once per channel, then reuse for all 32 samples. */
      inv[t5] = 1.0f / sqrtf(variance[t5] + 0.00001);
    }
    /* Restore vector configuration after scalar math helper calls. */
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(256)));
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      size_t t7 = 0;
      for (; t7 + 8 * vl <= 256; t7 += 8 * vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 0 * vl)
                     : "v0", "memory");
        asm volatile("vle32.v v1, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 1 * vl)
                     : "v1", "memory");
        asm volatile("vle32.v v2, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 2 * vl)
                     : "v2", "memory");
        asm volatile("vle32.v v3, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 3 * vl)
                     : "v3", "memory");
        asm volatile("vle32.v v4, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 4 * vl)
                     : "v4", "memory");
        asm volatile("vle32.v v5, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 5 * vl)
                     : "v5", "memory");
        asm volatile("vle32.v v6, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 6 * vl)
                     : "v6", "memory");
        asm volatile("vle32.v v7, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 7 * vl)
                     : "v7", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v8, v0, %[gamma]\n\t"
                     "vfadd.vf v8, v8, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v0", "v8", "memory");
        asm volatile("vfsub.vf v1, v1, %[avg]\n\t"
                     "vfmul.vf v1, v1, %[inverse]\n\t"
                     "vfmul.vf v9, v1, %[gamma]\n\t"
                     "vfadd.vf v9, v9, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v1", "v9", "memory");
        asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                     "vfmul.vf v2, v2, %[inverse]\n\t"
                     "vfmul.vf v10, v2, %[gamma]\n\t"
                     "vfadd.vf v10, v10, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v2", "v10", "memory");
        asm volatile("vfsub.vf v3, v3, %[avg]\n\t"
                     "vfmul.vf v3, v3, %[inverse]\n\t"
                     "vfmul.vf v11, v3, %[gamma]\n\t"
                     "vfadd.vf v11, v11, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v3", "v11", "memory");
        asm volatile("vfsub.vf v4, v4, %[avg]\n\t"
                     "vfmul.vf v4, v4, %[inverse]\n\t"
                     "vfmul.vf v12, v4, %[gamma]\n\t"
                     "vfadd.vf v12, v12, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v4", "v12", "memory");
        asm volatile("vfsub.vf v5, v5, %[avg]\n\t"
                     "vfmul.vf v5, v5, %[inverse]\n\t"
                     "vfmul.vf v13, v5, %[gamma]\n\t"
                     "vfadd.vf v13, v13, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v5", "v13", "memory");
        asm volatile("vfsub.vf v6, v6, %[avg]\n\t"
                     "vfmul.vf v6, v6, %[inverse]\n\t"
                     "vfmul.vf v14, v6, %[gamma]\n\t"
                     "vfadd.vf v14, v14, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v6", "v14", "memory");
        asm volatile("vfsub.vf v7, v7, %[avg]\n\t"
                     "vfmul.vf v7, v7, %[inverse]\n\t"
                     "vfmul.vf v15, v7, %[gamma]\n\t"
                     "vfadd.vf v15, v15, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v7", "v15", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v8, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v1, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 1 * vl)
                     : "memory");
        asm volatile("vse32.v v9, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 1 * vl)
                     : "memory");
        asm volatile("vse32.v v2, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 2 * vl)
                     : "memory");
        asm volatile("vse32.v v10, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 2 * vl)
                     : "memory");
        asm volatile("vse32.v v3, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 3 * vl)
                     : "memory");
        asm volatile("vse32.v v11, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 3 * vl)
                     : "memory");
        asm volatile("vse32.v v4, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 4 * vl)
                     : "memory");
        asm volatile("vse32.v v12, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 4 * vl)
                     : "memory");
        asm volatile("vse32.v v5, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 5 * vl)
                     : "memory");
        asm volatile("vse32.v v13, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 5 * vl)
                     : "memory");
        asm volatile("vse32.v v6, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 6 * vl)
                     : "memory");
        asm volatile("vse32.v v14, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 6 * vl)
                     : "memory");
        asm volatile("vse32.v v7, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 7 * vl)
                     : "memory");
        asm volatile("vse32.v v15, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 7 * vl)
                     : "memory");
      }
      for (; t7 < 256; t7 += vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t5][t7] + 0 * vl)
                     : "v0", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v1, v0, %[gamma]\n\t"
                     "vfadd.vf v1, v1, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                       [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                     : "v0", "v1", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t5][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v1, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t5][t7] + 0 * vl)
                     : "memory");
      }
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      running_var[t5] =
          (1.0f - 0.1f) * running_var[t5] + 0.1f * (variance[t5] * bessel);
    }
    /* The same VL covers the remaining samples; no calls intervene. */
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (int t7 = 63; t7 <= 93; t7++) {
        size_t t9 = 0;
        for (; t9 + 8 * vl <= 256; t9 += 8 * vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vle32.v v1, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 1 * vl)
                       : "v1", "memory");
          asm volatile("vle32.v v2, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 2 * vl)
                       : "v2", "memory");
          asm volatile("vle32.v v3, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 3 * vl)
                       : "v3", "memory");
          asm volatile("vle32.v v4, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 4 * vl)
                       : "v4", "memory");
          asm volatile("vle32.v v5, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 5 * vl)
                       : "v5", "memory");
          asm volatile("vle32.v v6, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 6 * vl)
                       : "v6", "memory");
          asm volatile("vle32.v v7, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 7 * vl)
                       : "v7", "memory");
          asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                       "vfmul.vf v0, v0, %[inverse]\n\t"
                       "vfmul.vf v8, v0, %[gamma]\n\t"
                       "vfadd.vf v8, v8, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v0", "v8", "memory");
          asm volatile("vfsub.vf v1, v1, %[avg]\n\t"
                       "vfmul.vf v1, v1, %[inverse]\n\t"
                       "vfmul.vf v9, v1, %[gamma]\n\t"
                       "vfadd.vf v9, v9, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v1", "v9", "memory");
          asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                       "vfmul.vf v2, v2, %[inverse]\n\t"
                       "vfmul.vf v10, v2, %[gamma]\n\t"
                       "vfadd.vf v10, v10, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v2", "v10", "memory");
          asm volatile("vfsub.vf v3, v3, %[avg]\n\t"
                       "vfmul.vf v3, v3, %[inverse]\n\t"
                       "vfmul.vf v11, v3, %[gamma]\n\t"
                       "vfadd.vf v11, v11, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v3", "v11", "memory");
          asm volatile("vfsub.vf v4, v4, %[avg]\n\t"
                       "vfmul.vf v4, v4, %[inverse]\n\t"
                       "vfmul.vf v12, v4, %[gamma]\n\t"
                       "vfadd.vf v12, v12, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v4", "v12", "memory");
          asm volatile("vfsub.vf v5, v5, %[avg]\n\t"
                       "vfmul.vf v5, v5, %[inverse]\n\t"
                       "vfmul.vf v13, v5, %[gamma]\n\t"
                       "vfadd.vf v13, v13, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v5", "v13", "memory");
          asm volatile("vfsub.vf v6, v6, %[avg]\n\t"
                       "vfmul.vf v6, v6, %[inverse]\n\t"
                       "vfmul.vf v14, v6, %[gamma]\n\t"
                       "vfadd.vf v14, v14, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v6", "v14", "memory");
          asm volatile("vfsub.vf v7, v7, %[avg]\n\t"
                       "vfmul.vf v7, v7, %[inverse]\n\t"
                       "vfmul.vf v15, v7, %[gamma]\n\t"
                       "vfadd.vf v15, v15, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v7", "v15", "memory");
          asm volatile("vse32.v v0, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 0 * vl)
                       : "memory");
          asm volatile("vse32.v v8, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 0 * vl)
                       : "memory");
          asm volatile("vse32.v v1, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 1 * vl)
                       : "memory");
          asm volatile("vse32.v v9, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 1 * vl)
                       : "memory");
          asm volatile("vse32.v v2, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 2 * vl)
                       : "memory");
          asm volatile("vse32.v v10, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 2 * vl)
                       : "memory");
          asm volatile("vse32.v v3, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 3 * vl)
                       : "memory");
          asm volatile("vse32.v v11, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 3 * vl)
                       : "memory");
          asm volatile("vse32.v v4, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 4 * vl)
                       : "memory");
          asm volatile("vse32.v v12, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 4 * vl)
                       : "memory");
          asm volatile("vse32.v v5, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 5 * vl)
                       : "memory");
          asm volatile("vse32.v v13, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 5 * vl)
                       : "memory");
          asm volatile("vse32.v v6, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 6 * vl)
                       : "memory");
          asm volatile("vse32.v v14, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 6 * vl)
                       : "memory");
          asm volatile("vse32.v v7, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 7 * vl)
                       : "memory");
          asm volatile("vse32.v v15, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 7 * vl)
                       : "memory");
        }
        for (; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v0, (%[src])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9] + 0 * vl)
                       : "v0", "memory");
          asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                       "vfmul.vf v0, v0, %[inverse]\n\t"
                       "vfmul.vf v1, v0, %[gamma]\n\t"
                       "vfadd.vf v1, v1, %[beta]\n\t"
                       :
                       : [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v0", "v1", "memory");
          asm volatile("vse32.v v0, (%[dst])\n\t"
                       :
                       : [dst] "r"(&x_norm[t7 - 62][t5][t9] + 0 * vl)
                       : "memory");
          asm volatile("vse32.v v1, (%[dst])\n\t"
                       :
                       : [dst] "r"(&output[t7 - 62][t5][t9] + 0 * vl)
                       : "memory");
        }
      }
    }
  }
}
