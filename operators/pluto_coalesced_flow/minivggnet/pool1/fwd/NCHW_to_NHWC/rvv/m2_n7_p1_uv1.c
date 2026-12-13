/* Generated from the simple.c lowering and Pluto tile bounds.
 * LMUL=2, factors=(7, 1, 1), reserved physical registers=32.
 */
#include <stddef.h>

void mp_pool1_nchw_to_nhwc_batch32(const float input[restrict 1048576],
                                   float output[restrict 262144], int indices[restrict 262144])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl) : "r"((size_t)32) : "memory");
    for (int p_base = 0; p_base < 256; p_base += 16) {
        for (int n = 0; n < 28; n += 7) {
            for (int p = p_base; p < p_base + 16; p += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    const size_t output_0 = (n) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_0 = input + (n) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)1024 * sizeof(float)) : "v4", "v5", "memory");
                    asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                    const size_t output_1 = (n + 1) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_1 = input + (n + 1) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v8, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v8", "v9", "memory");
                    asm volatile("vmv.v.i v10, 0" :: : "v10", "v11");
                    const size_t output_2 = (n + 2) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_2 = input + (n + 2) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v12, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)1024 * sizeof(float)) : "v12", "v13", "memory");
                    asm volatile("vmv.v.i v14, 0" :: : "v14", "v15");
                    const size_t output_3 = (n + 3) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_3 = input + (n + 3) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v16, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)1024 * sizeof(float)) : "v16", "v17", "memory");
                    asm volatile("vmv.v.i v18, 0" :: : "v18", "v19");
                    const size_t output_4 = (n + 4) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_4 = input + (n + 4) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v20, (%0), %1" :: "r"(window_4), "r"((ptrdiff_t)1024 * sizeof(float)) : "v20", "v21", "memory");
                    asm volatile("vmv.v.i v22, 0" :: : "v22", "v23");
                    const size_t output_5 = (n + 5) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_5 = input + (n + 5) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v24, (%0), %1" :: "r"(window_5), "r"((ptrdiff_t)1024 * sizeof(float)) : "v24", "v25", "memory");
                    asm volatile("vmv.v.i v26, 0" :: : "v26", "v27");
                    const size_t output_6 = (n + 6) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_6 = input + (n + 6) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v28, (%0), %1" :: "r"(window_6), "r"((ptrdiff_t)1024 * sizeof(float)) : "v28", "v29", "memory");
                    asm volatile("vmv.v.i v30, 0" :: : "v30", "v31");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 1, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 1, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 1, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_4 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                    asm volatile("vmerge.vim v22, v22, 1, v0" :: : "v22", "v23");
                    asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_5 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                    asm volatile("vmerge.vim v26, v26, 1, v0" :: : "v26", "v27");
                    asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_6 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v28, v2" :: : "v0");
                    asm volatile("vmerge.vim v30, v30, 1, v0" :: : "v30", "v31");
                    asm volatile("vmerge.vvm v28, v28, v2, v0" :: : "v28", "v29");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 2, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 2, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 2, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_4 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                    asm volatile("vmerge.vim v22, v22, 2, v0" :: : "v22", "v23");
                    asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_5 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                    asm volatile("vmerge.vim v26, v26, 2, v0" :: : "v26", "v27");
                    asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_6 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v28, v2" :: : "v0");
                    asm volatile("vmerge.vim v30, v30, 2, v0" :: : "v30", "v31");
                    asm volatile("vmerge.vvm v28, v28, v2, v0" :: : "v28", "v29");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 3, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 3, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 3, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_4 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v20, v2" :: : "v0");
                    asm volatile("vmerge.vim v22, v22, 3, v0" :: : "v22", "v23");
                    asm volatile("vmerge.vvm v20, v20, v2, v0" :: : "v20", "v21");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_5 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v24, v2" :: : "v0");
                    asm volatile("vmerge.vim v26, v26, 3, v0" :: : "v26", "v27");
                    asm volatile("vmerge.vvm v24, v24, v2, v0" :: : "v24", "v25");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_6 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v28, v2" :: : "v0");
                    asm volatile("vmerge.vim v30, v30, 3, v0" :: : "v30", "v31");
                    asm volatile("vmerge.vvm v28, v28, v2, v0" :: : "v28", "v29");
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
                    asm volatile("vse32.v v28, (%0)" :: "r"(output + output_6) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(indices + output_6) : "memory");
                    avl -= vl;
                }
            }
        }
        {
            const int n = 28;
            for (int p = p_base; p < p_base + 16; p += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    const size_t output_0 = (n) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_0 = input + (n) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v4, (%0), %1" :: "r"(window_0), "r"((ptrdiff_t)1024 * sizeof(float)) : "v4", "v5", "memory");
                    asm volatile("vmv.v.i v6, 0" :: : "v6", "v7");
                    const size_t output_1 = (n + 1) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_1 = input + (n + 1) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v8, (%0), %1" :: "r"(window_1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v8", "v9", "memory");
                    asm volatile("vmv.v.i v10, 0" :: : "v10", "v11");
                    const size_t output_2 = (n + 2) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_2 = input + (n + 2) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v12, (%0), %1" :: "r"(window_2), "r"((ptrdiff_t)1024 * sizeof(float)) : "v12", "v13", "memory");
                    asm volatile("vmv.v.i v14, 0" :: : "v14", "v15");
                    const size_t output_3 = (n + 3) * 8192 + (((p) / 16) * 16 + ((p) % 16)) * 32 + (c);
                    const float *window_3 = input + (n + 3) * 32768 + (c) * 1024 + ((p) / 16) * 64 + 2 * ((p) % 16);
                    asm volatile("vlse32.v v16, (%0), %1" :: "r"(window_3), "r"((ptrdiff_t)1024 * sizeof(float)) : "v16", "v17", "memory");
                    asm volatile("vmv.v.i v18, 0" :: : "v18", "v19");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 1, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 1, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 1, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 1), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 1, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 2, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 2, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 2, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 32), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 2, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_0 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v4, v2" :: : "v0");
                    asm volatile("vmerge.vim v6, v6, 3, v0" :: : "v6", "v7");
                    asm volatile("vmerge.vvm v4, v4, v2, v0" :: : "v4", "v5");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_1 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v8, v2" :: : "v0");
                    asm volatile("vmerge.vim v10, v10, 3, v0" :: : "v10", "v11");
                    asm volatile("vmerge.vvm v8, v8, v2, v0" :: : "v8", "v9");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_2 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v12, v2" :: : "v0");
                    asm volatile("vmerge.vim v14, v14, 3, v0" :: : "v14", "v15");
                    asm volatile("vmerge.vvm v12, v12, v2, v0" :: : "v12", "v13");
                    asm volatile("vlse32.v v2, (%0), %1" :: "r"(window_3 + 33), "r"((ptrdiff_t)1024 * sizeof(float)) : "v2", "v3", "memory");
                    asm volatile("vmflt.vv v0, v16, v2" :: : "v0");
                    asm volatile("vmerge.vim v18, v18, 3, v0" :: : "v18", "v19");
                    asm volatile("vmerge.vvm v16, v16, v2, v0" :: : "v16", "v17");
                    asm volatile("vse32.v v4, (%0)" :: "r"(output + output_0) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(indices + output_0) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(output + output_1) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(indices + output_1) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(output + output_2) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(indices + output_2) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(output + output_3) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(indices + output_3) : "memory");
                    avl -= vl;
                }
            }
        }
    }
}
