#include <stddef.h>
#include <stdint.h>

/* Generated unroll of the handwritten four-pixel mask/merge algorithm.
 * LLC tiling is unchanged. No host model; exact spatial/batch remainders.
 * Aligned LMUL groups hold max/index pairs and one shared candidate.
 * All scalar address/offset calculations are C; asm is RVV only.
 */
void mp_pool2_nhwc_batch32(const float input[restrict 524288],
    float output[restrict 131072], int indices[restrict 131072]) {
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
        : "=r"(vl) : "r"((size_t)(64)) : "memory");
    /* Power-of-two pooling spans have only full strips at the selected profiles. */
    for (int tile_n = 0; tile_n < 2; tile_n++) {
        for (int n_base = 0; n_base < 16; n_base += 2) {
            for (int out_y_base = 0; out_y_base < 6; out_y_base += 3) {
                for (int out_x_base = 0; out_x_base < 8; out_x_base += 1) {
                    size_t c = 0;
                    for (; c < 64; c += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + out_y_base * 2048 + out_x_base * 128 + c;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        /* 6 live max/index pairs, LMUL 2; 28 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vle32.v v2, (%[pixel])\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_0)
                            : "v2", "v3", "v14", "v15", "memory");
                        const float *pixel_0_1 = in_base + 2048;
                        asm volatile(
                            "vle32.v v4, (%[pixel])\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_1)
                            : "v4", "v5", "v16", "v17", "memory");
                        const float *pixel_0_2 = in_base + 4096;
                        asm volatile(
                            "vle32.v v6, (%[pixel])\n\t"
                            "vmv.v.i v18, 0\n\t"
                            : : [pixel] "r"(pixel_0_2)
                            : "v6", "v7", "v18", "v19", "memory");
                        const float *pixel_0_3 = in_base + 16384;
                        asm volatile(
                            "vle32.v v8, (%[pixel])\n\t"
                            "vmv.v.i v20, 0\n\t"
                            : : [pixel] "r"(pixel_0_3)
                            : "v8", "v9", "v20", "v21", "memory");
                        const float *pixel_0_4 = in_base + 18432;
                        asm volatile(
                            "vle32.v v10, (%[pixel])\n\t"
                            "vmv.v.i v22, 0\n\t"
                            : : [pixel] "r"(pixel_0_4)
                            : "v10", "v11", "v22", "v23", "memory");
                        const float *pixel_0_5 = in_base + 20480;
                        asm volatile(
                            "vle32.v v12, (%[pixel])\n\t"
                            "vmv.v.i v24, 0\n\t"
                            : : [pixel] "r"(pixel_0_5)
                            : "v12", "v13", "v24", "v25", "memory");
                        const float *pixel_1_0 = in_base + 64;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_0)
                            : "v0", "v30", "v31", "v14", "v15", "v2", "v3", "memory");
                        const float *pixel_1_1 = in_base + 2112;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_1)
                            : "v0", "v30", "v31", "v16", "v17", "v4", "v5", "memory");
                        const float *pixel_1_2 = in_base + 4160;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v18, v18, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_2)
                            : "v0", "v30", "v31", "v18", "v19", "v6", "v7", "memory");
                        const float *pixel_1_3 = in_base + 16448;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v20, v20, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_3)
                            : "v0", "v30", "v31", "v20", "v21", "v8", "v9", "memory");
                        const float *pixel_1_4 = in_base + 18496;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v10, v30\n\t"
                            "vmerge.vim v22, v22, 1, v0\n\t"
                            "vmerge.vvm v10, v10, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_4)
                            : "v0", "v30", "v31", "v22", "v23", "v10", "v11", "memory");
                        const float *pixel_1_5 = in_base + 20544;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v12, v30\n\t"
                            "vmerge.vim v24, v24, 1, v0\n\t"
                            "vmerge.vvm v12, v12, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_5)
                            : "v0", "v30", "v31", "v24", "v25", "v12", "v13", "memory");
                        const float *pixel_2_0 = in_base + 1024;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_0)
                            : "v0", "v30", "v31", "v14", "v15", "v2", "v3", "memory");
                        const float *pixel_2_1 = in_base + 3072;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_1)
                            : "v0", "v30", "v31", "v16", "v17", "v4", "v5", "memory");
                        const float *pixel_2_2 = in_base + 5120;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v18, v18, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_2)
                            : "v0", "v30", "v31", "v18", "v19", "v6", "v7", "memory");
                        const float *pixel_2_3 = in_base + 17408;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v20, v20, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_3)
                            : "v0", "v30", "v31", "v20", "v21", "v8", "v9", "memory");
                        const float *pixel_2_4 = in_base + 19456;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v10, v30\n\t"
                            "vmerge.vim v22, v22, 2, v0\n\t"
                            "vmerge.vvm v10, v10, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_4)
                            : "v0", "v30", "v31", "v22", "v23", "v10", "v11", "memory");
                        const float *pixel_2_5 = in_base + 21504;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v12, v30\n\t"
                            "vmerge.vim v24, v24, 2, v0\n\t"
                            "vmerge.vvm v12, v12, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_5)
                            : "v0", "v30", "v31", "v24", "v25", "v12", "v13", "memory");
                        const float *pixel_3_0 = in_base + 1088;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_0)
                            : "v0", "v30", "v31", "v14", "v15", "v2", "v3", "memory");
                        const float *pixel_3_1 = in_base + 3136;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_1)
                            : "v0", "v30", "v31", "v16", "v17", "v4", "v5", "memory");
                        const float *pixel_3_2 = in_base + 5184;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v18, v18, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_2)
                            : "v0", "v30", "v31", "v18", "v19", "v6", "v7", "memory");
                        const float *pixel_3_3 = in_base + 17472;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v20, v20, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_3)
                            : "v0", "v30", "v31", "v20", "v21", "v8", "v9", "memory");
                        const float *pixel_3_4 = in_base + 19520;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v10, v30\n\t"
                            "vmerge.vim v22, v22, 3, v0\n\t"
                            "vmerge.vvm v10, v10, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_4)
                            : "v0", "v30", "v31", "v22", "v23", "v10", "v11", "memory");
                        const float *pixel_3_5 = in_base + 21568;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v12, v30\n\t"
                            "vmerge.vim v24, v24, 3, v0\n\t"
                            "vmerge.vvm v12, v12, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_5)
                            : "v0", "v30", "v31", "v24", "v25", "v12", "v13", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 512;
                        int *idx_1 = idx_base + 512;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 1024;
                        int *idx_2 = idx_base + 1024;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v18, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 4096;
                        int *idx_3 = idx_base + 4096;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v20, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 4608;
                        int *idx_4 = idx_base + 4608;
                        asm volatile(
                            "vse32.v v10, (%[out])\n\t"
                            "vse32.v v22, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 5120;
                        int *idx_5 = idx_base + 5120;
                        asm volatile(
                            "vse32.v v12, (%[out])\n\t"
                            "vse32.v v24, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                    }
                }
            }
            {
                const int out_y_base = 6; /* Exact remainder, no padded work. */
                for (int out_x_base = 0; out_x_base < 8; out_x_base += 1) {
                    size_t c = 0;
                    for (; c < 64; c += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + out_y_base * 2048 + out_x_base * 128 + c;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        /* 4 live max/index pairs, LMUL 2; 20 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vle32.v v2, (%[pixel])\n\t"
                            "vmv.v.i v10, 0\n\t"
                            : : [pixel] "r"(pixel_0_0)
                            : "v2", "v3", "v10", "v11", "memory");
                        const float *pixel_0_1 = in_base + 2048;
                        asm volatile(
                            "vle32.v v4, (%[pixel])\n\t"
                            "vmv.v.i v12, 0\n\t"
                            : : [pixel] "r"(pixel_0_1)
                            : "v4", "v5", "v12", "v13", "memory");
                        const float *pixel_0_2 = in_base + 16384;
                        asm volatile(
                            "vle32.v v6, (%[pixel])\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_2)
                            : "v6", "v7", "v14", "v15", "memory");
                        const float *pixel_0_3 = in_base + 18432;
                        asm volatile(
                            "vle32.v v8, (%[pixel])\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_3)
                            : "v8", "v9", "v16", "v17", "memory");
                        const float *pixel_1_0 = in_base + 64;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v10, v10, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_0)
                            : "v0", "v30", "v31", "v10", "v11", "v2", "v3", "memory");
                        const float *pixel_1_1 = in_base + 2112;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v12, v12, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_1)
                            : "v0", "v30", "v31", "v12", "v13", "v4", "v5", "memory");
                        const float *pixel_1_2 = in_base + 16448;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_2)
                            : "v0", "v30", "v31", "v14", "v15", "v6", "v7", "memory");
                        const float *pixel_1_3 = in_base + 18496;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_1_3)
                            : "v0", "v30", "v31", "v16", "v17", "v8", "v9", "memory");
                        const float *pixel_2_0 = in_base + 1024;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v10, v10, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_0)
                            : "v0", "v30", "v31", "v10", "v11", "v2", "v3", "memory");
                        const float *pixel_2_1 = in_base + 3072;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v12, v12, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_1)
                            : "v0", "v30", "v31", "v12", "v13", "v4", "v5", "memory");
                        const float *pixel_2_2 = in_base + 17408;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_2)
                            : "v0", "v30", "v31", "v14", "v15", "v6", "v7", "memory");
                        const float *pixel_2_3 = in_base + 19456;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_2_3)
                            : "v0", "v30", "v31", "v16", "v17", "v8", "v9", "memory");
                        const float *pixel_3_0 = in_base + 1088;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v2, v30\n\t"
                            "vmerge.vim v10, v10, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_0)
                            : "v0", "v30", "v31", "v10", "v11", "v2", "v3", "memory");
                        const float *pixel_3_1 = in_base + 3136;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v4, v30\n\t"
                            "vmerge.vim v12, v12, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_1)
                            : "v0", "v30", "v31", "v12", "v13", "v4", "v5", "memory");
                        const float *pixel_3_2 = in_base + 17472;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v6, v30\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_2)
                            : "v0", "v30", "v31", "v14", "v15", "v6", "v7", "memory");
                        const float *pixel_3_3 = in_base + 19520;
                        asm volatile(
                            "vle32.v v30, (%[pixel])\n\t"
                            "vmflt.vv v0, v8, v30\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v30, v0\n\t"
                            : : [pixel] "r"(pixel_3_3)
                            : "v0", "v30", "v31", "v16", "v17", "v8", "v9", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v10, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 512;
                        int *idx_1 = idx_base + 512;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v12, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 4096;
                        int *idx_2 = idx_base + 4096;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 4608;
                        int *idx_3 = idx_base + 4608;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                    }
                }
            }
        }
    }
}
