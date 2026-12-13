/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=1, factors=(1, 1, 8, 1), reserved physical registers=18.
 */
#include <stddef.h>

void mp_pool2_nchw_batch32(const float input[restrict 524288], float output[restrict 131072],
                           int indices[restrict 131072])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)8) : "memory");
    for (int c_tile = 0; c_tile < 2; ++c_tile) {
        for (int n = 0; n < 32; n += 1) {
            for (int c = 32 * c_tile; c < 32 * c_tile + 32; c += 1) {
                for (int out_y = 0; out_y < 8; out_y += 8) {
                    size_t avl = 8;
                    while (avl > 0) {
                        const size_t out_x = 8 - avl;
                        const size_t output_0 = (n) * 4096 + (c) * 64 + (out_y) * 8 + (out_x);
                        const float *window_0 = input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)2 * sizeof(float)) : "v2", "memory");
                        asm volatile("vmv.v.i v3, 0" :: : "v3");
                        const size_t output_1 = (n) * 4096 + (c) * 64 + (out_y + 1) * 8 + (out_x);
                        const float *window_1 = input + (n) * 16384 + (c) * 256 + (out_y + 1) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v4, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)2 * sizeof(float)) : "v4", "memory");
                        asm volatile("vmv.v.i v5, 0" :: : "v5");
                        const size_t output_2 = (n) * 4096 + (c) * 64 + (out_y + 2) * 8 + (out_x);
                        const float *window_2 = input + (n) * 16384 + (c) * 256 + (out_y + 2) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v6, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)2 * sizeof(float)) : "v6", "memory");
                        asm volatile("vmv.v.i v7, 0" :: : "v7");
                        const size_t output_3 = (n) * 4096 + (c) * 64 + (out_y + 3) * 8 + (out_x);
                        const float *window_3 = input + (n) * 16384 + (c) * 256 + (out_y + 3) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v8, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)2 * sizeof(float)) : "v8", "memory");
                        asm volatile("vmv.v.i v9, 0" :: : "v9");
                        const size_t output_4 = (n) * 4096 + (c) * 64 + (out_y + 4) * 8 + (out_x);
                        const float *window_4 = input + (n) * 16384 + (c) * 256 + (out_y + 4) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v10, (%0), %1" :: "r"(window_4), "r"((ptrdiff_t)2 * sizeof(float)) : "v10", "memory");
                        asm volatile("vmv.v.i v11, 0" :: : "v11");
                        const size_t output_5 = (n) * 4096 + (c) * 64 + (out_y + 5) * 8 + (out_x);
                        const float *window_5 = input + (n) * 16384 + (c) * 256 + (out_y + 5) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v12, (%0), %1" :: "r"(window_5), "r"((ptrdiff_t)2 * sizeof(float)) : "v12", "memory");
                        asm volatile("vmv.v.i v13, 0" :: : "v13");
                        const size_t output_6 = (n) * 4096 + (c) * 64 + (out_y + 6) * 8 + (out_x);
                        const float *window_6 = input + (n) * 16384 + (c) * 256 + (out_y + 6) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v14, (%0), %1" :: "r"(window_6), "r"((ptrdiff_t)2 * sizeof(float)) : "v14", "memory");
                        asm volatile("vmv.v.i v15, 0" :: : "v15");
                        const size_t output_7 = (n) * 4096 + (c) * 64 + (out_y + 7) * 8 + (out_x);
                        const float *window_7 = input + (n) * 16384 + (c) * 256 + (out_y + 7) * 32 + 2 * (out_x);
                        asm volatile("vlse32.v v16, (%0), %1" :: "r"(window_7), "r"((ptrdiff_t)2 * sizeof(float)) : "v16", "memory");
                        asm volatile("vmv.v.i v17, 0" :: : "v17");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                        asm volatile("vmerge.vim v3, v3, 1, v0" :: : "v3");
                        asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v4, v1" :: : "v0");
                        asm volatile("vmerge.vim v5, v5, 1, v0" :: : "v5");
                        asm volatile("vmerge.vvm v4, v4, v1, v0" :: : "v4");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v6, v1" :: : "v0");
                        asm volatile("vmerge.vim v7, v7, 1, v0" :: : "v7");
                        asm volatile("vmerge.vvm v6, v6, v1, v0" :: : "v6");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v8, v1" :: : "v0");
                        asm volatile("vmerge.vim v9, v9, 1, v0" :: : "v9");
                        asm volatile("vmerge.vvm v8, v8, v1, v0" :: : "v8");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_4 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v10, v1" :: : "v0");
                        asm volatile("vmerge.vim v11, v11, 1, v0" :: : "v11");
                        asm volatile("vmerge.vvm v10, v10, v1, v0" :: : "v10");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_5 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v12, v1" :: : "v0");
                        asm volatile("vmerge.vim v13, v13, 1, v0" :: : "v13");
                        asm volatile("vmerge.vvm v12, v12, v1, v0" :: : "v12");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_6 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v14, v1" :: : "v0");
                        asm volatile("vmerge.vim v15, v15, 1, v0" :: : "v15");
                        asm volatile("vmerge.vvm v14, v14, v1, v0" :: : "v14");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_7 + 1), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v16, v1" :: : "v0");
                        asm volatile("vmerge.vim v17, v17, 1, v0" :: : "v17");
                        asm volatile("vmerge.vvm v16, v16, v1, v0" :: : "v16");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                        asm volatile("vmerge.vim v3, v3, 2, v0" :: : "v3");
                        asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v4, v1" :: : "v0");
                        asm volatile("vmerge.vim v5, v5, 2, v0" :: : "v5");
                        asm volatile("vmerge.vvm v4, v4, v1, v0" :: : "v4");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_2 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v6, v1" :: : "v0");
                        asm volatile("vmerge.vim v7, v7, 2, v0" :: : "v7");
                        asm volatile("vmerge.vvm v6, v6, v1, v0" :: : "v6");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_3 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v8, v1" :: : "v0");
                        asm volatile("vmerge.vim v9, v9, 2, v0" :: : "v9");
                        asm volatile("vmerge.vvm v8, v8, v1, v0" :: : "v8");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_4 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v10, v1" :: : "v0");
                        asm volatile("vmerge.vim v11, v11, 2, v0" :: : "v11");
                        asm volatile("vmerge.vvm v10, v10, v1, v0" :: : "v10");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_5 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v12, v1" :: : "v0");
                        asm volatile("vmerge.vim v13, v13, 2, v0" :: : "v13");
                        asm volatile("vmerge.vvm v12, v12, v1, v0" :: : "v12");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_6 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v14, v1" :: : "v0");
                        asm volatile("vmerge.vim v15, v15, 2, v0" :: : "v15");
                        asm volatile("vmerge.vvm v14, v14, v1, v0" :: : "v14");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_7 + 16), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v16, v1" :: : "v0");
                        asm volatile("vmerge.vim v17, v17, 2, v0" :: : "v17");
                        asm volatile("vmerge.vvm v16, v16, v1, v0" :: : "v16");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v2, v1" :: : "v0");
                        asm volatile("vmerge.vim v3, v3, 3, v0" :: : "v3");
                        asm volatile("vmerge.vvm v2, v2, v1, v0" :: : "v2");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v4, v1" :: : "v0");
                        asm volatile("vmerge.vim v5, v5, 3, v0" :: : "v5");
                        asm volatile("vmerge.vvm v4, v4, v1, v0" :: : "v4");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_2 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v6, v1" :: : "v0");
                        asm volatile("vmerge.vim v7, v7, 3, v0" :: : "v7");
                        asm volatile("vmerge.vvm v6, v6, v1, v0" :: : "v6");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_3 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v8, v1" :: : "v0");
                        asm volatile("vmerge.vim v9, v9, 3, v0" :: : "v9");
                        asm volatile("vmerge.vvm v8, v8, v1, v0" :: : "v8");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_4 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v10, v1" :: : "v0");
                        asm volatile("vmerge.vim v11, v11, 3, v0" :: : "v11");
                        asm volatile("vmerge.vvm v10, v10, v1, v0" :: : "v10");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_5 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v12, v1" :: : "v0");
                        asm volatile("vmerge.vim v13, v13, 3, v0" :: : "v13");
                        asm volatile("vmerge.vvm v12, v12, v1, v0" :: : "v12");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_6 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v14, v1" :: : "v0");
                        asm volatile("vmerge.vim v15, v15, 3, v0" :: : "v15");
                        asm volatile("vmerge.vvm v14, v14, v1, v0" :: : "v14");
                        asm volatile("vlse32.v v1, (%0), %1" :: "r"(window_7 + 17), "r"((ptrdiff_t)2 * sizeof(float)) : "v1", "memory");
                        asm volatile("vmflt.vv v0, v16, v1" :: : "v0");
                        asm volatile("vmerge.vim v17, v17, 3, v0" :: : "v17");
                        asm volatile("vmerge.vvm v16, v16, v1, v0" :: : "v16");
                        asm volatile("vse32.v v2, (%0)" :: "r"(output + output_0) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(indices + output_0) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(output + output_1) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(indices + output_1) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(output + output_2) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(indices + output_2) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(output + output_3) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(indices + output_3) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(output + output_4) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(indices + output_4) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(output + output_5) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(indices + output_5) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(output + output_6) : "memory");
                        asm volatile("vse32.v v15, (%0)" :: "r"(indices + output_6) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(output + output_7) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(indices + output_7) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
    }
}
