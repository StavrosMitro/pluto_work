#include <math.h>
#include <stddef.h>
/* Simple RVV m1 over the retained TileMind/Pluto schedule.
 * Ordered reductions preserve scalar FP32 addition order. No vector div/sqrt,
 * no FMA, no approximations. Scalar sqrt/reciprocal and address/loop work are
 * C. Every data asm declares its vector writes and memory; vsetvli has no
 * memory clobber. */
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
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile("vmv.v.i v1, 0\n\t"
                   "vse32.v v1, (%[dst])\n\t"
                   :
                   : [dst] "r"(sq + t5)
                   : "v1", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile("vmv.v.i v1, 0\n\t"
                   "vse32.v v1, (%[dst])\n\t"
                   :
                   : [dst] "r"(sum + t5)
                   : "v1", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      {
        float acc = sum[t5];
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                     : "=r"(vl)
                     : "r"((size_t)(256)));
        for (int t7 = 0; t7 <= 31; t7++) {
          for (size_t t9 = 0; t9 < 256; t9 += vl) {
            asm volatile("vle32.v v1, (%[src])\n\t"
                         "vfmv.s.f v31, %[acc]\n\t"
                         "vfredosum.vs v31, v1, v31\n\t"
                         "vfmv.f.s %[acc], v31\n\t"
                         : [acc] "+f"(acc)
                         : [src] "r"(&input[t7][t5][t9])
                         : "v1", "v31", "memory");
          }
        }
        sum[t5] = acc;
      }
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile(
          "vle32.v v1, (%[src])\n\t"
          "vfmul.vf v1, v1, %[factor]\n\t"
          "vse32.v v1, (%[dst])\n\t"
          :
          : [src] "r"(sum + t5), [dst] "r"(mean + t5), [factor] "f"(factor)
          : "v1", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile("vle32.v v1, (%[old])\n\t"
                   "vle32.v v2, (%[stat])\n\t"
                   "vfmul.vf v1, v1, %[keep]\n\t"
                   "vfmul.vf v2, v2, %[momentum]\n\t"
                   "vfadd.vv v1, v1, v2\n\t"
                   "vse32.v v1, (%[old])\n\t"
                   :
                   : [old] "r"(running_mean + t5), [stat] "r"(mean + t5),
                     [keep] "f"(1.0f - 0.1f), [momentum] "f"(0.1f)
                   : "v1", "v2", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      {
        float acc = sq[t5];
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                     : "=r"(vl)
                     : "r"((size_t)(256)));
        for (int t7 = 31; t7 <= 62; t7++) {
          for (size_t t9 = 0; t9 < 256; t9 += vl) {
            asm volatile(
                "vle32.v v1, (%[src])\n\t"
                "vfsub.vf v1, v1, %[avg]\n\t"
                "vfmul.vv v1, v1, v1\n\t"
                "vfmv.s.f v31, %[acc]\n\t"
                "vfredosum.vs v31, v1, v31\n\t"
                "vfmv.f.s %[acc], v31\n\t"
                : [acc] "+f"(acc)
                : [src] "r"(&input[t7 - 31][t5][t9]), [avg] "f"(mean[t5])
                : "v1", "v31", "memory");
          }
        }
        sq[t5] = acc;
      }
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile(
          "vle32.v v1, (%[src])\n\t"
          "vfmul.vf v1, v1, %[factor]\n\t"
          "vse32.v v1, (%[dst])\n\t"
          :
          : [src] "r"(sq + t5), [dst] "r"(variance + t5), [factor] "f"(factor)
          : "v1", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      inv[t5] = 1.0f / sqrtf(variance[t5] + 0.00001);
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(256)));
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
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5 += (int)vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(2 * t2 + 2 - t5)));
      asm volatile(
          "vle32.v v1, (%[old])\n\t"
          "vle32.v v2, (%[stat])\n\t"
          "vfmul.vf v1, v1, %[keep]\n\t"
          "vfmul.vf v2, v2, %[bessel]\n\t"
          "vfmul.vf v2, v2, %[momentum]\n\t"
          "vfadd.vv v1, v1, v2\n\t"
          "vse32.v v1, (%[old])\n\t"
          :
          : [old] "r"(running_var + t5), [stat] "r"(variance + t5),
            [keep] "f"(1.0f - 0.1f), [momentum] "f"(0.1f), [bessel] "f"(bessel)
          : "v1", "v2", "memory");
    }
    for (int t5 = 2 * t2; t5 <= 2 * t2 + 1; t5++) {
      for (int t7 = 63; t7 <= 93; t7++) {
        inv[t5] = 1.0f / sqrtf(variance[t5] + 0.00001);
        asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                     : "=r"(vl)
                     : "r"((size_t)(256)));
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
