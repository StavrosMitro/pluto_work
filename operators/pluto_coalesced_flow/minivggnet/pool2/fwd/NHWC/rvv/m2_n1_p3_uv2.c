/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=2, factors=(1, 3, 2), reserved physical registers=28.
 */
#include <stddef.h>

void mp_pool2_nhwc_batch32(const float input[restrict 524288], float output[restrict 131072],
                           int indices[restrict 131072])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl) : "r"((size_t)64) : "memory");
    for (int p_base = 0; p_base < 64; p_base += 16) {
        for (int n = 0; n < 32; n += 1) {
            for (int p = p_base; p < p_base + 15; p += 3) {
                size_t avl = 64;
                while (avl > 0) {
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                        const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                        asm volatile("vle32.v v4, (%0)" :: "r"(window_0) : "v4", "v5", "memory");
                        asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                        const size_t output_1 = (n) * 4096 + (((p + 1) / 8) * 8 + ((p + 1) % 8)) * 64 + (c);
                        const float *window_1 = input + (n) * 16384 + (((p + 1) / 8) * 32 + 2 * ((p + 1) % 8)) * 64 + (c);
                        asm volatile("vle32.v v8, (%0)" :: "r"(window_1) : "v8", "v9", "memory");
                        asm volatile("vmv.v.i v10, 0" :: : "v10", "v11");
                        const size_t output_2 = (n) * 4096 + (((p + 2) / 8) * 8 + ((p + 2) % 8)) * 64 + (c);
                        const float *window_2 = input + (n) * 16384 + (((p + 2) / 8) * 32 + 2 * ((p + 2) % 8)) * 64 + (c);
                        asm volatile("vle32.v v12, (%0)" :: "r"(window_2) : "v12", "v13", "memory");
                        asm volatile("vmv.v.i v14, 0" :: : "v14", "v15");
                        const size_t output_3 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c + 1 * vl);
                        const float *window_3 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c + 1 * vl);
                        asm volatile("vle32.v v16, (%0)" :: "r"(window_3) : "v16", "v17", "memory");
                        asm volatile("vmv.v.i v18, 0" :: : "v18", "v19");
                        const size_t output_4 = (n) * 4096 + (((p + 1) / 8) * 8 + ((p + 1) % 8)) * 64 + (c + 1 * vl);
                        const float *window_4 = input + (n) * 16384 + (((p + 1) / 8) * 32 + 2 * ((p + 1) % 8)) * 64 + (c + 1 * vl);
                        asm volatile("vle32.v v20, (%0)" :: "r"(window_4) : "v20", "v21", "memory");
                        asm volatile("vmv.v.i v22, 0" :: : "v22", "v23");
                        const size_t output_5 = (n) * 4096 + (((p + 2) / 8) * 8 + ((p + 2) % 8)) * 64 + (c + 1 * vl);
                        const float *window_5 = input + (n) * 16384 + (((p + 2) / 8) * 32 + 2 * ((p + 2) % 8)) * 64 + (c + 1 * vl);
                        asm volatile("vle32.v v24, (%0)" :: "r"(window_5) : "v24", "v25", "memory");
                        asm volatile("vmv.v.i v26, 0" :: : "v26", "v27");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 1, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                        asm volatile("vmerge.vim v14, v14, 1, v0" :: : "v14", "v15");
                        asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_3 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                        asm volatile("vmerge.vim v18, v18, 1, v0" :: : "v18", "v19");
                        asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_4 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                        asm volatile("vmerge.vim v22, v22, 1, v0" :: : "v22", "v23");
                        asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_5 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                        asm volatile("vmerge.vim v26, v26, 1, v0" :: : "v26", "v27");
                        asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 2, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                        asm volatile("vmerge.vim v14, v14, 2, v0" :: : "v14", "v15");
                        asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_3 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                        asm volatile("vmerge.vim v18, v18, 2, v0" :: : "v18", "v19");
                        asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_4 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                        asm volatile("vmerge.vim v22, v22, 2, v0" :: : "v22", "v23");
                        asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_5 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                        asm volatile("vmerge.vim v26, v26, 2, v0" :: : "v26", "v27");
                        asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 3, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                        asm volatile("vmerge.vim v14, v14, 3, v0" :: : "v14", "v15");
                        asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_3 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                        asm volatile("vmerge.vim v18, v18, 3, v0" :: : "v18", "v19");
                        asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_4 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                        asm volatile("vmerge.vim v22, v22, 3, v0" :: : "v22", "v23");
                        asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_5 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                        asm volatile("vmerge.vim v26, v26, 3, v0" :: : "v26", "v27");
                        asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                        asm volatile("vse32.v v4, (%0)" :: "r"(output + output_0) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(indices + output_0) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(output + output_1) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(indices + output_1) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(output + output_2) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(indices + output_2) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(output + output_3) : "memory");
                        asm volatile("vse32.v v18, (%0)" :: "r"(indices + output_3) : "memory");
                        asm volatile("vse32.v v20, (%0)" :: "r"(output + output_4) : "memory");
                        asm volatile("vse32.v v22, (%0)" :: "r"(indices + output_4) : "memory");
                        asm volatile("vse32.v v24, (%0)" :: "r"(output + output_5) : "memory");
                        asm volatile("vse32.v v26, (%0)" :: "r"(indices + output_5) : "memory");
                        avl -= 2 * vl;
                        continue;
                    }
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0) : "v4", "v5", "memory");
                    asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                    const size_t output_1 = (n) * 4096 + (((p + 1) / 8) * 8 + ((p + 1) % 8)) * 64 + (c);
                    const float *window_1 = input + (n) * 16384 + (((p + 1) / 8) * 32 + 2 * ((p + 1) % 8)) * 64 + (c);
                    asm volatile("vle32.v v8, (%0)" :: "r"(window_1) : "v8", "v9", "memory");
                    asm volatile("vmv.v.i v10, 0" :: : "v10", "v11");
                    const size_t output_2 = (n) * 4096 + (((p + 2) / 8) * 8 + ((p + 2) % 8)) * 64 + (c);
                    const float *window_2 = input + (n) * 16384 + (((p + 2) / 8) * 32 + 2 * ((p + 2) % 8)) * 64 + (c);
                    asm volatile("vle32.v v12, (%0)" :: "r"(window_2) : "v12", "v13", "memory");
                    asm volatile("vmv.v.i v14, 0" :: : "v14", "v15");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 64) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 64) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 1, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 64) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 1, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1024) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1024) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 2, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 1024) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 2, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1088) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1088) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 3, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_2 + 1088) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 3, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vse32.v v4, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(indices + output_0) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(output + output_1) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(indices + output_1) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(output + output_2) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(indices + output_2) : "memory");
                    avl -= vl;
                }
            }
            {
                const int p = p_base + 15;
                size_t avl = 64;
                while (avl > 0) {
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                        const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                        asm volatile("vle32.v v4, (%0)" :: "r"(window_0) : "v4", "v5", "memory");
                        asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                        const size_t output_1 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c + 1 * vl);
                        const float *window_1 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c + 1 * vl);
                        asm volatile("vle32.v v8, (%0)" :: "r"(window_1) : "v8", "v9", "memory");
                        asm volatile("vmv.v.i v10, 0" :: : "v10", "v11");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 64) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 1, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1024) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 2, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                        asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                        asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                        asm volatile("vle32.v v2, (%0)" :: "r"(window_1 + 1088) : "v2", "v3", "memory");
                        asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                        asm volatile("vmerge.vim v10, v10, 3, v0" :: : "v10", "v11");
                        asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                        asm volatile("vse32.v v4, (%0)" :: "r"(output + output_0) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(indices + output_0) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(output + output_1) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(indices + output_1) : "memory");
                        avl -= 2 * vl;
                        continue;
                    }
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0) : "v4", "v5", "memory");
                    asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 64) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1024) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vle32.v v2, (%0)" :: "r"(window_0 + 1088) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vse32.v v4, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(indices + output_0) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
