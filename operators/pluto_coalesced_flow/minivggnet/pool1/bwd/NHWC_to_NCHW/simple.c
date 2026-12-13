/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=1, factors=(1, 1, 1), reserved physical registers=5.
 */
#include <stddef.h>

void mp_pool1_nhwc_to_nchw_backward_batch32(
    const float d_output[restrict 262144], const int indices[restrict 262144],
    float d_input[restrict 1048576])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)32) : "memory");
    asm volatile("vmv.v.i v1, 0" :: : "v1");
    for (int p_base = 0; p_base < 256; p_base += 16) {
        for (int n = 0; n < 32; n += 1) {
            for (int p = p_base; p < p_base + 16; p += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    const size_t output_0 = (n) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    float *window_0 = d_input + (n) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vle32.v v3, (%0)" :: "r"(d_output + output_0) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)" :: "r"(indices + output_0) : "v4", "memory");
                    asm volatile("vmseq.vi v0, v4, 0" :: : "v0");
                    asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                    asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)1024 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v4, 1" :: : "v0");
                    asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                    asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v4, 2" :: : "v0");
                    asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                    asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v4, 3" :: : "v0");
                    asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                    asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
