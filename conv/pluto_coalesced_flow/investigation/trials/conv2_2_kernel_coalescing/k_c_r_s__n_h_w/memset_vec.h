#ifndef CONV2_2_MEMSET_VEC_H
#define CONV2_2_MEMSET_VEC_H

#include <stddef.h>

/* Adapted from Ara apps/vggnet/kernel/utils.c. The length is in floats. */
static __attribute__((noinline)) void memset_vectorized_zero_f32(float *dst, size_t n_elements)
{
#if defined(__riscv_vector)
    /* A nonzero destination register with rs1=x0 requests VLMAX. */
    size_t vlmax;
    asm volatile(
        "vsetvli %0, zero, e32, m8, ta, ma\n\t"
        "vmv.v.i v16, 0"
        : "=r"(vlmax)
        :
        : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");

    while (n_elements > 0) {
        size_t vl;
        asm volatile(
            "vsetvli %[vl], %[avl], e32, m8, ta, ma\n\t"
            "vse32.v v16, (%[dst])"
            : [vl] "=&r"(vl)
            : [avl] "r"(n_elements), [dst] "r"(dst)
            : "memory");
        dst += vl;
        n_elements -= vl;
    }
#else
    for (size_t i = 0; i < n_elements; ++i)
        dst[i] = 0.0f;
#endif
}

#endif
