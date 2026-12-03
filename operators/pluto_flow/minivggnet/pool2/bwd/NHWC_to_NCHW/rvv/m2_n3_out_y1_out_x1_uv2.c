/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=2, factors=(3, 1, 1, 2), reserved physical registers=30.
 */
#include <stddef.h>

void mp_pool2_nhwc_to_nchw_backward_batch32(
    const float d_output[restrict 131072], const int indices[restrict 131072],
    float d_input[restrict 524288])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl) : "r"((size_t)64) : "memory");
    asm volatile("vmv.v.i v2, 0" :: : "v2", "v3");
    for (int n = 0; n < 30; n += 3) {
        for (int out_y = 0; out_y < 8; out_y += 1) {
            for (int out_x = 0; out_x < 8; out_x += 1) {
                size_t avl = 64;
                while (avl > 0) {
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        const size_t output_0 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                        float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v6, (%0)" :: "r"(d_output + output_0) : "v6", "v7", "memory");
                        asm volatile("vle32.v v8, (%0)" :: "r"(indices + output_0) : "v8", "v9", "memory");
                        const size_t output_1 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                        float *window_1 = d_input + (n + 1) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v10, (%0)" :: "r"(d_output + output_1) : "v10", "v11", "memory");
                        asm volatile("vle32.v v12, (%0)" :: "r"(indices + output_1) : "v12", "v13", "memory");
                        const size_t output_2 = (n + 2) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                        float *window_2 = d_input + (n + 2) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v14, (%0)" :: "r"(d_output + output_2) : "v14", "v15", "memory");
                        asm volatile("vle32.v v16, (%0)" :: "r"(indices + output_2) : "v16", "v17", "memory");
                        const size_t output_3 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c + 1 * vl);
                        float *window_3 = d_input + (n) * 16384 + (c + 1 * vl) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v18, (%0)" :: "r"(d_output + output_3) : "v18", "v19", "memory");
                        asm volatile("vle32.v v20, (%0)" :: "r"(indices + output_3) : "v20", "v21", "memory");
                        const size_t output_4 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c + 1 * vl);
                        float *window_4 = d_input + (n + 1) * 16384 + (c + 1 * vl) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v22, (%0)" :: "r"(d_output + output_4) : "v22", "v23", "memory");
                        asm volatile("vle32.v v24, (%0)" :: "r"(indices + output_4) : "v24", "v25", "memory");
                        const size_t output_5 = (n + 2) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c + 1 * vl);
                        float *window_5 = d_input + (n + 2) * 16384 + (c + 1 * vl) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v26, (%0)" :: "r"(d_output + output_5) : "v26", "v27", "memory");
                        asm volatile("vle32.v v28, (%0)" :: "r"(indices + output_5) : "v28", "v29", "memory");
                        asm volatile("vmseq.vi v0, v8, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v24, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v22, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_4), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v28, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v26, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_5), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v24, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v22, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_4 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v28, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v26, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_5 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v24, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v22, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_4 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v28, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v26, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_5 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v24, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v22, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_4 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v28, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v26, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_5 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        avl -= 2 * vl;
                        continue;
                    }
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v6, (%0)" :: "r"(d_output + output_0) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)" :: "r"(indices + output_0) : "v8", "v9", "memory");
                    const size_t output_1 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_1 = d_input + (n + 1) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v10, (%0)" :: "r"(d_output + output_1) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)" :: "r"(indices + output_1) : "v12", "v13", "memory");
                    const size_t output_2 = (n + 2) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_2 = d_input + (n + 2) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v14, (%0)" :: "r"(d_output + output_2) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)" :: "r"(indices + output_2) : "v16", "v17", "memory");
                    asm volatile("vmseq.vi v0, v8, 0" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 0" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 0" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 1" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 1" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 1" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 2" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 2" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 2" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 3" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 3" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v16, 3" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    avl -= vl;
                }
            }
        }
    }
    {
        const int n = 30;
        for (int out_y = 0; out_y < 8; out_y += 1) {
            for (int out_x = 0; out_x < 8; out_x += 1) {
                size_t avl = 64;
                while (avl > 0) {
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        const size_t output_0 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                        float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v6, (%0)" :: "r"(d_output + output_0) : "v6", "v7", "memory");
                        asm volatile("vle32.v v8, (%0)" :: "r"(indices + output_0) : "v8", "v9", "memory");
                        const size_t output_1 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                        float *window_1 = d_input + (n + 1) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v10, (%0)" :: "r"(d_output + output_1) : "v10", "v11", "memory");
                        asm volatile("vle32.v v12, (%0)" :: "r"(indices + output_1) : "v12", "v13", "memory");
                        const size_t output_2 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c + 1 * vl);
                        float *window_2 = d_input + (n) * 16384 + (c + 1 * vl) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v14, (%0)" :: "r"(d_output + output_2) : "v14", "v15", "memory");
                        asm volatile("vle32.v v16, (%0)" :: "r"(indices + output_2) : "v16", "v17", "memory");
                        const size_t output_3 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c + 1 * vl);
                        float *window_3 = d_input + (n + 1) * 16384 + (c + 1 * vl) * 256 + (out_y) * 32 + 2 * (out_x);
                        asm volatile("vle32.v v18, (%0)" :: "r"(d_output + output_3) : "v18", "v19", "memory");
                        asm volatile("vle32.v v20, (%0)" :: "r"(indices + output_3) : "v20", "v21", "memory");
                        asm volatile("vmseq.vi v0, v8, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 0" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 1" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 2" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v8, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v12, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v16, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v14, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_2 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        asm volatile("vmseq.vi v0, v20, 3" :: : "v0");
                        asm volatile("vmerge.vvm v4, v2, v18, v0" :: : "v4", "v5");
                        asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_3 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                        avl -= 2 * vl;
                        continue;
                    }
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_0 = d_input + (n) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v6, (%0)" :: "r"(d_output + output_0) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)" :: "r"(indices + output_0) : "v8", "v9", "memory");
                    const size_t output_1 = (n + 1) * 4096 + ((out_y) * 8 + (out_x)) * 64 + (c);
                    float *window_1 = d_input + (n + 1) * 16384 + (c) * 256 + (out_y) * 32 + 2 * (out_x);
                    asm volatile("vle32.v v10, (%0)" :: "r"(d_output + output_1) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)" :: "r"(indices + output_1) : "v12", "v13", "memory");
                    asm volatile("vmseq.vi v0, v8, 0" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 0" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 1" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 1" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 2" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 2" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 16), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v8, 3" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v6, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_0 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    asm volatile("vmseq.vi v0, v12, 3" :: : "v0");
                    asm volatile("vmerge.vvm v4, v2, v10, v0" :: : "v4", "v5");
                    asm volatile("vsse32.v v4, (%0), %1" :: "r"(window_1 + 17), "r"((ptrdiff_t)256 * sizeof(float)) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
