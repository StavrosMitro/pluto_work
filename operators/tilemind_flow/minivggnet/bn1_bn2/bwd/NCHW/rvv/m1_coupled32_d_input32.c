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
        size_t s = 0;
        for (; s + 32 * vl <= 1024; s += 32 * vl) {
          /* Ping-pong banks, up to 2 chunks each. */
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 0 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              0 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 1 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              1 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 2 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              2 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 3 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              3 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 0 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 1 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 4 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              4 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 5 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              5 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 2 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 3 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 6 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              6 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 7 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              7 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 4 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 5 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 8 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              8 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 9 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              9 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 6 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 7 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 10 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           10 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 11 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           11 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 8 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 9 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 12 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           12 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 13 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           13 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 10 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 11 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 14 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           14 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 15 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           15 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 12 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 13 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 16 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           16 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 17 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           17 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 14 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 15 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 18 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           18 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 19 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           19 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 16 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 17 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 20 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           20 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 21 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           21 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 18 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 19 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 22 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           22 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 23 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           23 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 20 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 21 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 24 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           24 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 25 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           25 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 22 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 23 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 26 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           26 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 27 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           27 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 24 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 25 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 28 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           28 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 29 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           29 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 26 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 27 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 30 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           30 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 31 * vl), [b] "r"(
                                                           &x_norm[n][c][s] +
                                                           31 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vv v8, v1, v0\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v8, v0, v1\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 28 * vl), [gamma] "f"(gamma[c])
              : "v0", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v3, v2\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v2, v29\n\t"
              "vfmul.vf v2, v2, %[gamma]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              "vfredosum.vs v30, v2, v30\n\t"
              "vfmul.vv v8, v2, v3\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 29 * vl), [gamma] "f"(gamma[c])
              : "v2", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v5, v4\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v4, v29\n\t"
              "vfmul.vf v4, v4, %[gamma]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              "vfredosum.vs v30, v4, v30\n\t"
              "vfmul.vv v8, v4, v5\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 30 * vl), [gamma] "f"(gamma[c])
              : "v4", "v8", "v28", "v29", "v30", "v31", "memory");
          asm volatile(
              "vfmul.vv v8, v7, v6\n\t"
              "vfredosum.vs v28, v8, v28\n\t"
              "vfredosum.vs v29, v6, v29\n\t"
              "vfmul.vf v6, v6, %[gamma]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              "vfredosum.vs v30, v6, v30\n\t"
              "vfmul.vv v8, v6, v7\n\t"
              "vfredosum.vs v31, v8, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 31 * vl), [gamma] "f"(gamma[c])
              : "v6", "v8", "v28", "v29", "v30", "v31", "memory");
        }
        for (; s < 1024; s += vl) {
          /* Ping-pong banks, up to 1 chunks each. */
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&d_output[n][c][s] + 0 * vl), [b] "r"(&x_norm[n][c][s] +
                                                              0 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vv v2, v1, v0\n\t"
              "vfredosum.vs v28, v2, v28\n\t"
              "vfredosum.vs v29, v0, v29\n\t"
              "vfmul.vf v0, v0, %[gamma]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              "vfredosum.vs v30, v0, v30\n\t"
              "vfmul.vv v2, v0, v1\n\t"
              "vfredosum.vs v31, v2, v31\n\t"
              :
              : [dst] "r"(&dxnorm[n][c][s] + 0 * vl), [gamma] "f"(gamma[c])
              : "v0", "v2", "v28", "v29", "v30", "v31", "memory");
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
        size_t s = 0;
        for (; s + 32 * vl <= 1024; s += 32 * vl) {
          /* Ping-pong banks, up to 2 chunks each. */
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 0 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            0 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 1 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            1 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 2 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            2 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 3 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            3 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 0 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 1 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 4 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            4 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 5 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            5 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 2 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 3 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 6 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            6 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 7 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            7 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 4 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 5 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 8 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            8 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 9 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            9 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 6 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 7 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 10 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             10 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 11 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             11 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 8 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 9 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 12 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             12 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 13 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             13 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 10 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 11 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 14 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             14 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 15 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             15 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 12 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 13 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 16 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             16 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 17 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             17 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 14 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 15 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 18 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             18 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 19 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             19 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 16 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 17 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 20 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             20 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 21 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             21 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 18 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 19 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 22 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             22 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 23 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             23 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 20 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 21 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 24 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             24 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 25 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             25 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 22 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 23 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 26 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             26 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 27 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             27 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 24 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 25 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 28 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             28 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vle32.v v2, (%[a])\n\t"
              "vle32.v v3, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 29 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             29 * vl)
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 26 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 27 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
          asm volatile(
              "vle32.v v4, (%[a])\n\t"
              "vle32.v v5, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 30 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             30 * vl)
              : "v4", "v5", "memory");
          asm volatile(
              "vle32.v v6, (%[a])\n\t"
              "vle32.v v7, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 31 * vl), [b] "r"(&x_norm[n][c][s] +
                                                             31 * vl)
              : "v6", "v7", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 28 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v3, v3, %[s2]\n\t"
              "vfadd.vf v3, v3, %[s1]\n\t"
              "vfmul.vf v3, v3, %[inv_m]\n\t"
              "vfsub.vv v2, v2, v3\n\t"
              "vfmul.vf v2, v2, %[inverse]\n\t"
              "vse32.v v2, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 29 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v2", "v3", "memory");
          asm volatile(
              "vfmul.vf v5, v5, %[s2]\n\t"
              "vfadd.vf v5, v5, %[s1]\n\t"
              "vfmul.vf v5, v5, %[inv_m]\n\t"
              "vfsub.vv v4, v4, v5\n\t"
              "vfmul.vf v4, v4, %[inverse]\n\t"
              "vse32.v v4, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 30 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v4", "v5", "memory");
          asm volatile(
              "vfmul.vf v7, v7, %[s2]\n\t"
              "vfadd.vf v7, v7, %[s1]\n\t"
              "vfmul.vf v7, v7, %[inv_m]\n\t"
              "vfsub.vv v6, v6, v7\n\t"
              "vfmul.vf v6, v6, %[inverse]\n\t"
              "vse32.v v6, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 31 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v6", "v7", "memory");
        }
        for (; s < 1024; s += vl) {
          /* Ping-pong banks, up to 1 chunks each. */
          asm volatile(
              "vle32.v v0, (%[a])\n\t"
              "vle32.v v1, (%[b])\n\t"
              :
              : [a] "r"(&dxnorm[n][c][s] + 0 * vl), [b] "r"(&x_norm[n][c][s] +
                                                            0 * vl)
              : "v0", "v1", "memory");
          asm volatile(
              "vfmul.vf v1, v1, %[s2]\n\t"
              "vfadd.vf v1, v1, %[s1]\n\t"
              "vfmul.vf v1, v1, %[inv_m]\n\t"
              "vfsub.vv v0, v0, v1\n\t"
              "vfmul.vf v0, v0, %[inverse]\n\t"
              "vse32.v v0, (%[dst])\n\t"
              :
              : [dst] "r"(&d_input[n][c][s] + 0 * vl), [s1] "f"(S1[c]),
                [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])
              : "v0", "v1", "memory");
        }
      }
    }
  }
}
