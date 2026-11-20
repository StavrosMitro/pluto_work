#include <stddef.h>

/* The tiled.c loop order and LLC tile (16,64,8,8) are unchanged.
 * One vector element computes one output column, within one channel.
 * v1 = maximum, v2 = candidate, v3 = local argmax, v0 = comparison mask.
 */
void mp_pool2_nchw_batch32(const float input[restrict 524288], float output[restrict 131072],
                           int indices[restrict 131072]) {
    for (int tile_n = 0; tile_n < 2; tile_n++) {
        for (int n = 16 * tile_n; n < 16 * tile_n + 16; n++) {
            for (int c = 0; c < 64; c++) {
                for (int out_y = 0; out_y < 8; out_y++) {
                    size_t vl;
                    for (size_t out_x = 0; out_x < 8; out_x += vl) {
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                     : "=r"(vl)
                                     : "r"(8 - out_x)
                                     : "memory");

                        const float *top = input + n * 16384 + c * 256 + out_y * 32 + 2 * out_x;
                        const float *bottom = top + 16;
                        float *out = output + n * 4096 + c * 64 + out_y * 8 + out_x;
                        int *idx = indices + n * 4096 + c * 64 + out_y * 8 + out_x;

                        /* Load position 0, then compare positions 1,2,3 in order.
                         * Both merges use the same strict comparison: first maximum wins.
                         */
                        asm volatile(
                            "vlse32.v v1, (%[p0]), %[stride]\n\t"
                            "vmv.v.i v3, 0\n\t"

                            "vlse32.v v2, (%[p1]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v2\n\t"
                            "vmerge.vim v3, v3, 1, v0\n\t"
                            "vmerge.vvm v1, v1, v2, v0\n\t"

                            "vlse32.v v2, (%[p2]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v2\n\t"
                            "vmerge.vim v3, v3, 2, v0\n\t"
                            "vmerge.vvm v1, v1, v2, v0\n\t"

                            "vlse32.v v2, (%[p3]), %[stride]\n\t"
                            "vmflt.vv v0, v1, v2\n\t"
                            "vmerge.vim v3, v3, 3, v0\n\t"
                            "vmerge.vvm v1, v1, v2, v0\n\t"

                            "vse32.v v1, (%[out])\n\t"
                            "vse32.v v3, (%[idx])"
                            :
                            : [p0] "r"(top), [p1] "r"(top + 1), [p2] "r"(bottom),
                              [p3] "r"(bottom + 1), [stride] "r"((ptrdiff_t)(2 * sizeof(float))),
                              [out] "r"(out), [idx] "r"(idx)
                            : "v0", "v1", "v2", "v3", "memory");
                    }
                }
            }
        }
    }
}
