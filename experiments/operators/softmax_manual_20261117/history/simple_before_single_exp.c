/* Handwritten scalar + vector assembly, in the style of activation_layer.c.
 * The FP32 exp assembly faithfully follows Ara __exp_2xf32, including FMA and frm.
 * Copyright 2022 ETH Zurich and University of Bologna.
 * SPDX-License-Identifier: Apache-2.0
 */
#include <math.h>
#include <stddef.h>

static float cross_entropy_loss(float *delta_preds, const float *preds, const int *labels,
                                int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;

    /* Constants for the vector exp approximation. */
    const float exp_hi = 88.3762626647949f;
    const float exp_lo = -88.3762626647949f;
    const float log2e = 1.44269504088896341f;
    const float half = 0.5f;
    const float one = 1.0f;
    const float zero = 0.0f;
    const float ln2_hi = 0.693359375f;
    const float ln2_lo = -2.12194440e-4f;
    const float c0 = 1.9875691500e-4f;
    const float c1 = 1.3981999507e-3f;
    const float c2 = 8.3334519073e-3f;
    const float c3 = 4.1665795894e-2f;
    const float c4 = 1.6666665459e-1f;
    const float c5 = 5.0000001201e-1f;
    const long exponent_bias = 127;
    const long exponent_shift = 23;

    for (int p = 0; p < BATCH_SIZE; p++) {
        const float *input = preds + (size_t)p * units;
        float *delta = delta_preds + (size_t)p * units;
        size_t vl;

        /* Scalar: max_val = max(max_val, input[i]). */
        float max_val = input[0];
        for (int i = 1; i < units; i += (int)vl) {
            asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                         : "=r"(vl)
                         : "r"((size_t)(units - i))
                         : "memory");
            asm volatile("vle32.v v1, (%0)" ::"r"(input + i) : "v1", "memory");
            asm volatile("vfmv.s.f v31, %0" ::"f"(max_val) : "v31", "memory");
            asm volatile("vfredmax.vs v31, v1, v31" ::: "v31", "memory");
            asm volatile("vfmv.f.s %0, v31" : "=f"(max_val)::"memory");
        }

        /* Scalar: esum += expf(input[i] - max_val). */
        float esum = 0.0f;
        for (int i = 0; i < units; i += (int)vl) {
            asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                         : "=r"(vl)
                         : "r"((size_t)(units - i))
                         : "memory");
            asm volatile("vle32.v v1, (%0)" ::"r"(input + i) : "v1", "memory");
            asm volatile("vfsub.vf v1, v1, %0" ::"f"(max_val) : "v1", "memory");

            /* Exact FP32 __exp_2xf32 sequence from Ara exp.h.
             * x=v1, fx=v16, tmp=v13, tmp2=v14, z=v19, y=v20.
             * Float/integer reinterpretation needs no instruction. */
            asm volatile(
                "vfmv.v.f v2, %[hi]\n\t"
                "vfmv.v.f v3, %[lo]\n\t"
                "vfmv.v.f v4, %[log2e]\n\t"
                "vfmv.v.f v5, %[ln2hi]\n\t"
                "vfmv.v.f v6, %[ln2lo]\n\t"
                "vfmv.v.f v7, %[c0]\n\t"
                "vfmv.v.f v8, %[c1]\n\t"
                "vfmv.v.f v9, %[c2]\n\t"
                "vfmv.v.f v10, %[c3]\n\t"
                "vfmv.v.f v11, %[c4]\n\t"
                "vfmv.v.f v12, %[c5]\n\t"
                "vfmv.v.f v17, %[one]\n\t"
                "vfmv.v.f v18, %[zero]\n\t"
                "vfmin.vv v1, v1, v2\n\t"
                "vfmax.vv v1, v1, v3\n\t"
                "vfmv.v.f v16, %[half]\n\t"
                "vfmacc.vv v16, v1, v4\n\t"
                "vfcvt.x.f.v v22, v16\n\t"
                "vfcvt.f.x.v v13, v22\n\t"
                "vmflt.vv v0, v16, v13\n\t"
                "vmerge.vvm v14, v18, v17, v0\n\t"
                "vfsub.vv v16, v13, v14\n\t"
                "vfmul.vv v13, v16, v5\n\t"
                "vfmul.vv v19, v16, v6\n\t"
                "vfsub.vv v1, v1, v13\n\t"
                "vfsub.vv v1, v1, v19\n\t"
                "vfmul.vv v19, v1, v1\n\t"
                "vmv.v.v v20, v7\n\t"
                "vfmadd.vv v20, v1, v8\n\t"
                "vfmadd.vv v20, v1, v9\n\t"
                "vfmadd.vv v20, v1, v10\n\t"
                "vfmadd.vv v20, v1, v11\n\t"
                "vfmadd.vv v20, v1, v12\n\t"
                "vfmadd.vv v20, v19, v1\n\t"
                "vfadd.vv v20, v20, v17\n\t"
                "vfcvt.x.f.v v21, v16\n\t"
                "vmv.v.x v23, %[bias]\n\t"
                "vadd.vv v21, v21, v23\n\t"
                "vmv.v.x v24, %[shift]\n\t"
                "vsll.vv v21, v21, v24\n\t"
                "vfmul.vv v1, v20, v21"
                :
                : [hi] "f"(exp_hi), [lo] "f"(exp_lo), [log2e] "f"(log2e), [half] "f"(half),
                  [one] "f"(one), [zero] "f"(zero), [ln2hi] "f"(ln2_hi), [ln2lo] "f"(ln2_lo),
                  [c0] "f"(c0), [c1] "f"(c1), [c2] "f"(c2), [c3] "f"(c3), [c4] "f"(c4),
                  [c5] "f"(c5), [bias] "r"(exponent_bias), [shift] "r"(exponent_shift)
                : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12",
                  "v13", "v14", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24",
                  "memory");

            asm volatile("vfmv.s.f v31, %0" ::"f"(esum) : "v31", "memory");
            asm volatile("vfredosum.vs v31, v1, v31" ::: "v31", "memory");
            asm volatile("vfmv.f.s %0, v31" : "=f"(esum)::"memory");
        }

        /* Loss: scalar expf, logf and division, as in train.c. */
        float label_probability = expf(input[labels[p]] - max_val) / esum;
        ce_loss += -logf(label_probability);

        /* Scalar: delta[i] = (expf(input[i] - max_val) / esum
         *                     - (i == labels[p] ? 1.0f : 0.0f)) * inv_batch.
         * First write all non-label terms with vector assembly. */
        const float inv_esum = 1.0f / esum;
        for (int i = 0; i < units; i += (int)vl) {
            asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                         : "=r"(vl)
                         : "r"((size_t)(units - i))
                         : "memory");
            asm volatile("vle32.v v1, (%0)" ::"r"(input + i) : "v1", "memory");
            asm volatile("vfsub.vf v1, v1, %0" ::"f"(max_val) : "v1", "memory");

            /* Exact FP32 __exp_2xf32 sequence from Ara exp.h.
             * x=v1, fx=v16, tmp=v13, tmp2=v14, z=v19, y=v20.
             * Float/integer reinterpretation needs no instruction. */
            asm volatile(
                "vfmv.v.f v2, %[hi]\n\t"
                "vfmv.v.f v3, %[lo]\n\t"
                "vfmv.v.f v4, %[log2e]\n\t"
                "vfmv.v.f v5, %[ln2hi]\n\t"
                "vfmv.v.f v6, %[ln2lo]\n\t"
                "vfmv.v.f v7, %[c0]\n\t"
                "vfmv.v.f v8, %[c1]\n\t"
                "vfmv.v.f v9, %[c2]\n\t"
                "vfmv.v.f v10, %[c3]\n\t"
                "vfmv.v.f v11, %[c4]\n\t"
                "vfmv.v.f v12, %[c5]\n\t"
                "vfmv.v.f v17, %[one]\n\t"
                "vfmv.v.f v18, %[zero]\n\t"
                "vfmin.vv v1, v1, v2\n\t"
                "vfmax.vv v1, v1, v3\n\t"
                "vfmv.v.f v16, %[half]\n\t"
                "vfmacc.vv v16, v1, v4\n\t"
                "vfcvt.x.f.v v22, v16\n\t"
                "vfcvt.f.x.v v13, v22\n\t"
                "vmflt.vv v0, v16, v13\n\t"
                "vmerge.vvm v14, v18, v17, v0\n\t"
                "vfsub.vv v16, v13, v14\n\t"
                "vfmul.vv v13, v16, v5\n\t"
                "vfmul.vv v19, v16, v6\n\t"
                "vfsub.vv v1, v1, v13\n\t"
                "vfsub.vv v1, v1, v19\n\t"
                "vfmul.vv v19, v1, v1\n\t"
                "vmv.v.v v20, v7\n\t"
                "vfmadd.vv v20, v1, v8\n\t"
                "vfmadd.vv v20, v1, v9\n\t"
                "vfmadd.vv v20, v1, v10\n\t"
                "vfmadd.vv v20, v1, v11\n\t"
                "vfmadd.vv v20, v1, v12\n\t"
                "vfmadd.vv v20, v19, v1\n\t"
                "vfadd.vv v20, v20, v17\n\t"
                "vfcvt.x.f.v v21, v16\n\t"
                "vmv.v.x v23, %[bias]\n\t"
                "vadd.vv v21, v21, v23\n\t"
                "vmv.v.x v24, %[shift]\n\t"
                "vsll.vv v21, v21, v24\n\t"
                "vfmul.vv v1, v20, v21"
                :
                : [hi] "f"(exp_hi), [lo] "f"(exp_lo), [log2e] "f"(log2e), [half] "f"(half),
                  [one] "f"(one), [zero] "f"(zero), [ln2hi] "f"(ln2_hi), [ln2lo] "f"(ln2_lo),
                  [c0] "f"(c0), [c1] "f"(c1), [c2] "f"(c2), [c3] "f"(c3), [c4] "f"(c4),
                  [c5] "f"(c5), [bias] "r"(exponent_bias), [shift] "r"(exponent_shift)
                : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "v8", "v9", "v10", "v11", "v12",
                  "v13", "v14", "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "v24",
                  "memory");

            asm volatile("vfmul.vf v1, v1, %0" ::"f"(inv_esum) : "v1", "memory");
            asm volatile("vfmul.vf v1, v1, %0" ::"f"(inv_batch) : "v1", "memory");
            asm volatile("vse32.v v1, (%0)" ::"r"(delta + i) : "memory");
        }

        /* Correct the single labelled class, reusing its scalar probability.
         * This avoids vid.v and preserves subtraction before batch scaling. */
        delta[labels[p]] = (label_probability - 1.0f) * inv_batch;
    }

    return ce_loss / BATCH_SIZE;
}
