/* FLAT spatial stream -> dense NCHW, after the complete fwd/dInput kernel.
 * src: [planes][height][width+2], dst: [planes][height][width].
 * Supported MiniVGG widths: 16 and 32; RVV VLEN >= 128 bits.
 * Separate source/destination buffers. No allocation, no dWeights call.
 * This copy has its own m8 configuration, independent of kernel LMUL.
 */
#ifndef MINIVGG_FLAT_COMPACT_H
#define MINIVGG_FLAT_COMPACT_H
#include <stddef.h>

static __attribute__((noinline)) void minivgg_flat_compact(
    const float *restrict src, float *restrict dst,
    size_t planes, size_t height, size_t width)
{
#ifdef __riscv_vector
    /* m8 holds a whole supported row even at VLEN=128. Configure once.
     * This function changes VL/vtype; a subsequent kernel sets its own VL.
     */
    asm volatile("vsetvli zero, %0, e32, m8, ta, ma"
                 : : "r"(width) : "memory");
#endif
    for (size_t row = 0; row < planes * height; ++row) {
#ifdef __riscv_vector
        asm volatile("vle32.v v8, (%0)\n\tvse32.v v8, (%1)"
                     : : "r"(src), "r"(dst)
                     : "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15", "memory");
#else
        for (size_t x = 0; x < width; ++x) dst[x] = src[x];
#endif
        src += width + 2;
        dst += width;
    }
}
#endif
