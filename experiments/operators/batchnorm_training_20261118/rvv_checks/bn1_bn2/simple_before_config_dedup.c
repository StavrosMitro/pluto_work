#include <math.h>
#include <stddef.h>
/* Simple RVV m1 over the retained TileMind/Pluto schedule.
 * Ordered reductions preserve scalar FP32 addition order. No vector div/sqrt,
 * no FMA, no approximations. Scalar sqrt/reciprocal and address/loop work are
 * C. Every data asm declares its vector writes and memory; vsetvli has no
 * memory clobber. */
void kernel(const float input[restrict 32][32][1024],
            float output[restrict 32][32][1024],
            float x_norm[restrict 32][32][1024], const float gamma[restrict 32],
            const float beta[restrict 32], float mean[restrict 32],
            float variance[restrict 32], float running_mean[restrict 32],
            float running_var[restrict 32], float sum[restrict 32],
            float sq[restrict 32], float inv[restrict 32]) {
  const float factor = 1.0f / (32 * 1024);
  const float bessel = (float)(32 * 1024) / ((float)(32 * 1024) - 1.0f);
  size_t vl;
  for (int t2 = 0; t2 <= 31; t2++) {
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile("vmv.v.i v1, 0\n\t"
                 "vse32.v v1, (%[dst])\n\t"
                 :
                 : [dst] "r"(sq + t2)
                 : "v1", "memory");
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile("vmv.v.i v1, 0\n\t"
                 "vse32.v v1, (%[dst])\n\t"
                 :
                 : [dst] "r"(sum + t2)
                 : "v1", "memory");
    {
      float acc = sum[t2];
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(1024)));
      for (int t7 = 0; t7 <= 31; t7++) {
        for (size_t t9 = 0; t9 < 1024; t9 += vl) {
          asm volatile("vle32.v v1, (%[src])\n\t"
                       "vfmv.s.f v31, %[acc]\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfmv.f.s %[acc], v31\n\t"
                       : [acc] "+f"(acc)
                       : [src] "r"(&input[t7][t2][t9])
                       : "v1", "v31", "memory");
        }
      }
      sum[t2] = acc;
    }
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile(
        "vle32.v v1, (%[src])\n\t"
        "vfmul.vf v1, v1, %[factor]\n\t"
        "vse32.v v1, (%[dst])\n\t"
        :
        : [src] "r"(sum + t2), [dst] "r"(mean + t2), [factor] "f"(factor)
        : "v1", "memory");
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile("vle32.v v1, (%[old])\n\t"
                 "vle32.v v2, (%[stat])\n\t"
                 "vfmul.vf v1, v1, %[keep]\n\t"
                 "vfmul.vf v2, v2, %[momentum]\n\t"
                 "vfadd.vv v1, v1, v2\n\t"
                 "vse32.v v1, (%[old])\n\t"
                 :
                 : [old] "r"(running_mean + t2), [stat] "r"(mean + t2),
                   [keep] "f"(1.0f - 0.1f), [momentum] "f"(0.1f)
                 : "v1", "v2", "memory");
    {
      float acc = sq[t2];
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(1024)));
      for (int t7 = 31; t7 <= 62; t7++) {
        for (size_t t9 = 0; t9 < 1024; t9 += vl) {
          asm volatile("vle32.v v1, (%[src])\n\t"
                       "vfsub.vf v1, v1, %[avg]\n\t"
                       "vfmul.vv v1, v1, v1\n\t"
                       "vfmv.s.f v31, %[acc]\n\t"
                       "vfredosum.vs v31, v1, v31\n\t"
                       "vfmv.f.s %[acc], v31\n\t"
                       : [acc] "+f"(acc)
                       : [src] "r"(&input[t7 - 31][t2][t9]), [avg] "f"(mean[t2])
                       : "v1", "v31", "memory");
        }
      }
      sq[t2] = acc;
    }
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile(
        "vle32.v v1, (%[src])\n\t"
        "vfmul.vf v1, v1, %[factor]\n\t"
        "vse32.v v1, (%[dst])\n\t"
        :
        : [src] "r"(sq + t2), [dst] "r"(variance + t2), [factor] "f"(factor)
        : "v1", "memory");
    inv[t2] = 1.0f / sqrtf(variance[t2] + 0.00001);
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(128)));
    for (int t4 = 0; t4 <= 7; t4++) {
      for (size_t t7 = 128 * t4; t7 < 128 * t4 + 128; t7 += vl) {
        asm volatile(
            "vle32.v v1, (%[src])\n\t"
            "vfsub.vf v1, v1, %[avg]\n\t"
            "vfmul.vf v1, v1, %[inverse]\n\t"
            "vse32.v v1, (%[norm])\n\t"
            "vfmul.vf v1, v1, %[gamma]\n\t"
            "vfadd.vf v1, v1, %[beta]\n\t"
            "vse32.v v1, (%[dst])\n\t"
            :
            : [src] "r"(&input[0][t2][t7]), [norm] "r"(&x_norm[0][t2][t7]),
              [dst] "r"(&output[0][t2][t7]), [avg] "f"(mean[t2]),
              [inverse] "f"(inv[t2]), [gamma] "f"(gamma[t2]),
              [beta] "f"(beta[t2])
            : "v1", "memory");
      }
    }
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1)));
    asm volatile(
        "vle32.v v1, (%[old])\n\t"
        "vle32.v v2, (%[stat])\n\t"
        "vfmul.vf v1, v1, %[keep]\n\t"
        "vfmul.vf v2, v2, %[bessel]\n\t"
        "vfmul.vf v2, v2, %[momentum]\n\t"
        "vfadd.vv v1, v1, v2\n\t"
        "vse32.v v1, (%[old])\n\t"
        :
        : [old] "r"(running_var + t2), [stat] "r"(variance + t2),
          [keep] "f"(1.0f - 0.1f), [momentum] "f"(0.1f), [bessel] "f"(bessel)
        : "v1", "v2", "memory");
    for (int t7 = 63; t7 <= 93; t7++) {
      inv[t2] = 1.0f / sqrtf(variance[t2] + 0.00001);
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(1024)));
      for (size_t t9 = 0; t9 < 1024; t9 += vl) {
        asm volatile("vle32.v v1, (%[src])\n\t"
                     "vfsub.vf v1, v1, %[avg]\n\t"
                     "vfmul.vf v1, v1, %[inverse]\n\t"
                     "vse32.v v1, (%[norm])\n\t"
                     "vfmul.vf v1, v1, %[gamma]\n\t"
                     "vfadd.vf v1, v1, %[beta]\n\t"
                     "vse32.v v1, (%[dst])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9]),
                       [norm] "r"(&x_norm[t7 - 62][t2][t9]),
                       [dst] "r"(&output[t7 - 62][t2][t9]), [avg] "f"(mean[t2]),
                       [inverse] "f"(inv[t2]), [gamma] "f"(gamma[t2]),
                       [beta] "f"(beta[t2])
                     : "v1", "memory");
      }
    }
  }
}
