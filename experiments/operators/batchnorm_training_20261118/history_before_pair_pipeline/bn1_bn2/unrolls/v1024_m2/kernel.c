#include <math.h>
#include <stddef.h>
/* Generated inner-loop register blocking from hand-maintained simple.c over the
 * retained TileMind/Pluto tiles. Ordered reductions preserve scalar FP32
 * addition order. No vector div/sqrt, no FMA, no approximations. Per-channel
 * statistics/EMA, sqrt/reciprocal, and address/loop work stay in C. inv is
 * computed once per channel. Every data asm declares its vector writes and
 * memory; vsetvli has no memory clobber. */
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
    sq[t2] = 0.0f;
    sum[t2] = 0.0f;
    float sum_acc = sum[t2];
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1024)));
    asm volatile("vfmv.s.f v31, %[acc]\n\t"
                 :
                 : [acc] "f"(sum_acc)
                 : "v31", "memory");
    for (int t7 = 0; t7 <= 31; t7++) {
      size_t t9 = 0;
      for (; t9 + 15 * vl <= 1024; t9 += 15 * vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 1 * vl)
                     : "v2", "v3", "memory");
        asm volatile("vle32.v v4, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 2 * vl)
                     : "v4", "v5", "memory");
        asm volatile("vle32.v v6, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 3 * vl)
                     : "v6", "v7", "memory");
        asm volatile("vle32.v v8, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 4 * vl)
                     : "v8", "v9", "memory");
        asm volatile("vle32.v v10, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 5 * vl)
                     : "v10", "v11", "memory");
        asm volatile("vle32.v v12, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 6 * vl)
                     : "v12", "v13", "memory");
        asm volatile("vle32.v v14, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 7 * vl)
                     : "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 8 * vl)
                     : "v16", "v17", "memory");
        asm volatile("vle32.v v18, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 9 * vl)
                     : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 10 * vl)
                     : "v20", "v21", "memory");
        asm volatile("vle32.v v22, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 11 * vl)
                     : "v22", "v23", "memory");
        asm volatile("vle32.v v24, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 12 * vl)
                     : "v24", "v25", "memory");
        asm volatile("vle32.v v26, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 13 * vl)
                     : "v26", "v27", "memory");
        asm volatile("vle32.v v28, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 14 * vl)
                     : "v28", "v29", "memory");
        asm volatile("vfredosum.vs v31, v0, v31\n\t"
                     "vfredosum.vs v31, v2, v31\n\t"
                     "vfredosum.vs v31, v4, v31\n\t"
                     "vfredosum.vs v31, v6, v31\n\t"
                     "vfredosum.vs v31, v8, v31\n\t"
                     "vfredosum.vs v31, v10, v31\n\t"
                     "vfredosum.vs v31, v12, v31\n\t"
                     "vfredosum.vs v31, v14, v31\n\t"
                     "vfredosum.vs v31, v16, v31\n\t"
                     "vfredosum.vs v31, v18, v31\n\t"
                     "vfredosum.vs v31, v20, v31\n\t"
                     "vfredosum.vs v31, v22, v31\n\t"
                     "vfredosum.vs v31, v24, v31\n\t"
                     "vfredosum.vs v31, v26, v31\n\t"
                     "vfredosum.vs v31, v28, v31\n\t"
                     :
                     :
                     : "v31", "memory");
      }
      for (; t9 < 1024; t9 += vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vfredosum.vs v31, v0, v31\n\t" : : : "v31", "memory");
      }
    }
    asm volatile("vfmv.f.s %[acc], v31\n\t" : [acc] "=f"(sum_acc) : : "memory");

    sum[t2] = sum_acc;
    mean[t2] = sum[t2] * factor;
    running_mean[t2] = (1.0f - 0.1f) * running_mean[t2] + 0.1f * mean[t2];
    /* The spatial configuration is still valid: only scalar work intervened. */
    float sq_acc = sq[t2];
    asm volatile("vfmv.s.f v31, %[acc]\n\t"
                 :
                 : [acc] "f"(sq_acc)
                 : "v31", "memory");
    for (int t7 = 31; t7 <= 62; t7++) {
      size_t t9 = 0;
      for (; t9 + 15 * vl <= 1024; t9 += 15 * vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 1 * vl)
                     : "v2", "v3", "memory");
        asm volatile("vle32.v v4, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 2 * vl)
                     : "v4", "v5", "memory");
        asm volatile("vle32.v v6, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 3 * vl)
                     : "v6", "v7", "memory");
        asm volatile("vle32.v v8, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 4 * vl)
                     : "v8", "v9", "memory");
        asm volatile("vle32.v v10, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 5 * vl)
                     : "v10", "v11", "memory");
        asm volatile("vle32.v v12, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 6 * vl)
                     : "v12", "v13", "memory");
        asm volatile("vle32.v v14, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 7 * vl)
                     : "v14", "v15", "memory");
        asm volatile("vle32.v v16, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 8 * vl)
                     : "v16", "v17", "memory");
        asm volatile("vle32.v v18, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 9 * vl)
                     : "v18", "v19", "memory");
        asm volatile("vle32.v v20, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 10 * vl)
                     : "v20", "v21", "memory");
        asm volatile("vle32.v v22, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 11 * vl)
                     : "v22", "v23", "memory");
        asm volatile("vle32.v v24, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 12 * vl)
                     : "v24", "v25", "memory");
        asm volatile("vle32.v v26, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 13 * vl)
                     : "v26", "v27", "memory");
        asm volatile("vle32.v v28, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 14 * vl)
                     : "v28", "v29", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vv v0, v0, v0\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v0", "v1", "memory");
        asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                     "vfmul.vv v2, v2, v2\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v2", "v3", "memory");
        asm volatile("vfsub.vf v4, v4, %[avg]\n\t"
                     "vfmul.vv v4, v4, v4\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v4", "v5", "memory");
        asm volatile("vfsub.vf v6, v6, %[avg]\n\t"
                     "vfmul.vv v6, v6, v6\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v6", "v7", "memory");
        asm volatile("vfsub.vf v8, v8, %[avg]\n\t"
                     "vfmul.vv v8, v8, v8\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v8", "v9", "memory");
        asm volatile("vfsub.vf v10, v10, %[avg]\n\t"
                     "vfmul.vv v10, v10, v10\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v10", "v11", "memory");
        asm volatile("vfsub.vf v12, v12, %[avg]\n\t"
                     "vfmul.vv v12, v12, v12\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v12", "v13", "memory");
        asm volatile("vfsub.vf v14, v14, %[avg]\n\t"
                     "vfmul.vv v14, v14, v14\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v14", "v15", "memory");
        asm volatile("vfsub.vf v16, v16, %[avg]\n\t"
                     "vfmul.vv v16, v16, v16\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v16", "v17", "memory");
        asm volatile("vfsub.vf v18, v18, %[avg]\n\t"
                     "vfmul.vv v18, v18, v18\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v18", "v19", "memory");
        asm volatile("vfsub.vf v20, v20, %[avg]\n\t"
                     "vfmul.vv v20, v20, v20\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v20", "v21", "memory");
        asm volatile("vfsub.vf v22, v22, %[avg]\n\t"
                     "vfmul.vv v22, v22, v22\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v22", "v23", "memory");
        asm volatile("vfsub.vf v24, v24, %[avg]\n\t"
                     "vfmul.vv v24, v24, v24\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v24", "v25", "memory");
        asm volatile("vfsub.vf v26, v26, %[avg]\n\t"
                     "vfmul.vv v26, v26, v26\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v26", "v27", "memory");
        asm volatile("vfsub.vf v28, v28, %[avg]\n\t"
                     "vfmul.vv v28, v28, v28\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v28", "v29", "memory");
        asm volatile("vfredosum.vs v31, v0, v31\n\t"
                     "vfredosum.vs v31, v2, v31\n\t"
                     "vfredosum.vs v31, v4, v31\n\t"
                     "vfredosum.vs v31, v6, v31\n\t"
                     "vfredosum.vs v31, v8, v31\n\t"
                     "vfredosum.vs v31, v10, v31\n\t"
                     "vfredosum.vs v31, v12, v31\n\t"
                     "vfredosum.vs v31, v14, v31\n\t"
                     "vfredosum.vs v31, v16, v31\n\t"
                     "vfredosum.vs v31, v18, v31\n\t"
                     "vfredosum.vs v31, v20, v31\n\t"
                     "vfredosum.vs v31, v22, v31\n\t"
                     "vfredosum.vs v31, v24, v31\n\t"
                     "vfredosum.vs v31, v26, v31\n\t"
                     "vfredosum.vs v31, v28, v31\n\t"
                     :
                     :
                     : "v31", "memory");
      }
      for (; t9 < 1024; t9 += vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 31][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vv v0, v0, v0\n\t"
                     :
                     : [avg] "f"(mean[t2])
                     : "v0", "v1", "memory");
        asm volatile("vfredosum.vs v31, v0, v31\n\t" : : : "v31", "memory");
      }
    }
    asm volatile("vfmv.f.s %[acc], v31\n\t" : [acc] "=f"(sq_acc) : : "memory");

    sq[t2] = sq_acc;
    variance[t2] = sq[t2] * factor;
    /* Batch statistics are fixed until the next channel. */
    inv[t2] = 1.0f / sqrtf(variance[t2] + 0.00001);
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(128)));
    for (int t4 = 0; t4 <= 7; t4++) {
      size_t t7 = 128 * t4;
      for (; t7 + 2 * vl <= 128 * t4 + 128; t7 += 2 * vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t2][t7] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t2][t7] + 1 * vl)
                     : "v2", "v3", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v4, v0, %[gamma]\n\t"
                     "vfadd.vf v4, v4, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v0", "v1", "v4", "v5", "memory");
        asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                     "vfmul.vf v2, v2, %[inverse]\n\t"
                     "vfmul.vf v6, v2, %[gamma]\n\t"
                     "vfadd.vf v6, v6, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v2", "v3", "v6", "v7", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t2][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v4, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t2][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v2, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t2][t7] + 1 * vl)
                     : "memory");
        asm volatile("vse32.v v6, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t2][t7] + 1 * vl)
                     : "memory");
      }
      for (; t7 < 128 * t4 + 128; t7 += vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[0][t2][t7] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v2, v0, %[gamma]\n\t"
                     "vfadd.vf v2, v2, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v0", "v1", "v2", "v3", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[0][t2][t7] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v2, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[0][t2][t7] + 0 * vl)
                     : "memory");
      }
    }
    running_var[t2] =
        (1.0f - 0.1f) * running_var[t2] + 0.1f * (variance[t2] * bessel);
    /* Reuse inv[t2] for all remaining samples; configure once for this phase.
     */
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl)
                 : "r"((size_t)(1024)));
    for (int t7 = 63; t7 <= 93; t7++) {
      size_t t9 = 0;
      for (; t9 + 8 * vl <= 1024; t9 += 8 * vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vle32.v v2, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 1 * vl)
                     : "v2", "v3", "memory");
        asm volatile("vle32.v v4, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 2 * vl)
                     : "v4", "v5", "memory");
        asm volatile("vle32.v v6, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 3 * vl)
                     : "v6", "v7", "memory");
        asm volatile("vle32.v v8, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 4 * vl)
                     : "v8", "v9", "memory");
        asm volatile("vle32.v v10, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 5 * vl)
                     : "v10", "v11", "memory");
        asm volatile("vle32.v v12, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 6 * vl)
                     : "v12", "v13", "memory");
        asm volatile("vle32.v v14, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 7 * vl)
                     : "v14", "v15", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v16, v0, %[gamma]\n\t"
                     "vfadd.vf v16, v16, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v0", "v1", "v16", "v17", "memory");
        asm volatile("vfsub.vf v2, v2, %[avg]\n\t"
                     "vfmul.vf v2, v2, %[inverse]\n\t"
                     "vfmul.vf v18, v2, %[gamma]\n\t"
                     "vfadd.vf v18, v18, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v2", "v3", "v18", "v19", "memory");
        asm volatile("vfsub.vf v4, v4, %[avg]\n\t"
                     "vfmul.vf v4, v4, %[inverse]\n\t"
                     "vfmul.vf v20, v4, %[gamma]\n\t"
                     "vfadd.vf v20, v20, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v4", "v5", "v20", "v21", "memory");
        asm volatile("vfsub.vf v6, v6, %[avg]\n\t"
                     "vfmul.vf v6, v6, %[inverse]\n\t"
                     "vfmul.vf v22, v6, %[gamma]\n\t"
                     "vfadd.vf v22, v22, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v6", "v7", "v22", "v23", "memory");
        asm volatile("vfsub.vf v8, v8, %[avg]\n\t"
                     "vfmul.vf v8, v8, %[inverse]\n\t"
                     "vfmul.vf v24, v8, %[gamma]\n\t"
                     "vfadd.vf v24, v24, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v8", "v9", "v24", "v25", "memory");
        asm volatile("vfsub.vf v10, v10, %[avg]\n\t"
                     "vfmul.vf v10, v10, %[inverse]\n\t"
                     "vfmul.vf v26, v10, %[gamma]\n\t"
                     "vfadd.vf v26, v26, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v10", "v11", "v26", "v27", "memory");
        asm volatile("vfsub.vf v12, v12, %[avg]\n\t"
                     "vfmul.vf v12, v12, %[inverse]\n\t"
                     "vfmul.vf v28, v12, %[gamma]\n\t"
                     "vfadd.vf v28, v28, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v12", "v13", "v28", "v29", "memory");
        asm volatile("vfsub.vf v14, v14, %[avg]\n\t"
                     "vfmul.vf v14, v14, %[inverse]\n\t"
                     "vfmul.vf v30, v14, %[gamma]\n\t"
                     "vfadd.vf v30, v30, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v14", "v15", "v30", "v31", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v16, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v2, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 1 * vl)
                     : "memory");
        asm volatile("vse32.v v18, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 1 * vl)
                     : "memory");
        asm volatile("vse32.v v4, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 2 * vl)
                     : "memory");
        asm volatile("vse32.v v20, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 2 * vl)
                     : "memory");
        asm volatile("vse32.v v6, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 3 * vl)
                     : "memory");
        asm volatile("vse32.v v22, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 3 * vl)
                     : "memory");
        asm volatile("vse32.v v8, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 4 * vl)
                     : "memory");
        asm volatile("vse32.v v24, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 4 * vl)
                     : "memory");
        asm volatile("vse32.v v10, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 5 * vl)
                     : "memory");
        asm volatile("vse32.v v26, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 5 * vl)
                     : "memory");
        asm volatile("vse32.v v12, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 6 * vl)
                     : "memory");
        asm volatile("vse32.v v28, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 6 * vl)
                     : "memory");
        asm volatile("vse32.v v14, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 7 * vl)
                     : "memory");
        asm volatile("vse32.v v30, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 7 * vl)
                     : "memory");
      }
      for (; t9 < 1024; t9 += vl) {
        asm volatile("vle32.v v0, (%[src])\n\t"
                     :
                     : [src] "r"(&input[t7 - 62][t2][t9] + 0 * vl)
                     : "v0", "v1", "memory");
        asm volatile("vfsub.vf v0, v0, %[avg]\n\t"
                     "vfmul.vf v0, v0, %[inverse]\n\t"
                     "vfmul.vf v2, v0, %[gamma]\n\t"
                     "vfadd.vf v2, v2, %[beta]\n\t"
                     :
                     : [avg] "f"(mean[t2]), [inverse] "f"(inv[t2]),
                       [gamma] "f"(gamma[t2]), [beta] "f"(beta[t2])
                     : "v0", "v1", "v2", "v3", "memory");
        asm volatile("vse32.v v0, (%[dst])\n\t"
                     :
                     : [dst] "r"(&x_norm[t7 - 62][t2][t9] + 0 * vl)
                     : "memory");
        asm volatile("vse32.v v2, (%[dst])\n\t"
                     :
                     : [dst] "r"(&output[t7 - 62][t2][t9] + 0 * vl)
                     : "memory");
      }
    }
  }
}
