/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=4, factors=(1, 2, 1, 1), reserved physical registers=28.
 */
#include <stddef.h>

void mp_pool2_nhwc_to_nchw_backward_batch32(
    const float d_output[restrict 131072], const int indices[restrict 131072],
    float d_input[restrict 524288])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma"
                 : "=r"(vl) : "r"((size_t)64) : "memory");
    asm volatile("vmv.v.i v4, 0" :: : "v4", "v5", "v6", "v7");
    for (int n = 0; n < 32; n += 1) {
        for (int out_y = 0; out_y < 8; out_y += 2) {
            for (int out_x = 0; out_x < 8; out_x += 1) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v12, (%0)" :: "r"(d_output + output_0) : "v12", "v13", "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)" :: "r"(indices + output_0) : "v16", "v17", "v18", "v19", "memory");
                    const size_t output_1 = (n) * 4096 + ((out_y + 1) * 8 + (out_x)) * 64 + (c);
                    float *window_1 = d_input + (n) * 16384 + (c) * 256 + (out_y + 1) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v20, (%0)" :: "r"(d_output + output_1) : "v20", "v21", "v22", "v23", "memory");
                    asm volatile("vle32.v v24, (%0)" :: "r"(indices + output_1) : "v24", "v25", "v26", "v27", "memory");
                    asm volatile("vmseq.vi v0, v16, 0" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v12, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v24, 0" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v20, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 1" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v12, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v24, 1" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v20, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 2" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v12, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v24, 2" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v20, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 3" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v12, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v24, 3" :: : "v0");
                    asm volatile("vmerge.vvm v8, v4, v20, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vsse32.v v8, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
