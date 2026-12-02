#include <stddef.h>
#include <stdint.h>

/* Generated unroll of the handwritten four-pixel mask/merge algorithm.
 * LLC tiling is unchanged. No host model; exact spatial/batch remainders.
 * Aligned LMUL groups hold max/index pairs and one shared candidate.
 * All scalar address/offset calculations are C; asm is RVV only.
 */
void mp_pool2_nchw_to_nhwc_batch32(const float input[restrict 524288],
    float output[restrict 131072], int indices[restrict 131072]) {
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
        : "=r"(vl) : "r"((size_t)(64)) : "memory");
    /* Power-of-two pooling spans have only full strips at the selected profiles. */
    for (int tile_n = 0; tile_n < 2; tile_n++) {
        for (int n_base = 0; n_base < 16; n_base += 1) {
            for (int out_y_base = 0; out_y_base < 8; out_y_base += 8) {
                for (int out_x_base = 0; out_x_base < 8; out_x_base += 1) {
                    size_t c = 0;
                    for (; c < 64; c += vl) {
                        const float *in_base = input + (tile_n * 16 + n_base) * 16384 + c * 256 + out_y_base * 32 + out_x_base * 2;
                        float *out_base = output + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        int *idx_base = indices + (tile_n * 16 + n_base) * 4096 + out_y_base * 512 + out_x_base * 64 + c;
                        /* 8 live max/index pairs, LMUL 1; 18 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v9, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)1024)
                            : "v1", "v9", "memory");
                        const float *pixel_0_1 = in_base + 32;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v10, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)1024)
                            : "v2", "v10", "memory");
                        const float *pixel_0_2 = in_base + 64;
                        asm volatile(
                            "vlse32.v v3, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v11, 0\n\t"
                            : : [pixel] "r"(pixel_0_2), [stride] "r"((ptrdiff_t)1024)
                            : "v3", "v11", "memory");
                        const float *pixel_0_3 = in_base + 96;
                        asm volatile(
                            "vlse32.v v4, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v12, 0\n\t"
                            : : [pixel] "r"(pixel_0_3), [stride] "r"((ptrdiff_t)1024)
                            : "v4", "v12", "memory");
                        const float *pixel_0_4 = in_base + 128;
                        asm volatile(
                            "vlse32.v v5, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v13, 0\n\t"
                            : : [pixel] "r"(pixel_0_4), [stride] "r"((ptrdiff_t)1024)
                            : "v5", "v13", "memory");
                        const float *pixel_0_5 = in_base + 160;
                        asm volatile(
                            "vlse32.v v6, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v14, 0\n\t"
                            : : [pixel] "r"(pixel_0_5), [stride] "r"((ptrdiff_t)1024)
                            : "v6", "v14", "memory");
                        const float *pixel_0_6 = in_base + 192;
                        asm volatile(
                            "vlse32.v v7, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v15, 0\n\t"
                            : : [pixel] "r"(pixel_0_6), [stride] "r"((ptrdiff_t)1024)
                            : "v7", "v15", "memory");
                        const float *pixel_0_7 = in_base + 224;
                        asm volatile(
                            "vlse32.v v8, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v16, 0\n\t"
                            : : [pixel] "r"(pixel_0_7), [stride] "r"((ptrdiff_t)1024)
                            : "v8", "v16", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_1_1 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_1_2 = in_base + 65;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 1, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_2), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_1_3 = in_base + 97;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 1, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_3), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_1_4 = in_base + 129;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 1, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_4), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_1_5 = in_base + 161;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 1, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_5), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_1_6 = in_base + 193;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 1, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_6), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_1_7 = in_base + 225;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 1, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_7), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v16", "v8", "memory");
                        const float *pixel_2_0 = in_base + 16;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_2_1 = in_base + 48;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_2_2 = in_base + 80;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 2, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_2), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_2_3 = in_base + 112;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 2, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_3), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_2_4 = in_base + 144;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 2, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_4), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_2_5 = in_base + 176;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 2, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_5), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_2_6 = in_base + 208;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 2, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_6), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_2_7 = in_base + 240;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 2, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_7), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v16", "v8", "memory");
                        const float *pixel_3_0 = in_base + 17;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v9, v9, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v9", "v1", "memory");
                        const float *pixel_3_1 = in_base + 49;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v10, v10, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v10", "v2", "memory");
                        const float *pixel_3_2 = in_base + 81;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v3, v31\n\t"
                            "vmerge.vim v11, v11, 3, v0\n\t"
                            "vmerge.vvm v3, v3, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_2), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v11", "v3", "memory");
                        const float *pixel_3_3 = in_base + 113;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v4, v31\n\t"
                            "vmerge.vim v12, v12, 3, v0\n\t"
                            "vmerge.vvm v4, v4, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_3), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v12", "v4", "memory");
                        const float *pixel_3_4 = in_base + 145;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v5, v31\n\t"
                            "vmerge.vim v13, v13, 3, v0\n\t"
                            "vmerge.vvm v5, v5, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_4), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v13", "v5", "memory");
                        const float *pixel_3_5 = in_base + 177;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v6, v31\n\t"
                            "vmerge.vim v14, v14, 3, v0\n\t"
                            "vmerge.vvm v6, v6, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_5), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v14", "v6", "memory");
                        const float *pixel_3_6 = in_base + 209;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v7, v31\n\t"
                            "vmerge.vim v15, v15, 3, v0\n\t"
                            "vmerge.vvm v7, v7, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_6), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v15", "v7", "memory");
                        const float *pixel_3_7 = in_base + 241;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v8, v31\n\t"
                            "vmerge.vim v16, v16, 3, v0\n\t"
                            "vmerge.vvm v8, v8, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_7), [stride] "r"((ptrdiff_t)1024)
                            : "v0", "v31", "v16", "v8", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v9, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 512;
                        int *idx_1 = idx_base + 512;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v10, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                        float *out_2 = out_base + 1024;
                        int *idx_2 = idx_base + 1024;
                        asm volatile(
                            "vse32.v v3, (%[out])\n\t"
                            "vse32.v v11, (%[idx])\n\t"
                            : : [out] "r"(out_2), [idx] "r"(idx_2)
                            : "memory");
                        float *out_3 = out_base + 1536;
                        int *idx_3 = idx_base + 1536;
                        asm volatile(
                            "vse32.v v4, (%[out])\n\t"
                            "vse32.v v12, (%[idx])\n\t"
                            : : [out] "r"(out_3), [idx] "r"(idx_3)
                            : "memory");
                        float *out_4 = out_base + 2048;
                        int *idx_4 = idx_base + 2048;
                        asm volatile(
                            "vse32.v v5, (%[out])\n\t"
                            "vse32.v v13, (%[idx])\n\t"
                            : : [out] "r"(out_4), [idx] "r"(idx_4)
                            : "memory");
                        float *out_5 = out_base + 2560;
                        int *idx_5 = idx_base + 2560;
                        asm volatile(
                            "vse32.v v6, (%[out])\n\t"
                            "vse32.v v14, (%[idx])\n\t"
                            : : [out] "r"(out_5), [idx] "r"(idx_5)
                            : "memory");
                        float *out_6 = out_base + 3072;
                        int *idx_6 = idx_base + 3072;
                        asm volatile(
                            "vse32.v v7, (%[out])\n\t"
                            "vse32.v v15, (%[idx])\n\t"
                            : : [out] "r"(out_6), [idx] "r"(idx_6)
                            : "memory");
                        float *out_7 = out_base + 3584;
                        int *idx_7 = idx_base + 3584;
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
