#include <stddef.h>
/* Direct RVV assembly over the retained LLC tile. Scalar offsets/loops remain
 * C. */
void mp_pool1_nchw_backward_batch32(const float d_output[restrict 262144],
                                    const int indices[restrict 262144],
                                    float d_input[restrict 1048576]) {
  for (int tile_n = 0; tile_n < 4; tile_n++) {
    for (int n = tile_n * 8; n < (tile_n + 1) * 8; n++) {
      for (int c = 0; c < 32; c++) {
        for (int out_y = 0; out_y < 16; out_y++) {
          size_t vl;
          for (size_t out_x = 0; out_x < 16; out_x += vl) {
            asm volatile("vsetvli %0,%1,e32,m1,ta,ma"
                         : "=r"(vl)
                         : "r"((size_t)(16 - out_x))
                         : "memory");
            const float *grad =
                d_output + n * 8192 + c * 256 + out_y * 16 + out_x;
            const int *idx = indices + n * 8192 + c * 256 + out_y * 16 + out_x;
            float *dst =
                d_input + n * 32768 + c * 1024 + out_y * 64 + 2 * out_x;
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
                           [p1] "r"(dst + 1), [p2] "r"(dst + 32),
                           [p3] "r"(dst + 33), [stride] "r"((ptrdiff_t)8)
                         : "v0", "v1", "v2", "v3", "memory");
          }
        }
      }
    }
  }
}
