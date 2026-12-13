/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=4, factors=(3, 1, 1), reserved physical registers=32.
 */
#include <stddef.h>

void mp_pool2_nhwc_batch32(const float input[restrict 524288], float output[restrict 131072],
                           int indices[restrict 131072])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma"
                 : "=r"(vl) : "r"((size_t)64) : "memory");
    for (int p_base = 0; p_base < 64; p_base += 16) {
        for (int n = 0; n < 30; n += 3) {
            for (int p = p_base; p < p_base + 16; p += 1) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v8, (%0)" :: "r"(window_0) : "v8", "v9", "v10", "v11", "memory");
                    asm volatile("vmv.v.i v12, 0" :: : "v12", "v13", "v14", "v15");
                    const size_t output_1 = (n + 1) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_1 = input + (n + 1) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v16, (%0)" :: "r"(window_1) : "v16", "v17", "v18", "v19", "memory");
                    asm volatile("vmv.v.i v20, 0" :: : "v20", "v21", "v22", "v23");
                    const size_t output_2 = (n + 2) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_2 = input + (n + 2) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v24, (%0)" :: "r"(window_2) : "v24", "v25", "v26", "v27", "memory");
                    asm volatile("vmv.v.i v28, 0" :: : "v28", "v29", "v30", "v31");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 64) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 1, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 64) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 1, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_2 + 64) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v24, v4" :: : "v0");
                    asm volatile("vmerge.vim v28, v28, 1, v0" :: : "v28", "v29", "v30", "v31");
                    asm volatile("vmerge.vvm v24, v24, v4, v0" :: : "v24", "v25", "v26", "v27");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 1024) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 2, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 1024) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 2, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_2 + 1024) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v24, v4" :: : "v0");
                    asm volatile("vmerge.vim v28, v28, 2, v0" :: : "v28", "v29", "v30", "v31");
                    asm volatile("vmerge.vvm v24, v24, v4, v0" :: : "v24", "v25", "v26", "v27");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 1088) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 3, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 1088) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 3, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_2 + 1088) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v24, v4" :: : "v0");
                    asm volatile("vmerge.vim v28, v28, 3, v0" :: : "v28", "v29", "v30", "v31");
                    asm volatile("vmerge.vvm v24, v24, v4, v0" :: : "v24", "v25", "v26", "v27");
                    asm volatile("vse32.v v8, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(indices + output_0) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(output + output_1) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(indices + output_1) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(output + output_2) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(indices + output_2) : "memory");
                    avl -= vl;
                }
            }
        }
        {
            const int n = 30;
            for (int p = p_base; p < p_base + 16; p += 1) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t c = 64 - avl;
                    const size_t output_0 = (n) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_0 = input + (n) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v8, (%0)" :: "r"(window_0) : "v8", "v9", "v10", "v11", "memory");
                    asm volatile("vmv.v.i v12, 0" :: : "v12", "v13", "v14", "v15");
                    const size_t output_1 = (n + 1) * 4096 + (((p) / 8) * 8 + ((p) % 8)) * 64 + (c);
                    const float *window_1 = input + (n + 1) * 16384 + (((p) / 8) * 32 + 2 * ((p) % 8)) * 64 + (c);
                    asm volatile("vle32.v v16, (%0)" :: "r"(window_1) : "v16", "v17", "v18", "v19", "memory");
                    asm volatile("vmv.v.i v20, 0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 64) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 1, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 64) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 1, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 1024) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 2, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 1024) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 2, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_0 + 1088) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v8, v4" :: : "v0");
                    asm volatile("vmerge.vim v12, v12, 3, v0" :: : "v12", "v13", "v14", "v15");
                    asm volatile("vmerge.vvm v8, v8, v4, v0" :: : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v4, (%0)" :: "r"(window_1 + 1088) : "v4", "v5", "v6", "v7", "memory");
                    asm volatile("vmflt.vv v0, v16, v4" :: : "v0");
                    asm volatile("vmerge.vim v20, v20, 3, v0" :: : "v20", "v21", "v22", "v23");
                    asm volatile("vmerge.vvm v16, v16, v4, v0" :: : "v16", "v17", "v18", "v19");
                    asm volatile("vse32.v v8, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(indices + output_0) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(output + output_1) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(indices + output_1) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
