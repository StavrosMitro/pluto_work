#include <stddef.h>
#include <stdint.h>

/* Generated unroll of the handwritten four-pixel mask/merge algorithm.
 * LLC tiling is unchanged. No host model; exact spatial/batch remainders.
 * Aligned LMUL groups hold max/index pairs and one shared candidate.
 * All scalar address/offset calculations are C; asm is RVV only.
 */
void mp_pool2_nchw_batch32(const float input[restrict 524288],
    float output[restrict 131072], int indices[restrict 131072]) {
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
        : "=r"(vl) : "r"((size_t)(8)) : "memory");
    /* Power-of-two pooling spans have only full strips at the selected profiles. */
    for (int tile_n = 0; tile_n < 2; tile_n++) {
        for (int n_base = 0; n_base < 16; n_base += 1) {
            for (int c_base = 0; c_base < 60; c_base += 5) {
                for (int out_y_base = 0; out_y_base < 6; out_y_base += 3) {
                    size_t out_x = 0;
                    for (; out_x < 8; out_x += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + c_base * 256 + out_y_base * 32 + 2 * out_x;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        /* 15 live max/index pairs, LMUL 1; 32 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)8)
                            : "v1", "v16", "memory");
                        const float *pixel_0_1 = in_base + 32;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v17, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)8)
                            : "v2", "v17", "memory");
                        const float *pixel_0_2 = in_base + 64;
                        asm volatile(
                            "vlse32.v v3, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v18, 0\n\t"
                            : : [pixel] "r"(pixel_0_2), [stride] "r"((ptrdiff_t)8)
                            : "v3", "v18", "memory");
                        const float *pixel_0_3 = in_base + 256;
                        asm volatile(
                            "vlse32.v v4, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v19, 0\n\t"
                            : : [pixel] "r"(pixel_0_3), [stride] "r"((ptrdiff_t)8)
                            : "v4", "v19", "memory");
                        const float *pixel_0_4 = in_base + 288;
                        asm volatile(
                            "vlse32.v v5, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v20, 0\n\t"
                            : : [pixel] "r"(pixel_0_4), [stride] "r"((ptrdiff_t)8)
                            : "v5", "v20", "memory");
                        const float *pixel_0_5 = in_base + 320;
                        asm volatile(
                            "vlse32.v v6, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v21, 0\n\t"
                            : : [pixel] "r"(pixel_0_5), [stride] "r"((ptrdiff_t)8)
                            : "v6", "v21", "memory");
                        const float *pixel_0_6 = in_base + 512;
                        asm volatile(
                            "vlse32.v v7, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v22, 0\n\t"
                            : : [pixel] "r"(pixel_0_6), [stride] "r"((ptrdiff_t)8)
                            : "v7", "v22", "memory");
                        const float *pixel_0_7 = in_base + 544;
                        asm volatile(
                            "vlse32.v v8, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v23, 0\n\t"
                            : : [pixel] "r"(pixel_0_7), [stride] "r"((ptrdiff_t)8)
                            : "v8", "v23", "memory");
                        const float *pixel_0_8 = in_base + 576;
                        asm volatile(
                            "vlse32.v v9, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v24, 0\n\t"
                            : : [pixel] "r"(pixel_0_8), [stride] "r"((ptrdiff_t)8)
                            : "v9", "v24", "memory");
                        const float *pixel_0_9 = in_base + 768;
                        asm volatile(
                            "vlse32.v v10, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v25, 0\n\t"
                            : : [pixel] "r"(pixel_0_9), [stride] "r"((ptrdiff_t)8)
                            : "v10", "v25", "memory");
                        const float *pixel_0_10 = in_base + 800;
                        asm volatile(
                            "vlse32.v v11, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v26, 0\n\t"
                            : : [pixel] "r"(pixel_0_10), [stride] "r"((ptrdiff_t)8)
                            : "v11", "v26", "memory");
                        const float *pixel_0_11 = in_base + 832;
                        asm volatile(
                            "vlse32.v v12, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v27, 0\n\t"
                            : : [pixel] "r"(pixel_0_11), [stride] "r"((ptrdiff_t)8)
                            : "v12", "v27", "memory");
                        const float *pixel_0_12 = in_base + 1024;
                        asm volatile(
                            "vlse32.v v13, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v28, 0\n\t"
                            : : [pixel] "r"(pixel_0_12), [stride] "r"((ptrdiff_t)8)
                            : "v13", "v28", "memory");
                        const float *pixel_0_13 = in_base + 1056;
                        asm volatile(
                            "vlse32.v v14, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v29, 0\n\t"
                            : : [pixel] "r"(pixel_0_13), [stride] "r"((ptrdiff_t)8)
                            : "v14", "v29", "memory");
                        const float *pixel_0_14 = in_base + 1088;
                        asm volatile(
                            "vlse32.v v15, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v30, 0\n\t"
                            : : [pixel] "r"(pixel_0_14), [stride] "r"((ptrdiff_t)8)
                            : "v15", "v30", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v1", "memory");
                        const float *pixel_1_1 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v17, v17, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v2", "memory");
                        const float *pixel_1_2 = in_base + 65;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v18, v18, 1, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v3", "memory");
                        const float *pixel_1_3 = in_base + 257;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v19, v19, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v4", "memory");
                        const float *pixel_1_4 = in_base + 289;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v20, v20, 1, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v5", "memory");
                        const float *pixel_1_5 = in_base + 321;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v21, v21, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v6", "memory");
                        const float *pixel_1_6 = in_base + 513;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v22, v22, 1, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v7", "memory");
                        const float *pixel_1_7 = in_base + 545;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v23, v23, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v8", "memory");
                        const float *pixel_1_8 = in_base + 577;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v24, v24, 1, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v9", "memory");
                        const float *pixel_1_9 = in_base + 769;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v25, v25, 1, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v25", "v10", "memory");
                        const float *pixel_1_10 = in_base + 801;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v26, v26, 1, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v26", "v11", "memory");
                        const float *pixel_1_11 = in_base + 833;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v27, v27, 1, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v27", "v12", "memory");
                        const float *pixel_1_12 = in_base + 1025;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v13, v31\n\t"
                            "vmerge.vim v28, v28, 1, v0\n\t"
                            "vmerge.vvm v13, v13, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_12), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v28", "v13", "memory");
                        const float *pixel_1_13 = in_base + 1057;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v14, v31\n\t"
                            "vmerge.vim v29, v29, 1, v0\n\t"
                            "vmerge.vvm v14, v14, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_13), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v29", "v14", "memory");
                        const float *pixel_1_14 = in_base + 1089;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v15, v31\n\t"
                            "vmerge.vim v30, v30, 1, v0\n\t"
                            "vmerge.vvm v15, v15, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_14), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v30", "v15", "memory");
                        const float *pixel_2_0 = in_base + 16;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v1", "memory");
                        const float *pixel_2_1 = in_base + 48;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v17, v17, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v2", "memory");
                        const float *pixel_2_2 = in_base + 80;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v18, v18, 2, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v3", "memory");
                        const float *pixel_2_3 = in_base + 272;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v19, v19, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v4", "memory");
                        const float *pixel_2_4 = in_base + 304;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v20, v20, 2, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v5", "memory");
                        const float *pixel_2_5 = in_base + 336;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v21, v21, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v6", "memory");
                        const float *pixel_2_6 = in_base + 528;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v22, v22, 2, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v7", "memory");
                        const float *pixel_2_7 = in_base + 560;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v23, v23, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v8", "memory");
                        const float *pixel_2_8 = in_base + 592;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v24, v24, 2, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v9", "memory");
                        const float *pixel_2_9 = in_base + 784;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v25, v25, 2, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v25", "v10", "memory");
                        const float *pixel_2_10 = in_base + 816;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v26, v26, 2, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v26", "v11", "memory");
                        const float *pixel_2_11 = in_base + 848;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v27, v27, 2, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v27", "v12", "memory");
                        const float *pixel_2_12 = in_base + 1040;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v13, v31\n\t"
                            "vmerge.vim v28, v28, 2, v0\n\t"
                            "vmerge.vvm v13, v13, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_12), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v28", "v13", "memory");
                        const float *pixel_2_13 = in_base + 1072;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v14, v31\n\t"
                            "vmerge.vim v29, v29, 2, v0\n\t"
                            "vmerge.vvm v14, v14, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_13), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v29", "v14", "memory");
                        const float *pixel_2_14 = in_base + 1104;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v15, v31\n\t"
                            "vmerge.vim v30, v30, 2, v0\n\t"
                            "vmerge.vvm v15, v15, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_14), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v30", "v15", "memory");
                        const float *pixel_3_0 = in_base + 17;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v1", "memory");
                        const float *pixel_3_1 = in_base + 49;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v17, v17, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v2", "memory");
                        const float *pixel_3_2 = in_base + 81;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v18, v18, 3, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v3", "memory");
                        const float *pixel_3_3 = in_base + 273;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v19, v19, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v4", "memory");
                        const float *pixel_3_4 = in_base + 305;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v20, v20, 3, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v5", "memory");
                        const float *pixel_3_5 = in_base + 337;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v21, v21, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v6", "memory");
                        const float *pixel_3_6 = in_base + 529;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v22, v22, 3, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v7", "memory");
                        const float *pixel_3_7 = in_base + 561;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v23, v23, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v8", "memory");
                        const float *pixel_3_8 = in_base + 593;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v24, v24, 3, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v9", "memory");
                        const float *pixel_3_9 = in_base + 785;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v25, v25, 3, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v25", "v10", "memory");
                        const float *pixel_3_10 = in_base + 817;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v26, v26, 3, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v26", "v11", "memory");
                        const float *pixel_3_11 = in_base + 849;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v27, v27, 3, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v27", "v12", "memory");
                        const float *pixel_3_12 = in_base + 1041;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v13, v31\n\t"
                            "vmerge.vim v28, v28, 3, v0\n\t"
                            "vmerge.vvm v13, v13, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_12), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v28", "v13", "memory");
                        const float *pixel_3_13 = in_base + 1073;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v14, v31\n\t"
                            "vmerge.vim v29, v29, 3, v0\n\t"
                            "vmerge.vvm v14, v14, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_13), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v29", "v14", "memory");
                        const float *pixel_3_14 = in_base + 1105;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v15, v31\n\t"
                            "vmerge.vim v30, v30, 3, v0\n\t"
                            "vmerge.vvm v15, v15, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_14), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v30", "v15", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 8;
                        int *idx_1 = idx_base + 8;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v17, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 16;
                        int *idx_2 = idx_base + 16;
                        asm volatile(
                            "vse32.v v3, (%[out])\n\t"
                            "vse32.v v18, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 64;
                        int *idx_3 = idx_base + 64;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v19, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 72;
                        int *idx_4 = idx_base + 72;
                        asm volatile(
                            "vse32.v v5, (%[out])\n\t"
                            "vse32.v v20, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 80;
                        int *idx_5 = idx_base + 80;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v21, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                        float *out_6 = out_base + 128;
                        int *idx_6 = idx_base + 128;
                        asm volatile(
                            "vse32.v v7, (%[out])\n\t"
                            "vse32.v v22, (%[idx])\n\t"
                            : : [out] "r"(out_6), [idx] "r"(idx_6)
                            : "memory");
                        float *out_7 = out_base + 136;
                        int *idx_7 = idx_base + 136;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v23, (%[idx])\n\t"
                            : : [out] "r"(out_7), [idx] "r"(idx_7)
                            : "memory");
                        float *out_8 = out_base + 144;
                        int *idx_8 = idx_base + 144;
                        asm volatile(
                            "vse32.v v9, (%[out])\n\t"
                            "vse32.v v24, (%[idx])\n\t"
                            : : [out] "r"(out_8), [idx] "r"(idx_8)
                            : "memory");
                        float *out_9 = out_base + 192;
                        int *idx_9 = idx_base + 192;
                        asm volatile(
                            "vse32.v v10, (%[out])\n\t"
                            "vse32.v v25, (%[idx])\n\t"
                            : : [out] "r"(out_9), [idx] "r"(idx_9)
                            : "memory");
                        float *out_10 = out_base + 200;
                        int *idx_10 = idx_base + 200;
                        asm volatile(
                            "vse32.v v11, (%[out])\n\t"
                            "vse32.v v26, (%[idx])\n\t"
                            : : [out] "r"(out_10), [idx] "r"(idx_10)
                            : "memory");
                        float *out_11 = out_base + 208;
                        int *idx_11 = idx_base + 208;
                        asm volatile(
                            "vse32.v v12, (%[out])\n\t"
                            "vse32.v v27, (%[idx])\n\t"
                            : : [out] "r"(out_11), [idx] "r"(idx_11)
                            : "memory");
                        float *out_12 = out_base + 256;
                        int *idx_12 = idx_base + 256;
                        asm volatile(
                            "vse32.v v13, (%[out])\n\t"
                            "vse32.v v28, (%[idx])\n\t"
                            : : [out] "r"(out_12), [idx] "r"(idx_12)
                            : "memory");
                        float *out_13 = out_base + 264;
                        int *idx_13 = idx_base + 264;
                        asm volatile(
                            "vse32.v v14, (%[out])\n\t"
                            "vse32.v v29, (%[idx])\n\t"
                            : : [out] "r"(out_13), [idx] "r"(idx_13)
                            : "memory");
                        float *out_14 = out_base + 272;
                        int *idx_14 = idx_base + 272;
                        asm volatile(
                            "vse32.v v15, (%[out])\n\t"
                            "vse32.v v30, (%[idx])\n\t"
                            : : [out] "r"(out_14), [idx] "r"(idx_14)
                            : "memory");
                    }
                }
                {
                    const int out_y_base = 6; /* Exact remainder, no padded work. */
                    size_t out_x = 0;
                    for (; out_x < 8; out_x += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + c_base * 256 + out_y_base * 32 + 2 * out_x;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        /* 10 live max/index pairs, LMUL 1; 22 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v11, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)8)
                            : "v1", "v11", "memory");
                        const float *pixel_0_1 = in_base + 32;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v12, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)8)
                            : "v2", "v12", "memory");
                        const float *pixel_0_2 = in_base + 256;
                        asm volatile(
                            "vlse32.v v3, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v13, 0\n\t"
                            : : [pixel] "r"(pixel_0_2), [stride] "r"((ptrdiff_t)8)
                            : "v3", "v13", "memory");
                        const float *pixel_0_3 = in_base + 288;
                        asm volatile(
                            "vlse32.v v4, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_3), [stride] "r"((ptrdiff_t)8)
                            : "v4", "v14", "memory");
                        const float *pixel_0_4 = in_base + 512;
                        asm volatile(
                            "vlse32.v v5, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v15, 0\n\t"
                            : : [pixel] "r"(pixel_0_4), [stride] "r"((ptrdiff_t)8)
                            : "v5", "v15", "memory");
                        const float *pixel_0_5 = in_base + 544;
                        asm volatile(
                            "vlse32.v v6, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_5), [stride] "r"((ptrdiff_t)8)
                            : "v6", "v16", "memory");
                        const float *pixel_0_6 = in_base + 768;
                        asm volatile(
                            "vlse32.v v7, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v17, 0\n\t"
                            : : [pixel] "r"(pixel_0_6), [stride] "r"((ptrdiff_t)8)
                            : "v7", "v17", "memory");
                        const float *pixel_0_7 = in_base + 800;
                        asm volatile(
                            "vlse32.v v8, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v18, 0\n\t"
                            : : [pixel] "r"(pixel_0_7), [stride] "r"((ptrdiff_t)8)
                            : "v8", "v18", "memory");
                        const float *pixel_0_8 = in_base + 1024;
                        asm volatile(
                            "vlse32.v v9, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v19, 0\n\t"
                            : : [pixel] "r"(pixel_0_8), [stride] "r"((ptrdiff_t)8)
                            : "v9", "v19", "memory");
                        const float *pixel_0_9 = in_base + 1056;
                        asm volatile(
                            "vlse32.v v10, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v20, 0\n\t"
                            : : [pixel] "r"(pixel_0_9), [stride] "r"((ptrdiff_t)8)
                            : "v10", "v20", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v11, v11, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v1", "memory");
                        const float *pixel_1_1 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v12, v12, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v2", "memory");
                        const float *pixel_1_2 = in_base + 257;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v13, v13, 1, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v3", "memory");
                        const float *pixel_1_3 = in_base + 289;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v4", "memory");
                        const float *pixel_1_4 = in_base + 513;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v15, v15, 1, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v5", "memory");
                        const float *pixel_1_5 = in_base + 545;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v6", "memory");
                        const float *pixel_1_6 = in_base + 769;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v17, v17, 1, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v7", "memory");
                        const float *pixel_1_7 = in_base + 801;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v18, v18, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v8", "memory");
                        const float *pixel_1_8 = in_base + 1025;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v19, v19, 1, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v9", "memory");
                        const float *pixel_1_9 = in_base + 1057;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v20, v20, 1, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v10", "memory");
                        const float *pixel_2_0 = in_base + 16;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v11, v11, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v1", "memory");
                        const float *pixel_2_1 = in_base + 48;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v12, v12, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v2", "memory");
                        const float *pixel_2_2 = in_base + 272;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v13, v13, 2, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v3", "memory");
                        const float *pixel_2_3 = in_base + 304;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v4", "memory");
                        const float *pixel_2_4 = in_base + 528;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v15, v15, 2, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v5", "memory");
                        const float *pixel_2_5 = in_base + 560;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v6", "memory");
                        const float *pixel_2_6 = in_base + 784;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v17, v17, 2, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v7", "memory");
                        const float *pixel_2_7 = in_base + 816;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v18, v18, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v8", "memory");
                        const float *pixel_2_8 = in_base + 1040;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v19, v19, 2, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v9", "memory");
                        const float *pixel_2_9 = in_base + 1072;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v20, v20, 2, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v10", "memory");
                        const float *pixel_3_0 = in_base + 17;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v11, v11, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v1", "memory");
                        const float *pixel_3_1 = in_base + 49;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v12, v12, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v2", "memory");
                        const float *pixel_3_2 = in_base + 273;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v13, v13, 3, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v3", "memory");
                        const float *pixel_3_3 = in_base + 305;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v4", "memory");
                        const float *pixel_3_4 = in_base + 529;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v15, v15, 3, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v5", "memory");
                        const float *pixel_3_5 = in_base + 561;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v6", "memory");
                        const float *pixel_3_6 = in_base + 785;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v17, v17, 3, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v7", "memory");
                        const float *pixel_3_7 = in_base + 817;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v18, v18, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v8", "memory");
                        const float *pixel_3_8 = in_base + 1041;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v19, v19, 3, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v9", "memory");
                        const float *pixel_3_9 = in_base + 1073;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v20, v20, 3, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v10", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v11, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 8;
                        int *idx_1 = idx_base + 8;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v12, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 64;
                        int *idx_2 = idx_base + 64;
                        asm volatile(
                            "vse32.v v3, (%[out])\n\t"
                            "vse32.v v13, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 72;
                        int *idx_3 = idx_base + 72;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 128;
                        int *idx_4 = idx_base + 128;
                        asm volatile(
                            "vse32.v v5, (%[out])\n\t"
                            "vse32.v v15, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 136;
                        int *idx_5 = idx_base + 136;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                        float *out_6 = out_base + 192;
                        int *idx_6 = idx_base + 192;
                        asm volatile(
                            "vse32.v v7, (%[out])\n\t"
                            "vse32.v v17, (%[idx])\n\t"
                            : : [out] "r"(out_6), [idx] "r"(idx_6)
                            : "memory");
                        float *out_7 = out_base + 200;
                        int *idx_7 = idx_base + 200;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v18, (%[idx])\n\t"
                            : : [out] "r"(out_7), [idx] "r"(idx_7)
                            : "memory");
                        float *out_8 = out_base + 256;
                        int *idx_8 = idx_base + 256;
                        asm volatile(
                            "vse32.v v9, (%[out])\n\t"
                            "vse32.v v19, (%[idx])\n\t"
                            : : [out] "r"(out_8), [idx] "r"(idx_8)
                            : "memory");
                        float *out_9 = out_base + 264;
                        int *idx_9 = idx_base + 264;
                        asm volatile(
                            "vse32.v v10, (%[out])\n\t"
                            "vse32.v v20, (%[idx])\n\t"
                            : : [out] "r"(out_9), [idx] "r"(idx_9)
                            : "memory");
                    }
                }
            }
            {
                const int c_base = 60; /* Exact remainder, no padded work. */
                for (int out_y_base = 0; out_y_base < 6; out_y_base += 3) {
                    size_t out_x = 0;
                    for (; out_x < 8; out_x += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + c_base * 256 + out_y_base * 32 + 2 * out_x;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        /* 12 live max/index pairs, LMUL 1; 26 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v13, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)8)
                            : "v1", "v13", "memory");
                        const float *pixel_0_1 = in_base + 32;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)8)
                            : "v2", "v14", "memory");
                        const float *pixel_0_2 = in_base + 64;
                        asm volatile(
                            "vlse32.v v3, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v15, 0\n\t"
                            : : [pixel] "r"(pixel_0_2), [stride] "r"((ptrdiff_t)8)
                            : "v3", "v15", "memory");
                        const float *pixel_0_3 = in_base + 256;
                        asm volatile(
                            "vlse32.v v4, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_3), [stride] "r"((ptrdiff_t)8)
                            : "v4", "v16", "memory");
                        const float *pixel_0_4 = in_base + 288;
                        asm volatile(
                            "vlse32.v v5, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v17, 0\n\t"
                            : : [pixel] "r"(pixel_0_4), [stride] "r"((ptrdiff_t)8)
                            : "v5", "v17", "memory");
                        const float *pixel_0_5 = in_base + 320;
                        asm volatile(
                            "vlse32.v v6, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v18, 0\n\t"
                            : : [pixel] "r"(pixel_0_5), [stride] "r"((ptrdiff_t)8)
                            : "v6", "v18", "memory");
                        const float *pixel_0_6 = in_base + 512;
                        asm volatile(
                            "vlse32.v v7, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v19, 0\n\t"
                            : : [pixel] "r"(pixel_0_6), [stride] "r"((ptrdiff_t)8)
                            : "v7", "v19", "memory");
                        const float *pixel_0_7 = in_base + 544;
                        asm volatile(
                            "vlse32.v v8, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v20, 0\n\t"
                            : : [pixel] "r"(pixel_0_7), [stride] "r"((ptrdiff_t)8)
                            : "v8", "v20", "memory");
                        const float *pixel_0_8 = in_base + 576;
                        asm volatile(
                            "vlse32.v v9, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v21, 0\n\t"
                            : : [pixel] "r"(pixel_0_8), [stride] "r"((ptrdiff_t)8)
                            : "v9", "v21", "memory");
                        const float *pixel_0_9 = in_base + 768;
                        asm volatile(
                            "vlse32.v v10, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v22, 0\n\t"
                            : : [pixel] "r"(pixel_0_9), [stride] "r"((ptrdiff_t)8)
                            : "v10", "v22", "memory");
                        const float *pixel_0_10 = in_base + 800;
                        asm volatile(
                            "vlse32.v v11, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v23, 0\n\t"
                            : : [pixel] "r"(pixel_0_10), [stride] "r"((ptrdiff_t)8)
                            : "v11", "v23", "memory");
                        const float *pixel_0_11 = in_base + 832;
                        asm volatile(
                            "vlse32.v v12, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v24, 0\n\t"
                            : : [pixel] "r"(pixel_0_11), [stride] "r"((ptrdiff_t)8)
                            : "v12", "v24", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v13, v13, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v1", "memory");
                        const float *pixel_1_1 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v2", "memory");
                        const float *pixel_1_2 = in_base + 65;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v15, v15, 1, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v3", "memory");
                        const float *pixel_1_3 = in_base + 257;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v4", "memory");
                        const float *pixel_1_4 = in_base + 289;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v17, v17, 1, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v5", "memory");
                        const float *pixel_1_5 = in_base + 321;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v18, v18, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v6", "memory");
                        const float *pixel_1_6 = in_base + 513;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v19, v19, 1, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v7", "memory");
                        const float *pixel_1_7 = in_base + 545;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v20, v20, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v8", "memory");
                        const float *pixel_1_8 = in_base + 577;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v21, v21, 1, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v9", "memory");
                        const float *pixel_1_9 = in_base + 769;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v22, v22, 1, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v10", "memory");
                        const float *pixel_1_10 = in_base + 801;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v23, v23, 1, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v11", "memory");
                        const float *pixel_1_11 = in_base + 833;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v24, v24, 1, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v12", "memory");
                        const float *pixel_2_0 = in_base + 16;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v13, v13, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v1", "memory");
                        const float *pixel_2_1 = in_base + 48;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v2", "memory");
                        const float *pixel_2_2 = in_base + 80;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v15, v15, 2, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v3", "memory");
                        const float *pixel_2_3 = in_base + 272;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v4", "memory");
                        const float *pixel_2_4 = in_base + 304;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v17, v17, 2, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v5", "memory");
                        const float *pixel_2_5 = in_base + 336;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v18, v18, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v6", "memory");
                        const float *pixel_2_6 = in_base + 528;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v19, v19, 2, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v7", "memory");
                        const float *pixel_2_7 = in_base + 560;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v20, v20, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v8", "memory");
                        const float *pixel_2_8 = in_base + 592;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v21, v21, 2, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v9", "memory");
                        const float *pixel_2_9 = in_base + 784;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v22, v22, 2, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v10", "memory");
                        const float *pixel_2_10 = in_base + 816;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v23, v23, 2, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v11", "memory");
                        const float *pixel_2_11 = in_base + 848;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v24, v24, 2, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v12", "memory");
                        const float *pixel_3_0 = in_base + 17;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v13, v13, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v1", "memory");
                        const float *pixel_3_1 = in_base + 49;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v2", "memory");
                        const float *pixel_3_2 = in_base + 81;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v15, v15, 3, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v3", "memory");
                        const float *pixel_3_3 = in_base + 273;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v4", "memory");
                        const float *pixel_3_4 = in_base + 305;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v17, v17, 3, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v17", "v5", "memory");
                        const float *pixel_3_5 = in_base + 337;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v18, v18, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v18", "v6", "memory");
                        const float *pixel_3_6 = in_base + 529;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v19, v19, 3, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v19", "v7", "memory");
                        const float *pixel_3_7 = in_base + 561;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v20, v20, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v20", "v8", "memory");
                        const float *pixel_3_8 = in_base + 593;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v9, v31\n\t"
                            "vmerge.vim v21, v21, 3, v0\n\t"
                            "vmerge.vvm v9, v9, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_8), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v21", "v9", "memory");
                        const float *pixel_3_9 = in_base + 785;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v10, v31\n\t"
                            "vmerge.vim v22, v22, 3, v0\n\t"
                            "vmerge.vvm v10, v10, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_9), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v22", "v10", "memory");
                        const float *pixel_3_10 = in_base + 817;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v11, v31\n\t"
                            "vmerge.vim v23, v23, 3, v0\n\t"
                            "vmerge.vvm v11, v11, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_10), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v23", "v11", "memory");
                        const float *pixel_3_11 = in_base + 849;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v12, v31\n\t"
                            "vmerge.vim v24, v24, 3, v0\n\t"
                            "vmerge.vvm v12, v12, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_11), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v24", "v12", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v13, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 8;
                        int *idx_1 = idx_base + 8;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 16;
                        int *idx_2 = idx_base + 16;
                        asm volatile(
                            "vse32.v v3, (%[out])\n\t"
                            "vse32.v v15, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 64;
                        int *idx_3 = idx_base + 64;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 72;
                        int *idx_4 = idx_base + 72;
                        asm volatile(
                            "vse32.v v5, (%[out])\n\t"
                            "vse32.v v17, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 80;
                        int *idx_5 = idx_base + 80;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v18, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                        float *out_6 = out_base + 128;
                        int *idx_6 = idx_base + 128;
                        asm volatile(
                            "vse32.v v7, (%[out])\n\t"
                            "vse32.v v19, (%[idx])\n\t"
                            : : [out] "r"(out_6), [idx] "r"(idx_6)
                            : "memory");
                        float *out_7 = out_base + 136;
                        int *idx_7 = idx_base + 136;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v20, (%[idx])\n\t"
                            : : [out] "r"(out_7), [idx] "r"(idx_7)
                            : "memory");
                        float *out_8 = out_base + 144;
                        int *idx_8 = idx_base + 144;
                        asm volatile(
                            "vse32.v v9, (%[out])\n\t"
                            "vse32.v v21, (%[idx])\n\t"
                            : : [out] "r"(out_8), [idx] "r"(idx_8)
                            : "memory");
                        float *out_9 = out_base + 192;
                        int *idx_9 = idx_base + 192;
                        asm volatile(
                            "vse32.v v10, (%[out])\n\t"
                            "vse32.v v22, (%[idx])\n\t"
                            : : [out] "r"(out_9), [idx] "r"(idx_9)
                            : "memory");
                        float *out_10 = out_base + 200;
                        int *idx_10 = idx_base + 200;
                        asm volatile(
                            "vse32.v v11, (%[out])\n\t"
                            "vse32.v v23, (%[idx])\n\t"
                            : : [out] "r"(out_10), [idx] "r"(idx_10)
                            : "memory");
                        float *out_11 = out_base + 208;
                        int *idx_11 = idx_base + 208;
                        asm volatile(
                            "vse32.v v12, (%[out])\n\t"
                            "vse32.v v24, (%[idx])\n\t"
                            : : [out] "r"(out_11), [idx] "r"(idx_11)
                            : "memory");
                    }
                }
                {
                    const int out_y_base = 6; /* Exact remainder, no padded work. */
                    size_t out_x = 0;
                    for (; out_x < 8; out_x += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + c_base * 256 + out_y_base * 32 + 2 * out_x;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + c_base * 64 + out_y_base * 8 + out_x;
                        /* 8 live max/index pairs, LMUL 1; 18 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v9, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)8)
                            : "v1", "v9", "memory");
                        const float *pixel_0_1 = in_base + 32;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v10, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)8)
                            : "v2", "v10", "memory");
                        const float *pixel_0_2 = in_base + 256;
                        asm volatile(
                            "vlse32.v v3, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v11, 0\n\t"
                            : : [pixel] "r"(pixel_0_2), [stride] "r"((ptrdiff_t)8)
                            : "v3", "v11", "memory");
                        const float *pixel_0_3 = in_base + 288;
                        asm volatile(
                            "vlse32.v v4, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v12, 0\n\t"
                            : : [pixel] "r"(pixel_0_3), [stride] "r"((ptrdiff_t)8)
                            : "v4", "v12", "memory");
                        const float *pixel_0_4 = in_base + 512;
                        asm volatile(
                            "vlse32.v v5, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v13, 0\n\t"
                            : : [pixel] "r"(pixel_0_4), [stride] "r"((ptrdiff_t)8)
                            : "v5", "v13", "memory");
                        const float *pixel_0_5 = in_base + 544;
                        asm volatile(
                            "vlse32.v v6, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_5), [stride] "r"((ptrdiff_t)8)
                            : "v6", "v14", "memory");
                        const float *pixel_0_6 = in_base + 768;
                        asm volatile(
                            "vlse32.v v7, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v15, 0\n\t"
                            : : [pixel] "r"(pixel_0_6), [stride] "r"((ptrdiff_t)8)
                            : "v7", "v15", "memory");
                        const float *pixel_0_7 = in_base + 800;
                        asm volatile(
                            "vlse32.v v8, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_7), [stride] "r"((ptrdiff_t)8)
                            : "v8", "v16", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_1_1 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_1_2 = in_base + 257;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 1, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_1_3 = in_base + 289;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_1_4 = in_base + 513;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 1, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_1_5 = in_base + 545;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_1_6 = in_base + 769;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 1, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_1_7 = in_base + 801;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v8", "memory");
                        const float *pixel_2_0 = in_base + 16;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_2_1 = in_base + 48;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_2_2 = in_base + 272;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 2, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_2_3 = in_base + 304;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_2_4 = in_base + 528;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 2, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_2_5 = in_base + 560;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_2_6 = in_base + 784;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 2, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_2_7 = in_base + 816;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v8", "memory");
                        const float *pixel_3_0 = in_base + 17;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_3_1 = in_base + 49;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_3_2 = in_base + 273;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 3, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_2), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_3_3 = in_base + 305;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_3), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_3_4 = in_base + 529;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 3, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_4), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_3_5 = in_base + 561;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_5), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_3_6 = in_base + 785;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 3, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_6), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_3_7 = in_base + 817;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_7), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v16", "v8", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v9, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 8;
                        int *idx_1 = idx_base + 8;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v10, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 64;
                        int *idx_2 = idx_base + 64;
                        asm volatile(
                            "vse32.v v3, (%[out])\n\t"
                            "vse32.v v11, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 72;
                        int *idx_3 = idx_base + 72;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v12, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 128;
                        int *idx_4 = idx_base + 128;
                        asm volatile(
                            "vse32.v v5, (%[out])\n\t"
                            "vse32.v v13, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 136;
                        int *idx_5 = idx_base + 136;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                        float *out_6 = out_base + 192;
                        int *idx_6 = idx_base + 192;
                        asm volatile(
                            "vse32.v v7, (%[out])\n\t"
                            "vse32.v v15, (%[idx])\n\t"
                            : : [out] "r"(out_6), [idx] "r"(idx_6)
                            : "memory");
                        float *out_7 = out_base + 200;
                        int *idx_7 = idx_base + 200;
                        asm volatile(
                            "vse32.v v8, (%[out])\n\t"
                            "vse32.v v16, (%[idx])\n\t"
                            : : [out] "r"(out_7), [idx] "r"(idx_7)
                            : "memory");
                    }
                }
            }
        }
    }
}
