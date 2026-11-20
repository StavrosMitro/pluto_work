#include <stddef.h>

/* The tiled.c loop order and LLC tile (16,8,8,64) are unchanged.
 * One vector element computes one channel of one output pixel.
 * v1 = maximum, v2 = candidate, v3 = local argmax, v0 = comparison mask.
 */
void mp_pool2_nhwc_batch32(const float input[restrict 524288], float output[restrict 131072],
                           int indices[restrict 131072]) {
    for (int tile_n = 0; tile_n < 2; tile_n++) {
        for (int n = 16 * tile_n; n < 16 * tile_n + 16; n++) {
            for (int out_y = 0; out_y < 8; out_y++) {
                for (int out_x = 0; out_x < 8; out_x++) {
                    size_t vl;
                    for (size_t c = 0; c < 64; c += vl) {
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                     : "=r"(vl)
                                     : "r"(64 - c)
                                     : "memory");

                        const float *top = input + n * 16384 + out_y * 2048 + out_x * 128 + c;
                        const float *bottom = top + 1024;
                        float *out = output + n * 4096 + out_y * 512 + out_x * 64 + c;
                        int *idx = indices + n * 4096 + out_y * 512 + out_x * 64 + c;

                        /* Each load reads matching channels from one of the four pixels.
                         * Both merges use the same strict comparison: first maximum wins.
                         */
                        asm volatile("vle32.v v1, (%[p0])\n\t"
                                     "vmv.v.i v3, 0\n\t"

                                     "vle32.v v2, (%[p1])\n\t"
                                     "vmflt.vv v0, v1, v2\n\t"
                                     "vmerge.vim v3, v3, 1, v0\n\t"
                                     "vmerge.vvm v1, v1, v2, v0\n\t"

                                     "vle32.v v2, (%[p2])\n\t"
                                     "vmflt.vv v0, v1, v2\n\t"
                                     "vmerge.vim v3, v3, 2, v0\n\t"
                                     "vmerge.vvm v1, v1, v2, v0\n\t"

                                     "vle32.v v2, (%[p3])\n\t"
                                     "vmflt.vv v0, v1, v2\n\t"
                                     "vmerge.vim v3, v3, 3, v0\n\t"
                                     "vmerge.vvm v1, v1, v2, v0\n\t"

                                     "vse32.v v1, (%[out])\n\t"
                                     "vse32.v v3, (%[idx])"
                                     :
                                     : [p0] "r"(top), [p1] "r"(top + 64), [p2] "r"(bottom),
                                       [p3] "r"(bottom + 64), [out] "r"(out), [idx] "r"(idx)
                                     : "v0", "v1", "v2", "v3", "memory");
                    }
                }
            }
        }
    }
}
