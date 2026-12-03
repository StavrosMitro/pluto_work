#include <stddef.h>

void mp_pool2_nchw_backward_batch32(const float d_output[restrict 131072],
                                    const int indices[restrict 131072],
                                    float d_input[restrict 524288])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)8));

    for (int c_tile = 0; c_tile < 2; ++c_tile) {
        for (int n = 0; n < 32; ++n) {
            for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c) {
                for (int out_y = 0; out_y < 8; ++out_y) {
                    for (size_t out_x = 0; out_x < 8; out_x += vl) {

                        const float *grad =
                            d_output + n * 4096 + c * 64 + out_y * 8 + out_x;
                        const int *idx = indices + n * 4096 + c * 64 + out_y * 8 + out_x;
                        float *dst = d_input + n * 16384 + c * 256 + out_y * 32 + 2 * out_x;
                        asm volatile("vle32.v v1,(%[grad])\n\t"
                                     "vle32.v v2,(%[idx])\n\t"
                                     "vmseq.vi v0,v2,0\n\t"
                                     "vmv.v.i v3,0\n\t"
                                     "vmerge.vvm v3,v3,v1,v0\n\t"
                                     "vsse32.v v3,(%[p0]),%[stride]\n\t"
                                     "vmseq.vi v0,v2,1\n\t"
                                     "vmv.v.i v3,0\n\t"
                                     "vmerge.vvm v3,v3,v1,v0\n\t"
                                     "vsse32.v v3,(%[p1]),%[stride]\n\t"
                                     "vmseq.vi v0,v2,2\n\t"
                                     "vmv.v.i v3,0\n\t"
                                     "vmerge.vvm v3,v3,v1,v0\n\t"
                                     "vsse32.v v3,(%[p2]),%[stride]\n\t"
                                     "vmseq.vi v0,v2,3\n\t"
                                     "vmv.v.i v3,0\n\t"
                                     "vmerge.vvm v3,v3,v1,v0\n\t"
                                     "vsse32.v v3,(%[p3]),%[stride]\n\t"
                                     :
                                     : [grad] "r"(grad), [idx] "r"(idx), [p0] "r"(dst + 0),
                                       [p1] "r"(dst + 1), [p2] "r"(dst + 16),
                                       [p3] "r"(dst + 17), [stride] "r"((ptrdiff_t)8)
                                     : "v0", "v1", "v2", "v3", "memory");
                    }
                }
            }
        }
    }
}
