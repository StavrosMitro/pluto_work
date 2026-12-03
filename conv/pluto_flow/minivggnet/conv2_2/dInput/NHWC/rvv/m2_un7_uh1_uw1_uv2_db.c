/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=2, factors=(7, 1, 1, 2).
 * Peak physical vector registers=32.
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
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(full_vl) : "r"((size_t)64));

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
                        : "v0", "v1", "memory");
                    avl -= vl;
                }
            }

    /* Pluto leaves k innermost and emits the reduction without a vector pragma. */

    for (int t8 = 0; t8 <= 1; ++t8) {
        const int r_lo = max(0, ceild(512 * t8 - 189, 189));
        for (int n = 0; n < 28; n += 7) {
            for (int h = 0; h < 16; h += 1) {
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v8", "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 5][h][w][c]) : "v10", "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 6][h][w][c]) : "v12", "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v14", "v15", "memory");
                        asm volatile("vle32.v v16, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v16", "v17", "memory");
                        asm volatile("vle32.v v18, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v18", "v19", "memory");
                        asm volatile("vle32.v v20, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "v20", "v21", "memory");
                        asm volatile("vle32.v v22, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "v22", "v23", "memory");
                        asm volatile("vle32.v v24, (%0)"
                                     :: "r"(&dI[n + 5][h][w][c + 1 * vl]) : "v24", "v25", "memory");
                        asm volatile("vle32.v v26, (%0)"
                                     :: "r"(&dI[n + 6][h][w][c + 1 * vl]) : "v26", "v27", "memory");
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
                                    const float scalar_6 = dO[n + 3][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 3][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v28", "v29", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v28"
                                                 :: "f"(scalar_0) : "v0", "v1");
                                    if (paired) {
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v30", "v31", "memory");
                                    }
                                    asm volatile("vfmacc.vf v2, %0, v28"
                                                 :: "f"(scalar_2) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                 :: "f"(scalar_4) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v28"
                                                 :: "f"(scalar_6) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v28"
                                                 :: "f"(dO[n + 4][h + r][w + s][k]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v28"
                                                 :: "f"(dO[n + 5][h + r][w + s][k]) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v28"
                                                 :: "f"(dO[n + 6][h + r][w + s][k]) : "v12", "v13");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                     :: "f"(scalar_1) : "v0", "v1");
                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                     :: "f"(scalar_3) : "v2", "v3");
                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                     :: "f"(scalar_5) : "v4", "v5");
                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                     :: "f"(scalar_7) : "v6", "v7");
                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k + 1]) : "v8", "v9");
                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                     :: "f"(dO[n + 5][h + r][w + s][k + 1]) : "v10", "v11");
                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                     :: "f"(dO[n + 6][h + r][w + s][k + 1]) : "v12", "v13");
                                    }
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v28", "v29", "memory");
                                    asm volatile("vfmacc.vf v14, %0, v28"
                                                 :: "f"(scalar_0) : "v14", "v15");
                                    if (paired) {
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v30", "v31", "memory");
                                    }
                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                 :: "f"(scalar_2) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v28"
                                                 :: "f"(scalar_4) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v28"
                                                 :: "f"(scalar_6) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                 :: "f"(dO[n + 4][h + r][w + s][k]) : "v22", "v23");
                                    asm volatile("vfmacc.vf v24, %0, v28"
                                                 :: "f"(dO[n + 5][h + r][w + s][k]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v28"
                                                 :: "f"(dO[n + 6][h + r][w + s][k]) : "v26", "v27");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                     :: "f"(scalar_1) : "v14", "v15");
                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                     :: "f"(scalar_3) : "v16", "v17");
                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                     :: "f"(scalar_5) : "v18", "v19");
                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                     :: "f"(scalar_7) : "v20", "v21");
                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                     :: "f"(dO[n + 4][h + r][w + s][k + 1]) : "v22", "v23");
                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                     :: "f"(dO[n + 5][h + r][w + s][k + 1]) : "v24", "v25");
                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                     :: "f"(dO[n + 6][h + r][w + s][k + 1]) : "v26", "v27");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 5][h][w][c]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 6][h][w][c]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 4][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 5][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 6][h][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n + 4][h][w][c]) : "v8", "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 5][h][w][c]) : "v10", "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 6][h][w][c]) : "v12", "v13", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v14", "v15", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v14"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0", "v1");
                                    if (paired) {
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v16", "v17", "memory");
                                    }
                                    asm volatile("vfmacc.vf v2, %0, v14"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v14"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v14"
                                                 :: "f"(dO[n + 3][h + r][w + s][k]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v14"
                                                 :: "f"(dO[n + 4][h + r][w + s][k]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v14"
                                                 :: "f"(dO[n + 5][h + r][w + s][k]) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v14"
                                                 :: "f"(dO[n + 6][h + r][w + s][k]) : "v12", "v13");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0", "v1");
                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v2", "v3");
                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v4", "v5");
                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                     :: "f"(dO[n + 3][h + r][w + s][k + 1]) : "v6", "v7");
                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                     :: "f"(dO[n + 4][h + r][w + s][k + 1]) : "v8", "v9");
                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                     :: "f"(dO[n + 5][h + r][w + s][k + 1]) : "v10", "v11");
                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                     :: "f"(dO[n + 6][h + r][w + s][k + 1]) : "v12", "v13");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][h][w][c]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 5][h][w][c]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 6][h][w][c]) : "memory");
                        avl -= 1 * vl;
                    }
                }
            }
        }
        {
            const int n = 28;
            for (int h = 0; h < 16; h += 1) {
                for (int w = 0; w < 16; w += 1) {
                    size_t avl = 64;
                    const size_t vl = full_vl;
                    while (avl >= 2 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "v7", "memory");
                        asm volatile("vle32.v v8, (%0)"
                                     :: "r"(&dI[n][h][w][c + 1 * vl]) : "v8", "v9", "memory");
                        asm volatile("vle32.v v10, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "v10", "v11", "memory");
                        asm volatile("vle32.v v12, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "v12", "v13", "memory");
                        asm volatile("vle32.v v14, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "v14", "v15", "memory");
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
                                    const float scalar_6 = dO[n + 3][h + r][w + s][k];
                                    const float scalar_7 = paired ? dO[n + 3][h + r][w + s][k + 1] : 0.0f;
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v16", "v17", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_0) : "v0", "v1");
                                    if (paired) {
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v18", "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_2) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(scalar_4) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(scalar_6) : "v6", "v7");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v18"
                                                     :: "f"(scalar_1) : "v0", "v1");
                                        asm volatile("vfmacc.vf v2, %0, v18"
                                                     :: "f"(scalar_3) : "v2", "v3");
                                        asm volatile("vfmacc.vf v4, %0, v18"
                                                     :: "f"(scalar_5) : "v4", "v5");
                                        asm volatile("vfmacc.vf v6, %0, v18"
                                                     :: "f"(scalar_7) : "v6", "v7");
                                    }
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c + 1 * vl]) : "v16", "v17", "memory");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_0) : "v8", "v9");
                                    if (paired) {
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c + 1 * vl]) : "v18", "v19", "memory");
                                    }
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_2) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(scalar_4) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(scalar_6) : "v14", "v15");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v8, %0, v18"
                                                     :: "f"(scalar_1) : "v8", "v9");
                                        asm volatile("vfmacc.vf v10, %0, v18"
                                                     :: "f"(scalar_3) : "v10", "v11");
                                        asm volatile("vfmacc.vf v12, %0, v18"
                                                     :: "f"(scalar_5) : "v12", "v13");
                                        asm volatile("vfmacc.vf v14, %0, v18"
                                                     :: "f"(scalar_7) : "v14", "v15");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 2][h][w][c + 1 * vl]) : "memory");
                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 3][h][w][c + 1 * vl]) : "memory");
                        avl -= 2 * vl;
                    }
                    if (avl >= 1 * vl) {
                        const size_t c = 64 - avl;
                        asm volatile("vle32.v v0, (%0)"
                                     :: "r"(&dI[n][h][w][c]) : "v0", "v1", "memory");
                        asm volatile("vle32.v v2, (%0)"
                                     :: "r"(&dI[n + 1][h][w][c]) : "v2", "v3", "memory");
                        asm volatile("vle32.v v4, (%0)"
                                     :: "r"(&dI[n + 2][h][w][c]) : "v4", "v5", "memory");
                        asm volatile("vle32.v v6, (%0)"
                                     :: "r"(&dI[n + 3][h][w][c]) : "v6", "v7", "memory");
                        for (int r = r_lo; r <= 2; ++r)
                            for (int t14 = max(ceild(512 * t8 - 63 * r - 63, 63), 2 * r);
                                 t14 <= 2 * r + 2; ++t14)
                                for (int t15 = max(512 * t8, 63 * r + 63 * t14);
                                     t15 <= min(512 * t8 + 511, 63 * r + 63 * t14 + 63); t15 += 2) {
                                    const int s = t14 - 2 * r;
                                    const int k = t15 - 63 * r - 63 * t14;
                                    const int paired = t15 < min(512 * t8 + 511, 63 * r + 63 * t14 + 63);
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&W_RSKC[r][s][k][c]) : "v8", "v9", "memory");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(dO[n][h + r][w + s][k]) : "v0", "v1");
                                    if (paired) {
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&W_RSKC[r][s][k + 1][c]) : "v10", "v11", "memory");
                                    }
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(dO[n + 1][h + r][w + s][k]) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(dO[n + 2][h + r][w + s][k]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(dO[n + 3][h + r][w + s][k]) : "v6", "v7");
                                    if (paired) {
                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                     :: "f"(dO[n][h + r][w + s][k + 1]) : "v0", "v1");
                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                     :: "f"(dO[n + 1][h + r][w + s][k + 1]) : "v2", "v3");
                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                     :: "f"(dO[n + 2][h + r][w + s][k + 1]) : "v4", "v5");
                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                     :: "f"(dO[n + 3][h + r][w + s][k + 1]) : "v6", "v7");
                                    }
                                }
                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][h][w][c]) : "memory");
                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][h][w][c]) : "memory");
                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][h][w][c]) : "memory");
                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][h][w][c]) : "memory");
                        avl -= 1 * vl;
                    }
                }
            }
        }
    }
}
