#ifndef PLUTO_CONV2_2_FLAT_COMPACT_H
#define PLUTO_CONV2_2_FLAT_COMPACT_H

#include "../memcpy_vec.h"
#include <stddef.h>
#include <string.h>

/* TileMind's separate FLAT compaction, specialized to conv2_2. */
static __attribute__((noinline)) void flat_compact(
    const float stream[2048][288], float dense[32][64][16][16])
{
#ifdef __riscv_vector
    asm volatile("vsetvli zero, %0, e32, m8, ta, ma"
                 :: "r"((size_t)16) : "memory");
#endif
    for (int n = 0; n < 32; ++n)
        for (int channel = 0; channel < 64; ++channel)
            for (int h = 0; h < 16; ++h) {
                const float *src = &stream[64 * n + channel][18 * h];
                float *dst = dense[n][channel][h];
#ifdef __riscv_vector
                asm volatile("vle32.v v8, (%0)\n\tvse32.v v8, (%1)"
                             :: "r"(src), "r"(dst)
                             : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
#else
                memcpy_vectorized_f32(dst, src, sizeof dense[n][channel][h] / sizeof(float));
#endif
            }
}

static void flat_reference_output(const float stream[2048][288],
                                  float dense[32][64][16][16])
{
    for (int n = 0; n < 32; ++n)
        for (int channel = 0; channel < 64; ++channel)
            for (int h = 0; h < 16; ++h)
                for (int w = 0; w < 16; ++w)
                    dense[n][channel][h][w] = stream[64 * n + channel][18 * h + w];
}

#endif
