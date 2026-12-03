/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(5, 3, 1, 2), peak vector registers=31.
 */
/* Handwritten lowering of tiled.c. Pluto marks the zero pass for RVV. */
#include <stddef.h>
#include "../../../memcpy_vec.h"
#include "../../../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][32][32][32];
float dO[32][34][34][32];
float W[3][3][32][32];
static float W_RSKC[3][3][32][32];
float dI[32][32][32][32];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 32 * 32);
}

void prepare_dinput_weights(void)
{
    /* Pack by input channel and rotate the kernel taps during preparation. */
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int k = 0; k < 32; ++k)
                for (int c = 0; c < 32; ++c)
                    W_RSKC[r][s][k][c] = W[2 - r][2 - s][c][k];
}

void pad_dO_NHWC(void)
{
    pad_dO_data();
    prepare_dinput_weights();
}

void dInput_NHWC(void)
{
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 32; ++h)
            for (int w = 0; w < 32; ++w) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dI[n][h][w][c])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));

    /* MAC pass. Pluto leaves the skewed k reduction innermost. */
    for (int n = 0; n < 30; n += 5) {
        for (int h = 0; h < 30; h += 3) {
            for (int w = 0; w < 32; w += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    if (avl > 1 * vlmax) {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                        const size_t tail_vl = min(vl, avl - 1 * vl);
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c]) : "v8", "memory");
                        asm volatile("vle32.v v9, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n + 3][h + 2][w][c]) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 4][h + 2][w][c]) : "v14", "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vle32.v v15, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v16", "memory");
                        asm volatile("vle32.v v17, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "v17", "memory");
                        asm volatile("vle32.v v18, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v18", "memory");
                        asm volatile("vle32.v v19, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v19", "memory");
                        asm volatile("vle32.v v20, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "v20", "memory");
                        asm volatile("vle32.v v21, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v21", "memory");
                        asm volatile("vle32.v v22, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "v22", "memory");
                        asm volatile("vle32.v v23, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "v23", "memory");
                        asm volatile("vle32.v v24, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "v24", "memory");
                        asm volatile("vle32.v v25, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c + 1 * vl]) : "v25", "memory");
                        asm volatile("vle32.v v26, (%0)"
                                     :: "r"(&dI[n + 3][h + 2][w][c + 1 * vl]) : "v26", "memory");
                        asm volatile("vle32.v v27, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "v27", "memory");
                        asm volatile("vle32.v v28, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c + 1 * vl]) : "v28", "memory");
                        asm volatile("vle32.v v29, (%0)"
                                     :: "r"(&dI[n + 4][h + 2][w][c + 1 * vl]) : "v29", "memory");
                        if (tail_vl == vl) {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v30", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                     :: "f"(dO[n + 3][h + 2 + r][w + s][k]) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                     :: "f"(dO[n + 4][h + 2 + r][w + s][k]) : "v14");
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v30", "memory");
                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v17");
                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v18");
                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v19");
                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v20");
                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v21");
                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v22");
                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v23");
                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v24");
                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v25");
                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                     :: "f"(dO[n + 3][h + 2 + r][w + s][k]) : "v26");
                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v27");
                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v28");
                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                     :: "f"(dO[n + 4][h + 2 + r][w + s][k]) : "v29");
                                    }
                        } else {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v30", "memory");
                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v17");
                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v18");
                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v19");
                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v20");
                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v21");
                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v22");
                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v23");
                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v24");
                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v25");
                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                     :: "f"(dO[n + 3][h + 2 + r][w + s][k]) : "v26");
                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v27");
                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v28");
                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                     :: "f"(dO[n + 4][h + 2 + r][w + s][k]) : "v29");
                                    }
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v30", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                     :: "f"(dO[n + 3][h + 2 + r][w + s][k]) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                     :: "f"(dO[n + 4][h + 2 + r][w + s][k]) : "v14");
                                    }
                        }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 3][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 3][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 4][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 4][h + 2][w][c]) : "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n + 3][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 3][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v27, (%0)" :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 4][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v29, (%0)" :: "r"(&dI[n + 4][h + 2][w][c + 1 * vl]) : "memory");
                        avl -= 1 * vl + tail_vl;
                    } else {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c]) : "v8", "memory");
                        asm volatile("vle32.v v9, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n + 3][h + 2][w][c]) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 4][h + 2][w][c]) : "v14", "memory");
                        for (int r = 0; r <= 2; ++r)
                            for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                for (int t15 = 31 * r + 31 * t14;
                                     t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 31 * r - 31 * t14;
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v15", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                 :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                 :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                 :: "f"(dO[n + 3][h + r][w + s][k]) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                 :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                 :: "f"(dO[n + 3][h + 2 + r][w + s][k]) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                 :: "f"(dO[n + 4][h + r][w + s][k]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                 :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                 :: "f"(dO[n + 4][h + 2 + r][w + s][k]) : "v14");
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 3][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 3][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 4][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 4][h + 2][w][c]) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
        {
            const int h = 30;
            for (int w = 0; w < 32; w += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    if (avl > 1 * vlmax) {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                        const size_t tail_vl = min(vl, avl - 1 * vl);
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v8", "memory");
                        asm volatile("vle32.v v9, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c]) : "v9", "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v14", "memory");
                        asm volatile("vle32.v v15, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "v16", "memory");
                        asm volatile("vle32.v v17, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c + 1 * vl]) : "v17", "memory");
                        asm volatile("vle32.v v18, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "v18", "memory");
                        asm volatile("vle32.v v19, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c + 1 * vl]) : "v19", "memory");
                        if (tail_vl == vl) {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v20", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v20"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v20"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v20"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v20"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v20"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v20"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v20"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v20"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v20"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v20"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v9");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v20", "memory");
                                        asm volatile("vfmacc.vf v10, %0, v20"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v20"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v20"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v20"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v20"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v14");
                                        asm volatile("vfmacc.vf v15, %0, v20"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v20"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v20"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v17");
                                        asm volatile("vfmacc.vf v18, %0, v20"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v18");
                                        asm volatile("vfmacc.vf v19, %0, v20"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v19");
                                    }
                        } else {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v20", "memory");
                                        asm volatile("vfmacc.vf v10, %0, v20"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v20"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v20"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v20"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v20"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v14");
                                        asm volatile("vfmacc.vf v15, %0, v20"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v20"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v20"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v17");
                                        asm volatile("vfmacc.vf v18, %0, v20"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v18");
                                        asm volatile("vfmacc.vf v19, %0, v20"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v19");
                                    }
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v20", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v20"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v20"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v20"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v20"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v20"
                                                     :: "f"(dO[n + 2][h + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v20"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v20"
                                                     :: "f"(dO[n + 3][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v20"
                                                     :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v20"
                                                     :: "f"(dO[n + 4][h + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v20"
                                                     :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v9");
                                    }
                        }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 3][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 4][h + 1][w][c]) : "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 3][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 4][h + 1][w][c + 1 * vl]) : "memory");
                        avl -= 1 * vl + tail_vl;
                    } else {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 3][h + 1][w][c]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v8", "memory");
                        asm volatile("vle32.v v9, (%0)"
                                     :: "r"(&dI[n + 4][h + 1][w][c]) : "v9", "memory");
                        for (int r = 0; r <= 2; ++r)
                            for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                for (int t15 = 31 * r + 31 * t14;
                                     t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 31 * r - 31 * t14;
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v10", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                 :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                 :: "f"(dO[n + 3][h + r][w + s][k]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                 :: "f"(dO[n + 3][h + 1 + r][w + s][k]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                 :: "f"(dO[n + 4][h + r][w + s][k]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                 :: "f"(dO[n + 4][h + 1 + r][w + s][k]) : "v9");
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 3][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 4][h + 1][w][c]) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
    }
    {
        const int n = 30;
        for (int h = 0; h < 30; h += 3) {
            for (int w = 0; w < 32; w += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    if (avl > 1 * vlmax) {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                        const size_t tail_vl = min(vl, avl - 1 * vl);
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c]) : "v5", "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "v8", "memory");
                        asm volatile("vle32.v v9, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "v11", "memory");
                        if (tail_vl == vl) {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v12", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v12", "memory");
                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v11");
                                    }
                        } else {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v12", "memory");
                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v11");
                                    }
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v12", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    }
                        }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        avl -= 1 * vl + tail_vl;
                    } else {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c]) : "v5", "memory");
                        for (int r = 0; r <= 2; ++r)
                            for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                for (int t15 = 31 * r + 31 * t14;
                                     t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 31 * r - 31 * t14;
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
        {
            const int h = 30;
            for (int w = 0; w < 32; w += 1) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t c = 32 - avl;
                    if (avl > 1 * vlmax) {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                        const size_t tail_vl = min(vl, avl - 1 * vl);
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v3", "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v7", "memory");
                        if (tail_vl == vl) {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v8", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v8", "memory");
                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v7");
                                    }
                        } else {
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v8", "memory");
                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v7");
                                    }
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                            for (int r = 0; r <= 2; ++r)
                                for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                    for (int t15 = 31 * r + 31 * t14;
                                         t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                        const int s = t14 - 2 * r;
                                        const int k = t15 - 31 * r - 31 * t14;
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k][c]) : "v8", "memory");
                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                     :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                     :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                    }
                        }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        if (tail_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                        }
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        avl -= 1 * vl + tail_vl;
                    } else {
                        size_t vl;
                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c]) : "v3", "memory");
                        for (int r = 0; r <= 2; ++r)
                            for (int t14 = 2 * r; t14 <= 2 * r + 2; ++t14)
                                for (int t15 = 31 * r + 31 * t14;
                                     t15 <= 31 * r + 31 * t14 + 31; ++t15) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 31 * r - 31 * t14;
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v4", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v3");
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        avl -= vl;
                    }
                }
            }
        }
    }
}
