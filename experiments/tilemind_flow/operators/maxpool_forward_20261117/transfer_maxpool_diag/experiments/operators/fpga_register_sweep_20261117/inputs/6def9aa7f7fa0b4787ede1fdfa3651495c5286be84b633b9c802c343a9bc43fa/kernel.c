#include <stddef.h>
#include <stdint.h>

/* Generated unroll of the handwritten four-pixel mask/merge algorithm.
 * LLC tiling is unchanged. No host model; exact spatial/batch remainders.
 * Aligned LMUL groups hold max/index pairs and one shared candidate.
 * All scalar address/offset calculations are C; asm is RVV only.
 */
void mp_pool1_nchw_batch32(const float input[restrict 1048576],
    float output[restrict 262144], int indices[restrict 262144]) {
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
        : "=r"(vl) : "r"((size_t)(16)) : "memory");
    /* Power-of-two pooling spans have only full strips at the selected profiles. */
    for (int tile_n = 0; tile_n < 4; tile_n++) {
        for (int n_base = 0; n_base < 8; n_base += 1) {
            for (int c_base = 0; c_base < 32; c_base += 1) {
                for (int out_y_base = 0; out_y_base < 16; out_y_base += 2) {
                    size_t out_x = 0;
                    for (; out_x < 16; out_x += vl) {
                        const float *in_base = input + (tile_n * 8 + n_base) * 32768 + c_base * 1024 + out_y_base * 64 + 2 * out_x;
                        float *out_base = output + (tile_n * 8 + n_base) * 8192 + c_base * 256 + out_y_base * 16 + out_x;
                        int *idx_base = indices + (tile_n * 8 + n_base) * 8192 + c_base * 256 + out_y_base * 16 + out_x;
                        /* 2 live max/index pairs, LMUL 1; 6 reserved registers. */
                        const float *pixel_0_0 = in_base + 0;
                        asm volatile(
                            "vlse32.v v1, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v3, 0\n\t"
                            : : [pixel] "r"(pixel_0_0), [stride] "r"((ptrdiff_t)8)
                            : "v1", "v3", "memory");
                        const float *pixel_0_1 = in_base + 64;
                        asm volatile(
                            "vlse32.v v2, (%[pixel]), %[stride]\n\t"
                            "vmv.v.i v4, 0\n\t"
                            : : [pixel] "r"(pixel_0_1), [stride] "r"((ptrdiff_t)8)
                            : "v2", "v4", "memory");
                        const float *pixel_1_0 = in_base + 1;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v3, v3, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v3", "v1", "memory");
                        const float *pixel_1_1 = in_base + 65;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v4, v4, 1, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_1_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v4", "v2", "memory");
                        const float *pixel_2_0 = in_base + 32;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v3, v3, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v3", "v1", "memory");
                        const float *pixel_2_1 = in_base + 96;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v4, v4, 2, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_2_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v4", "v2", "memory");
                        const float *pixel_3_0 = in_base + 33;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v31\n\t"
                            "vmerge.vim v3, v3, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_0), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v3", "v1", "memory");
                        const float *pixel_3_1 = in_base + 97;
                        asm volatile(
                            "vlse32.v v31, (%[pixel]), %[stride]\n\t"
                            "vmflt.vv v0, v2, v31\n\t"
                            "vmerge.vim v4, v4, 3, v0\n\t"
                            "vmerge.vvm v2, v2, v31, v0\n\t"
                            : : [pixel] "r"(pixel_3_1), [stride] "r"((ptrdiff_t)8)
                            : "v0", "v31", "v4", "v2", "memory");
                        float *out_0 = out_base + 0;
                        int *idx_0 = idx_base + 0;
                        asm volatile(
                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v3, (%[idx])\n\t"
                            : : [out] "r"(out_0), [idx] "r"(idx_0)
                            : "memory");
                        float *out_1 = out_base + 16;
                        int *idx_1 = idx_base + 16;
                        asm volatile(
                            "vse32.v v2, (%[out])\n\t"
                            "vse32.v v4, (%[idx])\n\t"
                            : : [out] "r"(out_1), [idx] "r"(idx_1)
                            : "memory");
                    }
                }
            }
        }
    }
}
