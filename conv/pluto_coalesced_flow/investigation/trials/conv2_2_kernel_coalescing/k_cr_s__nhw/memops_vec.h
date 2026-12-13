#ifndef PLUTO_MEMOPS_VEC_H
#define PLUTO_MEMOPS_VEC_H

#include <stddef.h>

/* Byte operations for harnesses and reference blobs, including unaligned buffers.
 * Keep this header with each source bundle so board builds can use a standalone copy.
 */
static inline void memset_vectorized_bytes(void *dest, unsigned char byte, size_t count)
{
    unsigned char *dst = dest;
#if defined(__riscv_vector)
    if (count == 0)
        return;

    size_t vlmax;
    asm volatile(
        "vsetvli %0, zero, e8, m8, ta, ma\n\t"
        "vmv.v.x v16, %1"
        : "=&r"(vlmax) : "r"((unsigned long)byte)
        : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23");

    while (count > 0) {
        size_t vl;
        asm volatile(
            "vsetvli %[vl], %[count], e8, m8, ta, ma\n\t"
            "vse8.v v16, (%[dst])"
            : [vl] "=&r"(vl)
            : [count] "r"(count), [dst] "r"(dst)
            : "memory");
        dst += vl;
        count -= vl;
    }
#else
    for (size_t i = 0; i < count; ++i)
        dst[i] = byte;
#endif
}

static inline void memcpy_vectorized_bytes(void *restrict dest, const void *restrict source, size_t count)
{
    unsigned char *dst = dest;
    const unsigned char *src = source;
#if defined(__riscv_vector)
    while (count > 0) {
        size_t vl;
        asm volatile(
            "vsetvli %[vl], %[count], e8, m8, ta, ma\n\t"
            "vle8.v v16, (%[src])\n\t"
            "vse8.v v16, (%[dst])"
            : [vl] "=&r"(vl)
            : [count] "r"(count), [src] "r"(src), [dst] "r"(dst)
            : "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23", "memory");
        dst += vl;
        src += vl;
        count -= vl;
    }
#else
    for (size_t i = 0; i < count; ++i)
        dst[i] = src[i];
#endif
}

#endif
