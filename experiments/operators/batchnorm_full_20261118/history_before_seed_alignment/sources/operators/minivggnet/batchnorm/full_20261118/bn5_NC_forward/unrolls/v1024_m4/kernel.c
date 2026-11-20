#include <math.h>
#include <stddef.h>

/* Handwritten NC training forward, full MiniVGGNet: 32 samples, 512 features.
 * Retain the whole-feature LLC tile. Ordered batch sums use strided loads.
 * Fuse the independent first-sample x_norm/Y passes for register forwarding.
 * Per-feature statistics/EMA and one sqrt/reciprocal remain scalar C. */
void kernel(const float input[restrict 32][512], float output[restrict 32][512],
            float x_norm[restrict 32][512], const float gamma[restrict 512],
            const float beta[restrict 512], float mean[restrict 512],
            float variance[restrict 512], float running_mean[restrict 512],
            float running_var[restrict 512], float sum[restrict 512],
            float sq[restrict 512], float inv[restrict 512]) {
  const float zero = 0.0f;
  const ptrdiff_t stride = 512 * sizeof(float);
  size_t vl;
  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)32));
  for (int c = 0; c < 512; c++) {
    asm volatile("vfmv.s.f v31, %[zero]"
                 :
                 : [zero] "f"(zero)
                 : "v31", "memory");
    for (size_t n = 0; n < 32; n += vl) {
      asm volatile("vlse32.v v0, (%[src]), %[stride]\n\t"
                   "vfredosum.vs v31, v0, v31\n\t"
                   :
                   : [src] "r"(&input[n][c]), [stride] "r"(stride)
                   : "v0", "v31", "memory");
    }
    float total;
    asm volatile("vfmv.f.s %0, v31" : "=f"(total) : : "memory");
    sum[c] = total;
  }
  for (int c = 0; c < 512; c++) {
    mean[c] = sum[c] * (1.0f / 32.0f);
    running_mean[c] = (1.0f - 0.1f) * running_mean[c] + 0.1f * mean[c];
  }
  for (int c = 0; c < 512; c++) {
    asm volatile("vfmv.s.f v31, %[zero]"
                 :
                 : [zero] "f"(zero)
                 : "v31", "memory");
    for (size_t n = 0; n < 32; n += vl) {
      asm volatile(
          "vlse32.v v0, (%[src]), %[stride]\n\t"
          "vfsub.vf v0, v0, %[avg]\n\t"
          "vfmul.vv v0, v0, v0\n\t"
          "vfredosum.vs v31, v0, v31\n\t"
          :
          : [src] "r"(&input[n][c]), [stride] "r"(stride), [avg] "f"(mean[c])
          : "v0", "v31", "memory");
    }
    float total;
    asm volatile("vfmv.f.s %0, v31" : "=f"(total) : : "memory");
    sq[c] = total;
    variance[c] = total * (1.0f / 32.0f);
  }
  for (int c = 0; c < 512; c++) {
    inv[c] = 1.0f / sqrtf(variance[c] + 0.00001);
  }
  asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"((size_t)512));
  size_t c = 0;
  for (; c + 4 * vl <= 512; c += 4 * vl) {
    asm volatile("vle32.v v0, (%[src])\n\t"
                 :
                 : [src] "r"(&input[0][c] + 0 * vl)
                 : "v0", "v1", "v2", "v3", "memory");
    asm volatile("vle32.v v4, (%[src])\n\t"
                 :
                 : [src] "r"(&input[0][c] + 1 * vl)
                 : "v4", "v5", "v6", "v7", "memory");
    asm volatile("vle32.v v8, (%[src])\n\t"
                 :
                 : [src] "r"(&input[0][c] + 2 * vl)
                 : "v8", "v9", "v10", "v11", "memory");
    asm volatile("vle32.v v12, (%[src])\n\t"
                 :
                 : [src] "r"(&input[0][c] + 3 * vl)
                 : "v12", "v13", "v14", "v15", "memory");
    asm volatile(
        "vle32.v v16, (%[avg])\n\t"
        "vfsub.vv v0, v0, v16\n\t"
        "vle32.v v16, (%[inverse])\n\t"
        "vfmul.vv v0, v0, v16\n\t"
        "vse32.v v0, (%[norm])\n\t"
        "vle32.v v16, (%[gamma])\n\t"
        "vfmul.vv v0, v0, v16\n\t"
        "vle32.v v16, (%[beta])\n\t"
        "vfadd.vv v0, v0, v16\n\t"
        "vse32.v v0, (%[dst])\n\t"
        :
        : [avg] "r"(mean + c + 0 * vl), [inverse] "r"(inv + c + 0 * vl),
          [norm] "r"(&x_norm[0][c] + 0 * vl), [gamma] "r"(gamma + c + 0 * vl),
          [beta] "r"(beta + c + 0 * vl), [dst] "r"(&output[0][c] + 0 * vl)
        : "v0", "v1", "v2", "v3", "v16", "v17", "v18", "v19", "memory");
    asm volatile(
        "vle32.v v16, (%[avg])\n\t"
        "vfsub.vv v4, v4, v16\n\t"
        "vle32.v v16, (%[inverse])\n\t"
        "vfmul.vv v4, v4, v16\n\t"
        "vse32.v v4, (%[norm])\n\t"
        "vle32.v v16, (%[gamma])\n\t"
        "vfmul.vv v4, v4, v16\n\t"
        "vle32.v v16, (%[beta])\n\t"
        "vfadd.vv v4, v4, v16\n\t"
        "vse32.v v4, (%[dst])\n\t"
        :
        : [avg] "r"(mean + c + 1 * vl), [inverse] "r"(inv + c + 1 * vl),
          [norm] "r"(&x_norm[0][c] + 1 * vl), [gamma] "r"(gamma + c + 1 * vl),
          [beta] "r"(beta + c + 1 * vl), [dst] "r"(&output[0][c] + 1 * vl)
        : "v4", "v5", "v6", "v7", "v16", "v17", "v18", "v19", "memory");
    asm volatile(
        "vle32.v v16, (%[avg])\n\t"
        "vfsub.vv v8, v8, v16\n\t"
        "vle32.v v16, (%[inverse])\n\t"
        "vfmul.vv v8, v8, v16\n\t"
        "vse32.v v8, (%[norm])\n\t"
        "vle32.v v16, (%[gamma])\n\t"
        "vfmul.vv v8, v8, v16\n\t"
        "vle32.v v16, (%[beta])\n\t"
        "vfadd.vv v8, v8, v16\n\t"
        "vse32.v v8, (%[dst])\n\t"
        :
        : [avg] "r"(mean + c + 2 * vl), [inverse] "r"(inv + c + 2 * vl),
          [norm] "r"(&x_norm[0][c] + 2 * vl), [gamma] "r"(gamma + c + 2 * vl),
          [beta] "r"(beta + c + 2 * vl), [dst] "r"(&output[0][c] + 2 * vl)
        : "v8", "v9", "v10", "v11", "v16", "v17", "v18", "v19", "memory");
    asm volatile(
        "vle32.v v16, (%[avg])\n\t"
        "vfsub.vv v12, v12, v16\n\t"
        "vle32.v v16, (%[inverse])\n\t"
        "vfmul.vv v12, v12, v16\n\t"
        "vse32.v v12, (%[norm])\n\t"
        "vle32.v v16, (%[gamma])\n\t"
        "vfmul.vv v12, v12, v16\n\t"
        "vle32.v v16, (%[beta])\n\t"
        "vfadd.vv v12, v12, v16\n\t"
        "vse32.v v12, (%[dst])\n\t"
        :
        : [avg] "r"(mean + c + 3 * vl), [inverse] "r"(inv + c + 3 * vl),
          [norm] "r"(&x_norm[0][c] + 3 * vl), [gamma] "r"(gamma + c + 3 * vl),
          [beta] "r"(beta + c + 3 * vl), [dst] "r"(&output[0][c] + 3 * vl)
        : "v12", "v13", "v14", "v15", "v16", "v17", "v18", "v19", "memory");
  }
  for (; c < 512; c += vl) {
    asm volatile("vle32.v v0, (%[src])\n\t"
                 :
                 : [src] "r"(&input[0][c] + 0 * vl)
                 : "v0", "v1", "v2", "v3", "memory");
    asm volatile(
        "vle32.v v4, (%[avg])\n\t"
        "vfsub.vv v0, v0, v4\n\t"
        "vle32.v v4, (%[inverse])\n\t"
        "vfmul.vv v0, v0, v4\n\t"
        "vse32.v v0, (%[norm])\n\t"
        "vle32.v v4, (%[gamma])\n\t"
        "vfmul.vv v0, v0, v4\n\t"
        "vle32.v v4, (%[beta])\n\t"
        "vfadd.vv v0, v0, v4\n\t"
        "vse32.v v0, (%[dst])\n\t"
        :
        : [avg] "r"(mean + c + 0 * vl), [inverse] "r"(inv + c + 0 * vl),
          [norm] "r"(&x_norm[0][c] + 0 * vl), [gamma] "r"(gamma + c + 0 * vl),
          [beta] "r"(beta + c + 0 * vl), [dst] "r"(&output[0][c] + 0 * vl)
        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
  }

  for (int c = 0; c < 512; c++) {
    running_var[c] =
        (1.0f - 0.1f) * running_var[c] + 0.1f * (variance[c] * (32.0f / 31.0f));
  }
  for (int c = 0; c < 512; c++) {
    for (size_t n = 1; n < 32; n += vl) {
      asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                   : "=r"(vl)
                   : "r"((size_t)(32 - n)));
      asm volatile(
          "vlse32.v v0, (%[src]), %[stride]\n\t"
          "vfsub.vf v0, v0, %[avg]\n\t"
          "vfmul.vf v0, v0, %[inverse]\n\t"
          "vsse32.v v0, (%[norm]), %[stride]\n\t"
          "vfmul.vf v0, v0, %[gamma]\n\t"
          "vfadd.vf v0, v0, %[beta]\n\t"
          "vsse32.v v0, (%[dst]), %[stride]\n\t"
          :
          : [src] "r"(&input[n][c]), [norm] "r"(&x_norm[n][c]),
            [dst] "r"(&output[n][c]), [stride] "r"(stride), [avg] "f"(mean[c]),
            [inverse] "f"(inv[c]), [gamma] "f"(gamma[c]), [beta] "f"(beta[c])
          : "v0", "memory");
    }
  }
}
