/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=1, factors=(3, 3, 1, 3).
 * Peak physical vector registers=29.
 */
/* Handwritten lowering of tiled.c. Pluto marks the zero pass for RVV. */
#include "../../../memset_vec.h"
#include "../../../memcpy_vec.h"
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][16][16][64];
float dO[32][18][18][64];
float W[3][3][64][64];
static float W_RSKC[3][3][64][64];
float dI[32][16][16][64];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            memcpy_vectorized_f32(&dO[n][h + 1][1][0], &dO_raw[n][h][0][0], 16 * 64);
}

void prepare_dinput_weights(void)
{
    /* Pack by input channel and rotate the kernel taps during preparation. */
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int k = 0; k < 64; ++k)
                for (int c = 0; c < 64; ++c)
                    W_RSKC[r][s][k][c] = W[2 - r][2 - s][c][k];
}

void pad_dO_NHWC(void)
{
    pad_dO_data();
    prepare_dinput_weights();
}

void dInput_NHWC(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(full_vl) : "r"((size_t)64));

    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t c = 64 - avl;
                    const size_t vl = full_vl;
                    asm volatile(
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [output] "r"(&dI[n][h][w][c])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    /* Pluto leaves k innermost and emits the reduction without a vector pragma. */

    for (int t8 = 0; t8 <= 1; ++t8) {
        const int r_lo = max(0, ceild(512 * t8 - 189, 189));
        for (int n = 0; n < 30; n += 3) {
            for (int h = 0; h < 15; h += 3) {
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 3 * vl) {
                        const size_t c = 64 - avl;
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
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "v14", "memory");
                        asm volatile("vle32.v v15, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "v16", "memory");
                        asm volatile("vle32.v v17, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "v17", "memory");
                        asm volatile("vle32.v v18, (%0)"
                                     :: "r"(&dI[n][h][w][c + 2 * vl]) : "v18", "memory");
                        asm volatile("vle32.v v19, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 2 * vl]) : "v19", "memory");
                        asm volatile("vle32.v v20, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 2 * vl]) : "v20", "memory");
                        asm volatile("vle32.v v21, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "v21", "memory");
                        asm volatile("vle32.v v22, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 2 * vl]) : "v22", "memory");
                        asm volatile("vle32.v v23, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 2 * vl]) : "v23", "memory");
                        asm volatile("vle32.v v24, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 2 * vl]) : "v24", "memory");
                        asm volatile("vle32.v v25, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c + 2 * vl]) : "v25", "memory");
                        asm volatile("vle32.v v26, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c + 2 * vl]) : "v26", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n][h + 1 + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n][h + 1 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n][h + 2 + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n][h + 2 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_6 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v27", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v28", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                 :: "f"(scalar_4) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v27"
                                                 :: "f"(scalar_6) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v27"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v27"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v28"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v28"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v28"
                                                     :: "f"(scalar_5) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v28"
                                                     :: "f"(scalar_7) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v28"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v28"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v28"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v28"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v28"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v8");
                                    }
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v27", "memory");
                                    asm volatile("vfmacc.vf v9, %0, v27"
                                                 :: "f"(scalar_0) : "v9");
                                    if (paired) {
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v28", "memory");
                                    }
                                    asm volatile("vfmacc.vf v10, %0, v27"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v27"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                 :: "f"(scalar_6) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v27"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v27"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v27"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v17");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v9, %0, v28"
                                                     :: "f"(scalar_1) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v28"
                                                     :: "f"(scalar_3) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v28"
                                                     :: "f"(scalar_5) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v28"
                                                     :: "f"(scalar_7) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v28"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v28"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v14");
                                        asm volatile("vfmacc.vf v15, %0, v28"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v28"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v28"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v17");
                                    }
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 2 * vl]) : "v27", "memory");
                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                 :: "f"(scalar_0) : "v18");
                                    if (paired) {
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 2 * vl]) : "v28", "memory");
                                    }
                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                 :: "f"(scalar_2) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                 :: "f"(scalar_4) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v27"
                                                 :: "f"(scalar_6) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v27"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v27"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v26");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v18, %0, v28"
                                                     :: "f"(scalar_1) : "v18");
                                        asm volatile("vfmacc.vf v19, %0, v28"
                                                     :: "f"(scalar_3) : "v19");
                                        asm volatile("vfmacc.vf v20, %0, v28"
                                                     :: "f"(scalar_5) : "v20");
                                        asm volatile("vfmacc.vf v21, %0, v28"
                                                     :: "f"(scalar_7) : "v21");
                                        asm volatile("vfmacc.vf v22, %0, v28"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v22");
                                        asm volatile("vfmacc.vf v23, %0, v28"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v23");
                                        asm volatile("vfmacc.vf v24, %0, v28"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v24");
                                        asm volatile("vfmacc.vf v25, %0, v28"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v25");
                                        asm volatile("vfmacc.vf v26, %0, v28"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v26");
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
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n][h + 1][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n][h + 2][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 2][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n + 2][h + 1][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 2][h + 2][w][c + 2 * vl]) : "memory");
                        avl -= 3 * vl;
                    }
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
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
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "v10", "memory");
                        asm volatile("vle32.v v11, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "v14", "memory");
                        asm volatile("vle32.v v15, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "v16", "memory");
                        asm volatile("vle32.v v17, (%0)"
                                     :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "v17", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n][h + 1 + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n][h + 1 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n][h + 2 + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n][h + 2 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_6 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v18", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(scalar_4) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v18"
                                                 :: "f"(scalar_6) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v18"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v19"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v19"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v19"
                                                     :: "f"(scalar_5) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v19"
                                                     :: "f"(scalar_7) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v19"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v19"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v19"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v19"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v19"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v8");
                                    }
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v18", "memory");
                                    asm volatile("vfmacc.vf v9, %0, v18"
                                                 :: "f"(scalar_0) : "v9");
                                    if (paired) {
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v10, %0, v18"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v18"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_6) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v18"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v18"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v17");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v9, %0, v19"
                                                     :: "f"(scalar_1) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v19"
                                                     :: "f"(scalar_3) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v19"
                                                     :: "f"(scalar_5) : "v11");
                                        asm volatile("vfmacc.vf v12, %0, v19"
                                                     :: "f"(scalar_7) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v19"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v19"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v14");
                                        asm volatile("vfmacc.vf v15, %0, v19"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v19"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v19"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v17");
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
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][h + 2][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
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
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v9", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v10", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(dO[n][h + 1 + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(dO[n][h + 2 + r][w + s][k]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(dO[n + 2][h + 1 + r][w + s][k]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(dO[n + 2][h + 2 + r][w + s][k]) : "v8");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v10"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k + 1]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k + 1]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v10"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v10"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v10"
                                                     :: "f"(dO[n + 2][h + 1 + r][w + s][k + 1]) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v10"
                                                     :: "f"(dO[n + 2][h + 2 + r][w + s][k + 1]) : "v8");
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
                        avl -= 1 * vl;
                    }
                }
            }
            {
                const int h = 15;
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 3 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n][h][w][c + 2 * vl]) : "v6", "memory");
                        asm volatile("vle32.v v7, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 2 * vl]) : "v8", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n + 2][h + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n + 2][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v9", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v10", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(scalar_4) : "v2");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v10"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                     :: "f"(scalar_5) : "v2");
                                    }
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v9", "memory");
                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                 :: "f"(scalar_0) : "v3");
                                    if (paired) {
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v10", "memory");
                                    }
                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                 :: "f"(scalar_4) : "v5");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v3, %0, v10"
                                                     :: "f"(scalar_1) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                     :: "f"(scalar_3) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v10"
                                                     :: "f"(scalar_5) : "v5");
                                    }
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 2 * vl]) : "v9", "memory");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_0) : "v6");
                                    if (paired) {
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 2 * vl]) : "v10", "memory");
                                    }
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_2) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(scalar_4) : "v8");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                     :: "f"(scalar_1) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v10"
                                                     :: "f"(scalar_3) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v10"
                                                     :: "f"(scalar_5) : "v8");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][h][w][c + 2 * vl]) : "memory");
                        avl -= 3 * vl;
                    }
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v5", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n + 2][h + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n + 2][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v7", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(scalar_4) : "v2");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v7"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v7"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v7"
                                                     :: "f"(scalar_5) : "v2");
                                    }
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                 :: "f"(scalar_0) : "v3");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v7", "memory");
                                    }
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_4) : "v5");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v3, %0, v7"
                                                     :: "f"(scalar_1) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v7"
                                                     :: "f"(scalar_3) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v7"
                                                     :: "f"(scalar_5) : "v5");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v2", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v3", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v4", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v2");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v4"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v4"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v2");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        avl -= 1 * vl;
                    }
                }
            }
        }
        {
            const int n = 30;
            for (int h = 0; h < 15; h += 3) {
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 3 * vl) {
                        const size_t c = 64 - avl;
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
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n][h][w][c + 2 * vl]) : "v12", "memory");
                        asm volatile("vle32.v v13, (%0)"
                                     :: "r"(&dI[n][h + 1][w][c + 2 * vl]) : "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n][h + 2][w][c + 2 * vl]) : "v14", "memory");
                        asm volatile("vle32.v v15, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n + 1][h + 1][w][c + 2 * vl]) : "v16", "memory");
                        asm volatile("vle32.v v17, (%0)"
                                     :: "r"(&dI[n + 1][h + 2][w][c + 2 * vl]) : "v17", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n][h + 1 + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n][h + 1 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n][h + 2 + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n][h + 2 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_6 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v18", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(scalar_4) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v18"
                                                 :: "f"(scalar_6) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v18"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v19"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v19"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v19"
                                                     :: "f"(scalar_5) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v19"
                                                     :: "f"(scalar_7) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v19"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v19"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                    }
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v18", "memory");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(scalar_0) : "v6");
                                    if (paired) {
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(scalar_2) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(scalar_4) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v18"
                                                 :: "f"(scalar_6) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v18"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v18"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v11");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v6, %0, v19"
                                                     :: "f"(scalar_1) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v19"
                                                     :: "f"(scalar_3) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v19"
                                                     :: "f"(scalar_5) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v19"
                                                     :: "f"(scalar_7) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v19"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v19"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v11");
                                    }
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 2 * vl]) : "v18", "memory");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_0) : "v12");
                                    if (paired) {
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 2 * vl]) : "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_2) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(scalar_4) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v18"
                                                 :: "f"(scalar_6) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v18"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v17");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v12, %0, v19"
                                                     :: "f"(scalar_1) : "v12");
                                        asm volatile("vfmacc.vf v13, %0, v19"
                                                     :: "f"(scalar_3) : "v13");
                                        asm volatile("vfmacc.vf v14, %0, v19"
                                                     :: "f"(scalar_5) : "v14");
                                        asm volatile("vfmacc.vf v15, %0, v19"
                                                     :: "f"(scalar_7) : "v15");
                                        asm volatile("vfmacc.vf v16, %0, v19"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v16");
                                        asm volatile("vfmacc.vf v17, %0, v19"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v17");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n][h + 1][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][h + 2][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 2 * vl]) : "memory");
                        avl -= 3 * vl;
                    }
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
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
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n][h + 1 + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n][h + 1 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_4 = dO[n][h + 2 + r][w + s][k];
                                    const float scalar_5 = paired ? dO[n][h + 2 + r][w + s][k + 1] : 0.0f;
                                    const float scalar_6 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v12", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v13", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_2) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_4) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                 :: "f"(scalar_6) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v5");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v13"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v13"
                                                     :: "f"(scalar_3) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v13"
                                                     :: "f"(scalar_5) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v13"
                                                     :: "f"(scalar_7) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v13"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v13"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                    }
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v12", "memory");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_0) : "v6");
                                    if (paired) {
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v13", "memory");
                                    }
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(scalar_2) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_4) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_6) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(dO[n + 1][h + 1 + r][w + s][k]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                 :: "f"(dO[n + 1][h + 2 + r][w + s][k]) : "v11");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v6, %0, v13"
                                                     :: "f"(scalar_1) : "v6");
                                        asm volatile("vfmacc.vf v7, %0, v13"
                                                     :: "f"(scalar_3) : "v7");
                                        asm volatile("vfmacc.vf v8, %0, v13"
                                                     :: "f"(scalar_5) : "v8");
                                        asm volatile("vfmacc.vf v9, %0, v13"
                                                     :: "f"(scalar_7) : "v9");
                                        asm volatile("vfmacc.vf v10, %0, v13"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v10");
                                        asm volatile("vfmacc.vf v11, %0, v13"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v11");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][h + 2][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][h + 1][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][h + 2][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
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
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v7", "memory");
                                    }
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
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v7"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v7"
                                                     :: "f"(dO[n][h + 1 + r][w + s][k + 1]) : "v1");
                                        asm volatile("vfmacc.vf v2, %0, v7"
                                                     :: "f"(dO[n][h + 2 + r][w + s][k + 1]) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v7"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v3");
                                        asm volatile("vfmacc.vf v4, %0, v7"
                                                     :: "f"(dO[n + 1][h + 1 + r][w + s][k + 1]) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v7"
                                                     :: "f"(dO[n + 1][h + 2 + r][w + s][k + 1]) : "v5");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h + 2][w][c]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][h + 1][w][c]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h + 2][w][c]) : "memory");
                        avl -= 1 * vl;
                    }
                }
            }
            {
                const int h = 15;
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 3 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n][h][w][c + 2 * vl]) : "v4", "memory");
                        asm volatile("vle32.v v5, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "v5", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v7", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_2) : "v1");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v7"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v7"
                                                     :: "f"(scalar_3) : "v1");
                                    }
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(scalar_0) : "v2");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v7", "memory");
                                    }
                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                 :: "f"(scalar_2) : "v3");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v2, %0, v7"
                                                     :: "f"(scalar_1) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v7"
                                                     :: "f"(scalar_3) : "v3");
                                    }
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 2 * vl]) : "v6", "memory");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_0) : "v4");
                                    if (paired) {
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 2 * vl]) : "v7", "memory");
                                    }
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_2) : "v5");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v4, %0, v7"
                                                     :: "f"(scalar_1) : "v4");
                                        asm volatile("vfmacc.vf v5, %0, v7"
                                                     :: "f"(scalar_3) : "v5");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][h][w][c + 2 * vl]) : "memory");
                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][h][w][c + 2 * vl]) : "memory");
                        avl -= 3 * vl;
                    }
                    if (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v2", "memory");
                        asm volatile("vle32.v v3, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v3", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    const float scalar_0 = dO[n][h + r][w + s][k];
                                    const float scalar_1 = paired ? dO[n][h + r][w + s][k + 1] : 0.0f;
                                    const float scalar_2 = dO[n + 1][h + r][w + s][k];
                                    const float scalar_3 = paired ? dO[n + 1][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v4", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(scalar_0) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v5", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(scalar_2) : "v1");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v5"
                                                     :: "f"(scalar_1) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v5"
                                                     :: "f"(scalar_3) : "v1");
                                    }
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v4", "memory");
                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                 :: "f"(scalar_0) : "v2");
                                    if (paired) {
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v5", "memory");
                                    }
                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                 :: "f"(scalar_2) : "v3");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v2, %0, v5"
                                                     :: "f"(scalar_1) : "v2");
                                        asm volatile("vfmacc.vf v3, %0, v5"
                                                     :: "f"(scalar_3) : "v3");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "memory");
                        asm volatile("vle32.v v1, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v1", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v2", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0");
                                    if (paired) {
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v3", "memory");
                                    }
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v1");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v3"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0");
                                        asm volatile("vfmacc.vf v1, %0, v3"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v1");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        avl -= 1 * vl;
                    }
                }
            }
        }
    }
}
