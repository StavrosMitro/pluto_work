/*
 * Handwritten RVV e32/m1 translation of train.c cross_entropy_loss.
 * No Pluto output, vector-code generator, host model, unroll or fixed VLEN.
 * Finite logits, valid labels, units > 0, BATCH_SIZE > 0; disjoint buffers.
 *
 * Vector exp: FP32 Cephes approximation used by Ara exp.h.
 * Copyright 2022 ETH Zurich and University of Bologna.
 * SPDX-License-Identifier: Apache-2.0
 */
#include <math.h>
#include <stddef.h>

/* Input/result: v1. Scratch: v0, v2..v8. Does not change VL. */
#define EXP_F32M1                                                                                  \
    "vfmin.vf v2, v1, %[hi]\n\t"                                                                   \
    "vfmax.vf v2, v2, %[lo]\n\t"                                                                   \
    "vfmul.vf v3, v2, %[log2e]\n\t"                                                                \
    "vfadd.vf v3, v3, %[half]\n\t"                                                                 \
    "vfcvt.rtz.x.f.v v8, v3\n\t"                                                                   \
    "vfcvt.f.x.v v4, v8\n\t"                                                                       \
    "vmflt.vv v0, v3, v4\n\t"                                                                      \
    "vfsub.vf v5, v4, %[one]\n\t"                                                                  \
    "vmerge.vvm v3, v4, v5, v0\n\t"                                                                \
    "vfmul.vf v4, v3, %[ln2hi]\n\t"                                                                \
    "vfsub.vv v2, v2, v4\n\t"                                                                      \
    "vfmul.vf v4, v3, %[ln2lo]\n\t"                                                                \
    "vfsub.vv v2, v2, v4\n\t"                                                                      \
    "vfmul.vv v5, v2, v2\n\t"                                                                      \
    "vfmv.v.f v6, %[c0]\n\t"                                                                       \
    "vfmul.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[c1]\n\t"                                                                   \
    "vfmul.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[c2]\n\t"                                                                   \
    "vfmul.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[c3]\n\t"                                                                   \
    "vfmul.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[c4]\n\t"                                                                   \
    "vfmul.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[c5]\n\t"                                                                   \
    "vfmul.vv v6, v6, v5\n\t"                                                                      \
    "vfadd.vv v6, v6, v2\n\t"                                                                      \
    "vfadd.vf v6, v6, %[one]\n\t"                                                                  \
    "vfcvt.rtz.x.f.v v8, v3\n\t"                                                                   \
    "vadd.vx v8, v8, %[bias]\n\t"                                                                  \
    "vsll.vi v8, v8, 23\n\t"                                                                       \
    "vfmul.vv v1, v6, v8\n\t"

#define EXP_CONSTANTS                                                                              \
    [hi] "f"(88.3762626647949f), [lo] "f"(-88.3762626647949f), [log2e] "f"(1.44269504088896341f),  \
        [half] "f"(0.5f), [one] "f"(1.0f), [ln2hi] "f"(0.693359375f),                              \
        [ln2lo] "f"(-2.12194440e-4f), [c0] "f"(1.9875691500e-4f), [c1] "f"(1.3981999507e-3f),      \
        [c2] "f"(8.3334519073e-3f), [c3] "f"(4.1665795894e-2f), [c4] "f"(1.6666665459e-1f),        \
        [c5] "f"(5.0000001201e-1f), [bias] "r"(127L)

static inline __attribute__((always_inline)) size_t set_vl(size_t remaining)
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(remaining) : "memory");
    return vl;
}

static inline __attribute__((always_inline)) float maximum_chunk(const float *input, float seed)
{
    float result;
    asm volatile("vle32.v v1, (%[input])\n\t"
                 "vfmv.s.f v31, %[seed]\n\t"
                 "vfredmax.vs v31, v1, v31\n\t"
                 "vfmv.f.s %[result], v31"
                 : [result] "=f"(result)
                 : [input] "r"(input), [seed] "f"(seed)
                 : "v1", "v31", "memory");
    return result;
}

static inline __attribute__((always_inline)) float exp_sum_chunk(const float *input, float max_val,
                                                                 float seed)
{
    float result;
    asm volatile("vle32.v v1, (%[input])\n\t"
                 "vfsub.vf v1, v1, %[max_val]\n\t" EXP_F32M1 "vfmv.s.f v31, %[seed]\n\t"
                 "vfredosum.vs v31, v1, v31\n\t"
                 "vfmv.f.s %[result], v31"
                 : [result] "=f"(result)
                 : [input] "r"(input), [max_val] "f"(max_val), [seed] "f"(seed), EXP_CONSTANTS
                 : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v8", "v31", "memory");
    return result;
}

static inline __attribute__((always_inline)) void
gradient_chunk(float *output, const float *input, float max_val, float inv_sum, float inv_batch)
{
    asm volatile("vle32.v v1, (%[input])\n\t"
                 "vfsub.vf v1, v1, %[max_val]\n\t" EXP_F32M1 "vfmul.vf v1, v1, %[inv_sum]\n\t"
                 "vfmul.vf v1, v1, %[inv_batch]\n\t"
                 "vse32.v v1, (%[output])"
                 :
                 : [input] "r"(input), [output] "r"(output), [max_val] "f"(max_val),
                   [inv_sum] "f"(inv_sum), [inv_batch] "f"(inv_batch), EXP_CONSTANTS
                 : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v8", "memory");
}

static float cross_entropy_loss(float *delta_preds, const float *preds, const int *labels,
                                int units, int BATCH_SIZE)
{
    float ce_loss = 0.0f;
    const float inv_batch = 1.0f / (float)BATCH_SIZE;

    for (int p = 0; p < BATCH_SIZE; p++) {
        const float *input = preds + (size_t)p * units;
        float *output = delta_preds + (size_t)p * units;

        /* 1. Maximum. Preserve the original seed and skip class 0. */
        float max_val = input[0];
        for (size_t i = 1; i < (size_t)units;) {
            size_t vl = set_vl((size_t)units - i);
            max_val = maximum_chunk(input + i, max_val);
            i += vl;
        }

        /* 2. Sum of exp. Ordered reduction, carrying the seed across chunks. */
        float esum = 0.0f;
        for (size_t i = 0; i < (size_t)units;) {
            size_t vl = set_vl((size_t)units - i);
            esum = exp_sum_chunk(input + i, max_val, esum);
            i += vl;
        }

        /* 3. Same loss formula as train.c, with scalar exp/log/division. */
        float label_probability = expf(input[labels[p]] - max_val) / esum;
        ce_loss += -logf(label_probability);

        /* 4. All non-label gradients: probability * inv_batch. */
        const float inv_sum = 1.0f / esum;
        for (size_t i = 0; i < (size_t)units;) {
            size_t vl = set_vl((size_t)units - i);
            gradient_chunk(output + i, input + i, max_val, inv_sum, inv_batch);
            i += vl;
        }

        /* Label gradient uses the scalar probability already computed above.
         * No vid.v, vector mask generation or subtraction after scaling. */
        output[labels[p]] = (label_probability - 1.0f) * inv_batch;
    }

    return ce_loss / BATCH_SIZE;
}

#undef EXP_F32M1
#undef EXP_CONSTANTS
