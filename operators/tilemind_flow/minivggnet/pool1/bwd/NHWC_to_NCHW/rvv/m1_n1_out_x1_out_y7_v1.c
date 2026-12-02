#include <stddef.h>
/* Maximal backward packet; scalar C addresses, RVV-only asm. */
void mp_pool1_nhwc_to_nchw_backward_batch32(const float d_output[restrict 262144],
    const int indices[restrict 262144], float d_input[restrict 1048576]) {
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
        : "=r"(vl) : "r"((size_t)(32)));
    for (int tile_n=0;tile_n<4;tile_n++) {
        for (int n_base = 0; n_base < 8; n_base += 1) {
            for (int out_y_base = 0; out_y_base < 14; out_y_base += 7) {
                for (int out_x_base = 0; out_x_base < 16; out_x_base += 1) {
                    size_t c = 0;
                    for (; c < 32; c += vl) {
                        const float *grad_base = d_output + (tile_n * 8 + n_base)*8192+out_y_base*512+out_x_base*32+c;
                        const int *index_base = indices + (tile_n * 8 + n_base)*8192+out_y_base*512+out_x_base*32+c;
                        float *dst_base = d_input + (tile_n * 8 + n_base)*32768+c*1024+out_y_base*64+2*out_x_base;
                        const float *grad_0 = grad_base + 0;
                        const int *index_0 = index_base + 0;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_0), [idx] "r"(index_0)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v3, 0\n\t"
                            "vmerge.vvm v3, v3, v1, v0\n\t"
                            : : 
                            : "v0", "v3", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v4, 0\n\t"
                            "vmerge.vvm v4, v4, v1, v0\n\t"
                            : : 
                            : "v0", "v4", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v5, 0\n\t"
                            "vmerge.vvm v5, v5, v1, v0\n\t"
                            : : 
                            : "v0", "v5", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v6, 0\n\t"
                            "vmerge.vvm v6, v6, v1, v0\n\t"
                            : : 
                            : "v0", "v6", "memory");
                        const float *grad_1 = grad_base + 512;
                        const int *index_1 = index_base + 512;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_1), [idx] "r"(index_1)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v7, 0\n\t"
                            "vmerge.vvm v7, v7, v1, v0\n\t"
                            : : 
                            : "v0", "v7", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v8, 0\n\t"
                            "vmerge.vvm v8, v8, v1, v0\n\t"
                            : : 
                            : "v0", "v8", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v9, 0\n\t"
                            "vmerge.vvm v9, v9, v1, v0\n\t"
                            : : 
                            : "v0", "v9", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v10, 0\n\t"
                            "vmerge.vvm v10, v10, v1, v0\n\t"
                            : : 
                            : "v0", "v10", "memory");
                        const float *grad_2 = grad_base + 1024;
                        const int *index_2 = index_base + 1024;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_2), [idx] "r"(index_2)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v11, 0\n\t"
                            "vmerge.vvm v11, v11, v1, v0\n\t"
                            : : 
                            : "v0", "v11", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v12, 0\n\t"
                            "vmerge.vvm v12, v12, v1, v0\n\t"
                            : : 
                            : "v0", "v12", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v13, 0\n\t"
                            "vmerge.vvm v13, v13, v1, v0\n\t"
                            : : 
                            : "v0", "v13", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v14, 0\n\t"
                            "vmerge.vvm v14, v14, v1, v0\n\t"
                            : : 
                            : "v0", "v14", "memory");
                        const float *grad_3 = grad_base + 1536;
                        const int *index_3 = index_base + 1536;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_3), [idx] "r"(index_3)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v15, 0\n\t"
                            "vmerge.vvm v15, v15, v1, v0\n\t"
                            : : 
                            : "v0", "v15", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v16, 0\n\t"
                            "vmerge.vvm v16, v16, v1, v0\n\t"
                            : : 
                            : "v0", "v16", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v17, 0\n\t"
                            "vmerge.vvm v17, v17, v1, v0\n\t"
                            : : 
                            : "v0", "v17", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v18, 0\n\t"
                            "vmerge.vvm v18, v18, v1, v0\n\t"
                            : : 
                            : "v0", "v18", "memory");
                        const float *grad_4 = grad_base + 2048;
                        const int *index_4 = index_base + 2048;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_4), [idx] "r"(index_4)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v19, 0\n\t"
                            "vmerge.vvm v19, v19, v1, v0\n\t"
                            : : 
                            : "v0", "v19", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v20, 0\n\t"
                            "vmerge.vvm v20, v20, v1, v0\n\t"
                            : : 
                            : "v0", "v20", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v21, 0\n\t"
                            "vmerge.vvm v21, v21, v1, v0\n\t"
                            : : 
                            : "v0", "v21", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v22, 0\n\t"
                            "vmerge.vvm v22, v22, v1, v0\n\t"
                            : : 
                            : "v0", "v22", "memory");
                        const float *grad_5 = grad_base + 2560;
                        const int *index_5 = index_base + 2560;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_5), [idx] "r"(index_5)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v23, 0\n\t"
                            "vmerge.vvm v23, v23, v1, v0\n\t"
                            : : 
                            : "v0", "v23", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v24, 0\n\t"
                            "vmerge.vvm v24, v24, v1, v0\n\t"
                            : : 
                            : "v0", "v24", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v25, 0\n\t"
                            "vmerge.vvm v25, v25, v1, v0\n\t"
                            : : 
                            : "v0", "v25", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v26, 0\n\t"
                            "vmerge.vvm v26, v26, v1, v0\n\t"
                            : : 
                            : "v0", "v26", "memory");
                        const float *grad_6 = grad_base + 3072;
                        const int *index_6 = index_base + 3072;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_6), [idx] "r"(index_6)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v27, 0\n\t"
                            "vmerge.vvm v27, v27, v1, v0\n\t"
                            : : 
                            : "v0", "v27", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v28, 0\n\t"
                            "vmerge.vvm v28, v28, v1, v0\n\t"
                            : : 
                            : "v0", "v28", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v29, 0\n\t"
                            "vmerge.vvm v29, v29, v1, v0\n\t"
                            : : 
                            : "v0", "v29", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v30, 0\n\t"
                            "vmerge.vvm v30, v30, v1, v0\n\t"
                            : : 
                            : "v0", "v30", "memory");
                        float *dst_0_0 = dst_base + 0;
                        asm volatile(
                            "vsse32.v v3, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_1 = dst_base + 1;
                        asm volatile(
                            "vsse32.v v4, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_2 = dst_base + 32;
                        asm volatile(
                            "vsse32.v v5, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_3 = dst_base + 33;
                        asm volatile(
                            "vsse32.v v6, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_0 = dst_base + 64;
                        asm volatile(
                            "vsse32.v v7, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_1 = dst_base + 65;
                        asm volatile(
                            "vsse32.v v8, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_2 = dst_base + 96;
                        asm volatile(
                            "vsse32.v v9, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_3 = dst_base + 97;
                        asm volatile(
                            "vsse32.v v10, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_2_0 = dst_base + 128;
                        asm volatile(
                            "vsse32.v v11, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_2_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_2_1 = dst_base + 129;
                        asm volatile(
                            "vsse32.v v12, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_2_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_2_2 = dst_base + 160;
                        asm volatile(
                            "vsse32.v v13, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_2_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_2_3 = dst_base + 161;
                        asm volatile(
                            "vsse32.v v14, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_2_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_3_0 = dst_base + 192;
                        asm volatile(
                            "vsse32.v v15, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_3_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_3_1 = dst_base + 193;
                        asm volatile(
                            "vsse32.v v16, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_3_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_3_2 = dst_base + 224;
                        asm volatile(
                            "vsse32.v v17, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_3_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_3_3 = dst_base + 225;
                        asm volatile(
                            "vsse32.v v18, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_3_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_4_0 = dst_base + 256;
                        asm volatile(
                            "vsse32.v v19, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_4_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_4_1 = dst_base + 257;
                        asm volatile(
                            "vsse32.v v20, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_4_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_4_2 = dst_base + 288;
                        asm volatile(
                            "vsse32.v v21, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_4_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_4_3 = dst_base + 289;
                        asm volatile(
                            "vsse32.v v22, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_4_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_5_0 = dst_base + 320;
                        asm volatile(
                            "vsse32.v v23, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_5_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_5_1 = dst_base + 321;
                        asm volatile(
                            "vsse32.v v24, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_5_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_5_2 = dst_base + 352;
                        asm volatile(
                            "vsse32.v v25, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_5_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_5_3 = dst_base + 353;
                        asm volatile(
                            "vsse32.v v26, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_5_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_6_0 = dst_base + 384;
                        asm volatile(
                            "vsse32.v v27, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_6_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_6_1 = dst_base + 385;
                        asm volatile(
                            "vsse32.v v28, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_6_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_6_2 = dst_base + 416;
                        asm volatile(
                            "vsse32.v v29, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_6_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_6_3 = dst_base + 417;
                        asm volatile(
                            "vsse32.v v30, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_6_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                    }
                }
            }
            {
                const int out_y_base = 14; /* Exact remainder, no padded work. */
                for (int out_x_base = 0; out_x_base < 16; out_x_base += 1) {
                    size_t c = 0;
                    for (; c < 32; c += vl) {
                        const float *grad_base = d_output + (tile_n * 8 + n_base)*8192+out_y_base*512+out_x_base*32+c;
                        const int *index_base = indices + (tile_n * 8 + n_base)*8192+out_y_base*512+out_x_base*32+c;
                        float *dst_base = d_input + (tile_n * 8 + n_base)*32768+c*1024+out_y_base*64+2*out_x_base;
                        const float *grad_0 = grad_base + 0;
                        const int *index_0 = index_base + 0;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_0), [idx] "r"(index_0)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v3, 0\n\t"
                            "vmerge.vvm v3, v3, v1, v0\n\t"
                            : : 
                            : "v0", "v3", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v4, 0\n\t"
                            "vmerge.vvm v4, v4, v1, v0\n\t"
                            : : 
                            : "v0", "v4", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v5, 0\n\t"
                            "vmerge.vvm v5, v5, v1, v0\n\t"
                            : : 
                            : "v0", "v5", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v6, 0\n\t"
                            "vmerge.vvm v6, v6, v1, v0\n\t"
                            : : 
                            : "v0", "v6", "memory");
                        const float *grad_1 = grad_base + 512;
                        const int *index_1 = index_base + 512;
                        asm volatile(
                            "vle32.v v1, (%[grad])\n\t"
                            "vle32.v v2, (%[idx])\n\t"
                            : : [grad] "r"(grad_1), [idx] "r"(index_1)
                            : "v1", "v2", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 0\n\t"
                            "vmv.v.i v7, 0\n\t"
                            "vmerge.vvm v7, v7, v1, v0\n\t"
                            : : 
                            : "v0", "v7", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 1\n\t"
                            "vmv.v.i v8, 0\n\t"
                            "vmerge.vvm v8, v8, v1, v0\n\t"
                            : : 
                            : "v0", "v8", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 2\n\t"
                            "vmv.v.i v9, 0\n\t"
                            "vmerge.vvm v9, v9, v1, v0\n\t"
                            : : 
                            : "v0", "v9", "memory");
                        asm volatile(
                            "vmseq.vi v0, v2, 3\n\t"
                            "vmv.v.i v10, 0\n\t"
                            "vmerge.vvm v10, v10, v1, v0\n\t"
                            : : 
                            : "v0", "v10", "memory");
                        float *dst_0_0 = dst_base + 0;
                        asm volatile(
                            "vsse32.v v3, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_1 = dst_base + 1;
                        asm volatile(
                            "vsse32.v v4, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_2 = dst_base + 32;
                        asm volatile(
                            "vsse32.v v5, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_0_3 = dst_base + 33;
                        asm volatile(
                            "vsse32.v v6, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_0_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_0 = dst_base + 64;
                        asm volatile(
                            "vsse32.v v7, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_0), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_1 = dst_base + 65;
                        asm volatile(
                            "vsse32.v v8, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_1), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_2 = dst_base + 96;
                        asm volatile(
                            "vsse32.v v9, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_2), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                        float *dst_1_3 = dst_base + 97;
                        asm volatile(
                            "vsse32.v v10, (%[dst]), %[stride]\n\t"
                            : : [dst] "r"(dst_1_3), [stride] "r"((ptrdiff_t)4096)
                            : "memory");
                    }
                }
            }
        }
    }
}
