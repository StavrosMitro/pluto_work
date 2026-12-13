/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=1, factors=(1, 1, 8, 1), reserved physical registers=19.
 */
#include <stddef.h>

void mp_pool2_nchw_backward_batch32(const float d_output[restrict 131072],
                                    const int indices[restrict 131072],
                                    float d_input[restrict 524288])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)8) : "memory");
    asm volatile("vmv.v.i v1, 0" :: : "v1");
    for (int c_tile = 0; c_tile < 2; ++c_tile) {
        for (int n = 0; n < 32; n += 1) {
            for (int c = 32 * c_tile; c < 32 * c_tile + 32; c += 1) {
                for (int out_y = 0; out_y < 8; out_y += 8) {
                    size_t avl = 8;
                    while (avl > 0) {
                        const size_t out_x = 8 - avl;
                        const size_t output_0 = (n) * 4096 + (c) * 64 + (out_y) * 8 + (out_x);
                        float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v3, (%0)" :: "r"(d_output + output_0) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)" :: "r"(indices + output_0) : "v4", "memory");
                        const size_t output_1 = (n) * 4096 + (c) * 64 + (out_y + 1) * 8 + (out_x);
                        float *window_1 = d_input + (n) * 16384 + (c) * 256 + (out_y + 1) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v5, (%0)" :: "r"(d_output + output_1) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)" :: "r"(indices + output_1) : "v6", "memory");
                        const size_t output_2 = (n) * 4096 + (c) * 64 + (out_y + 2) * 8 + (out_x);
                        float *window_2 = d_input + (n) * 16384 + (c) * 256 + (out_y + 2) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v7, (%0)" :: "r"(d_output + output_2) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)" :: "r"(indices + output_2) : "v8", "memory");
                        const size_t output_3 = (n) * 4096 + (c) * 64 + (out_y + 3) * 8 + (out_x);
                        float *window_3 = d_input + (n) * 16384 + (c) * 256 + (out_y + 3) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v9, (%0)" :: "r"(d_output + output_3) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)" :: "r"(indices + output_3) : "v10", "memory");
                        const size_t output_4 = (n) * 4096 + (c) * 64 + (out_y + 4) * 8 + (out_x);
                        float *window_4 = d_input + (n) * 16384 + (c) * 256 + (out_y + 4) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v11, (%0)" :: "r"(d_output + output_4) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)" :: "r"(indices + output_4) : "v12", "memory");
                        const size_t output_5 = (n) * 4096 + (c) * 64 + (out_y + 5) * 8 + (out_x);
                        float *window_5 = d_input + (n) * 16384 + (c) * 256 + (out_y + 5) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v13, (%0)" :: "r"(d_output + output_5) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)" :: "r"(indices + output_5) : "v14", "memory");
                        const size_t output_6 = (n) * 4096 + (c) * 64 + (out_y + 6) * 8 + (out_x);
                        float *window_6 = d_input + (n) * 16384 + (c) * 256 + (out_y + 6) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v15, (%0)" :: "r"(d_output + output_6) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)" :: "r"(indices + output_6) : "v16", "memory");
                        const size_t output_7 = (n) * 4096 + (c) * 64 + (out_y + 7) * 8 + (out_x);
                        float *window_7 = d_input + (n) * 16384 + (c) * 256 + (out_y + 7) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v17, (%0)" :: "r"(d_output + output_7) : "v17", "memory");
                        asm volatile("vle32.v v18, (%0)" :: "r"(indices + output_7) : "v18", "memory");
                        asm volatile("vmseq.vi v0, v4, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v6, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v5, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v7, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v10, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v9, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v11, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_4), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v14, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v13, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_5), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v15, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_6), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v18, 0" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v17, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_7), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v4, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v6, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v5, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v7, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v10, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v9, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v11, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_4 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v14, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v13, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_5 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v15, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_6 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v18, 1" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v17, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_7 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v4, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v6, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v5, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v7, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_2 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v10, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v9, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_3 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v11, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_4 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v14, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v13, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_5 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v15, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_6 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v18, 2" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v17, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_7 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v4, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v3, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v6, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v5, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v7, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_2 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v10, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v9, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_3 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v11, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_4 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v14, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v13, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_5 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v15, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_6 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v18, 3" :: : "v0");
                        asm volatile("vmerge.vvm v2, v1, v17, v0" :: : "v2");
                        asm volatile("vsse32.v v2, (%0), %1" :: "r"(window_7 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
    }
}
