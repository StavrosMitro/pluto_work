#ifndef CONV2_2_MEMCPY_VEC_H
#define CONV2_2_MEMCPY_VEC_H

#include <stddef.h>

/* Adapted from Ara apps/vggnet/kernel/utils.c. The length is in floats. */
static inline void memcpy_vectorized_f32(float *dst, const float *src, size_t n_elements)
{
#if defined(__riscv_vector)
    while (n_elements > 0) {
        size_t vl;
        asm volatile(
            "vsetvli %[vl], %[avl], e32, m8, ta, ma\n\t"
            "vle32.v v16, (%[src])\n\t"
            "vse32.v v16, (%[dst])"
            : [vl] "=&r"(vl)
            : [avl] "r"(n_elements), [src] "r"(src), [dst] "r"(dst)
            : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
        src += vl;
        dst += vl;
        n_elements -= vl;
    }
#else
    for (size_t i = 0; i < n_elements; ++i)
        dst[i] = src[i];
#endif
}

#endif
