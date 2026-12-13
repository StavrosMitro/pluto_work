/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=1, factors=(1, 1, 1), reserved physical registers=4.
 */
#include <stddef.h>

void mp_pool1_nchw_batch32(const float input[restrict 1048576], float output[restrict 262144],
                           int indices[restrict 262144])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)16) : "memory");
    for (int p_base = 0; p_base < 1024; p_base += 32) {
        for (int p = p_base; p < p_base + 32; p += 1) {
            for (int out_y = 0; out_y < 16; out_y += 1) {
                size_t avl = 16;
                while (avl > 0) {
                    const size_t out_x = 16 - avl;
                    const size_t output_0 = ((p) / 32) * 8192 + ((p) % 32) * 256 + (out_y) * 16 + (out_x);
                    const float *window_0 = input + ((p) / 32) * 32768 + ((p) % 32) * 1024 + (out_y) * 64 + 2 * (out_x);
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)2 * sizeof(float)) : "v2", "memory");
                    asm volatile("vmv.v.i v3, 0" :: : "v3");
                    asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                    asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                    asm volatile("vmerge.vim v3, v3, 1, v0" :: : "v3");
                    asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                    asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 32), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                    asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                    asm volatile("vmerge.vim v3, v3, 2, v0" :: : "v3");
                    asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                    asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 33), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                    asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                    asm volatile("vmerge.vim v3, v3, 3, v0" :: : "v3");
                    asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                    asm volatile("vse32.v v2, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(indices + output_0) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
