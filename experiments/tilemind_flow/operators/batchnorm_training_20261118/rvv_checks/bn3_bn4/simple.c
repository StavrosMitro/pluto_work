#include <math.h>
#include <stddef.h>
/* Hand-maintained simple RVV m1 over the retained TileMind/Pluto tiles.
 * Ordered reductions preserve scalar FP32 addition order. No vector div/sqrt,
 * no FMA, no approximations. Per-channel statistics/EMA, sqrt/reciprocal,
 * and address/loop work stay in C. inv is computed once per channel.
 * Every data asm declares its vector writes and memory; vsetvli has no memory
 * clobber. */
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
      for (int t7 = 0; t7 <= 31; t7++) {
        for (size_t t9 = 0; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v1, (%[src])\n\t"
                       "vfmv.s.f v31, %[acc]\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfmv.f.s %[acc], v31\n\t"
                       : [acc] "+f"(sum_acc)
                       : [src] "r"(&input[t7][t5][t9])
                       : "v1", "v31", "memory");
        }
      }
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
      for (int t7 = 31; t7 <= 62; t7++) {
        for (size_t t9 = 0; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v1, (%[src])\n\t"
                       "vfsub.vf v1, v1, %[avg]\n\t"
                       "vfmul.vv v1, v1, v1\n\t"
                       "vfmv.s.f v31, %[acc]\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfmv.f.s %[acc], v31\n\t"
                       : [acc] "+f"(sq_acc)
                       : [src] "r"(&input[t7 - 31][t5][t9]), [avg] "f"(mean[t5])
                       : "v1", "v31", "memory");
        }
      }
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
      for (size_t t7 = 0; t7 < 256; t7 += vl) {
        asm volatile(
            "vle32.v v1, (%[src])\n\t"
            "vfsub.vf v1, v1, %[avg]\n\t"
            "vfmul.vf v1, v1, %[inverse]\n\t"
            "vse32.v v1, (%[norm])\n\t"
            "vfmul.vf v1, v1, %[gamma]\n\t"
            "vfadd.vf v1, v1, %[beta]\n\t"
            "vse32.v v1, (%[dst])\n\t"
            :
            : [src] "r"(&input[0][t5][t7]), [norm] "r"(&x_norm[0][t5][t7]),
              [dst] "r"(&output[0][t5][t7]), [avg] "f"(mean[t5]),
              [inverse] "f"(inv[t5]), [gamma] "f"(gamma[t5]),
              [beta] "f"(beta[t5])
            : "v1", "memory");
      }
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      running_var[t5] =
          (1.0f - 0.1f) * running_var[t5] + 0.1f * (variance[t5] * bessel);
    }
    /* The same VL covers the remaining samples; no calls intervene. */
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (int t7 = 63; t7 <= 93; t7++) {
        for (size_t t9 = 0; t9 < 256; t9 += vl) {
          asm volatile("vle32.v v1, (%[src])\n\t"
                       "vfsub.vf v1, v1, %[avg]\n\t"
                       "vfmul.vf v1, v1, %[inverse]\n\t"
                       "vse32.v v1, (%[norm])\n\t"
                       "vfmul.vf v1, v1, %[gamma]\n\t"
                       "vfadd.vf v1, v1, %[beta]\n\t"
                       "vse32.v v1, (%[dst])\n\t"
                       :
                       : [src] "r"(&input[t7 - 62][t5][t9]),
                         [norm] "r"(&x_norm[t7 - 62][t5][t9]),
                         [dst] "r"(&output[t7 - 62][t5][t9]),
                         [avg] "f"(mean[t5]), [inverse] "f"(inv[t5]),
                         [gamma] "f"(gamma[t5]), [beta] "f"(beta[t5])
                       : "v1", "memory");
        }
      }
    }
  }
}
