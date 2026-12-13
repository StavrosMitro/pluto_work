/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sc, LMUL=2, factors=(3, 1, 5, 1).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>
#include "../../../memcpy_vec.h"
#include "../../../memset_vec.h"

#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][32][32][32];
float dO[32][32][34][34];
float W[32][32][3][3];
static float W_KRSC[32][3][3][32];
float dI[32][32][32][32];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][h + 1][1], dO_raw[n][k][h], 32);
}

void prepare_dinput_weights(void)
{
    /* Pack by input channel and rotate the kernel taps during preparation. */
    for (int k = 0; k < 32; ++k)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 0; c < 32; ++c)
                    W_KRSC[k][r][s][c] = W[k][c][2 - r][2 - s];
}

void pad_dO_NCHW(void)
{
    pad_dO_data();
    prepare_dinput_weights();
}

void dInput_NCHW(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(full_vl) : "r"((size_t)32));

    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t w = 32 - avl;
                    const size_t vl = full_vl;
                    asm volatile(
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [output] "r"(&dI[n][c][h][w])
                        : "v0", "v1", "memory");
                    avl -= vl;
                }
            }

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int h_tile = 0; h_tile < 2; ++h_tile)
            for (int t6 = 0; t6 <= 1; ++t6)
                for (int t7 = 2 * t6; t7 <= 2; ++t7)
                    for (int t8 = max(6 * t6, 3 * t7 - 1); t8 <= min(6 * t6 + 6, 3 * t7 + 2); ++t8) {
                        const int k_lo = max(max(24 * t6, 12 * t7 - 1), 4 * t8 - 1);
                        const int k_hi = min(min(31, 24 * t6 + 23), 4 * t8 + 3);
                        for (int n = 0; n < 30; n += 3) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 5) {
                                    size_t avl = 32;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t w = 32 - avl;
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][h][w]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dI[n][c][h + 1][w]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dI[n][c][h + 2][w]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dI[n][c][h + 3][w]) : "v6", "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dI[n][c][h + 4][w]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dI[n + 1][c][h][w]) : "v10", "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 1][w]) : "v12", "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 2][w]) : "v14", "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 3][w]) : "v16", "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 4][w]) : "v18", "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dI[n + 2][c][h][w]) : "v20", "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dI[n + 2][c][h + 1][w]) : "v22", "v23", "memory");
                                        asm volatile("vle32.v v24, (%0)"
                                                     :: "r"(&dI[n + 2][c][h + 2][w]) : "v24", "v25", "memory");
                                        asm volatile("vle32.v v26, (%0)"
                                                     :: "r"(&dI[n + 2][c][h + 3][w]) : "v26", "v27", "memory");
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&dI[n + 2][c][h + 4][w]) : "v28", "v29", "memory");
                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                 t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                const int r = t13 - 2 * k;
                                                const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                if (s_lo <= s_hi) {
                                                    const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                    const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                    const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_0) : "v0", "v1");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(scalar_1) : "v0", "v1");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(scalar_2) : "v0", "v1");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h + 1 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_0) : "v2", "v3");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(scalar_1) : "v2", "v3");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(scalar_2) : "v2", "v3");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h + 2 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_0) : "v4", "v5");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(scalar_1) : "v4", "v5");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(scalar_2) : "v4", "v5");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h + 3 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_0) : "v6", "v7");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 3 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(scalar_1) : "v6", "v7");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 3 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(scalar_2) : "v6", "v7");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h + 4 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_0) : "v8", "v9");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 4 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(scalar_1) : "v8", "v9");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n][k][h + 4 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(scalar_2) : "v8", "v9");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_0) : "v10", "v11");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(scalar_1) : "v10", "v11");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(scalar_2) : "v10", "v11");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 1 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_0) : "v12", "v13");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(scalar_1) : "v12", "v13");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(scalar_2) : "v12", "v13");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 2 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_0) : "v14", "v15");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(scalar_1) : "v14", "v15");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(scalar_2) : "v14", "v15");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 3 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_0) : "v16", "v17");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 3 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(scalar_1) : "v16", "v17");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 3 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(scalar_2) : "v16", "v17");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 4 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_0) : "v18", "v19");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 4 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(scalar_1) : "v18", "v19");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 1][k][h + 4 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(scalar_2) : "v18", "v19");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_0) : "v20", "v21");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(scalar_1) : "v20", "v21");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(scalar_2) : "v20", "v21");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + 1 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_0) : "v22", "v23");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(scalar_1) : "v22", "v23");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(scalar_2) : "v22", "v23");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + 2 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_0) : "v24", "v25");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(scalar_1) : "v24", "v25");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(scalar_2) : "v24", "v25");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + 3 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_0) : "v26", "v27");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 3 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(scalar_1) : "v26", "v27");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 3 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(scalar_2) : "v26", "v27");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + 4 + r][w + s_lo]) : "v30", "v31", "memory");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(scalar_0) : "v28", "v29");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 4 + r][w + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(scalar_1) : "v28", "v29");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(dO[n + 2][k][h + 4 + r][w + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(scalar_2) : "v28", "v29");
                                                    }
                                                }
                                            }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 2][c][h + 1][w]) : "memory");
                                        asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 2][c][h + 2][w]) : "memory");
                                        asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 2][c][h + 3][w]) : "memory");
                                        asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 2][c][h + 4][w]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                }
                                {
                                    const int h = 16 * h_tile + 15;
                                    size_t avl = 32;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t w = 32 - avl;
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][h][w]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dI[n + 1][c][h][w]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dI[n + 2][c][h][w]) : "v4", "v5", "memory");
                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                 t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                const int r = t13 - 2 * k;
                                                const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                if (s_lo <= s_hi) {
                                                    const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                    const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                    const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][k][h + r][w + s_lo]) : "v6", "v7", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_0) : "v0", "v1");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 1 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v0, %0, v6"
                                                                     :: "f"(scalar_1) : "v0", "v1");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 2 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v0, %0, v6"
                                                                     :: "f"(scalar_2) : "v0", "v1");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + r][w + s_lo]) : "v6", "v7", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_0) : "v2", "v3");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 1 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v2, %0, v6"
                                                                     :: "f"(scalar_1) : "v2", "v3");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 2 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v2, %0, v6"
                                                                     :: "f"(scalar_2) : "v2", "v3");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n + 2][k][h + r][w + s_lo]) : "v6", "v7", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_0) : "v4", "v5");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n + 2][k][h + r][w + s_lo + 1 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v4, %0, v6"
                                                                     :: "f"(scalar_1) : "v4", "v5");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(dO[n + 2][k][h + r][w + s_lo + 2 + vl - 1]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v4, %0, v6"
                                                                     :: "f"(scalar_2) : "v4", "v5");
                                                    }
                                                }
                                            }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                }
                            }
                        }
                        {
                            const int n = 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 5) {
                                    size_t avl = 32;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t w = 32 - avl;
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][h][w]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dI[n][c][h + 1][w]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dI[n][c][h + 2][w]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dI[n][c][h + 3][w]) : "v6", "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dI[n][c][h + 4][w]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dI[n + 1][c][h][w]) : "v10", "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 1][w]) : "v12", "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 2][w]) : "v14", "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 3][w]) : "v16", "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dI[n + 1][c][h + 4][w]) : "v18", "v19", "memory");
                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                 t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                const int r = t13 - 2 * k;
                                                const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                if (s_lo <= s_hi) {
                                                    const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                    const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                    const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(scalar_0) : "v0", "v1");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v0, %0, v20"
                                                                     :: "f"(scalar_1) : "v0", "v1");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v0, %0, v20"
                                                                     :: "f"(scalar_2) : "v0", "v1");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h + 1 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                                 :: "f"(scalar_0) : "v2", "v3");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v2, %0, v20"
                                                                     :: "f"(scalar_1) : "v2", "v3");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v2, %0, v20"
                                                                     :: "f"(scalar_2) : "v2", "v3");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h + 2 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(scalar_0) : "v4", "v5");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v4, %0, v20"
                                                                     :: "f"(scalar_1) : "v4", "v5");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v4, %0, v20"
                                                                     :: "f"(scalar_2) : "v4", "v5");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h + 3 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                                 :: "f"(scalar_0) : "v6", "v7");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 3 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v6, %0, v20"
                                                                     :: "f"(scalar_1) : "v6", "v7");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 3 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v6, %0, v20"
                                                                     :: "f"(scalar_2) : "v6", "v7");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h + 4 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(scalar_0) : "v8", "v9");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 4 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v8, %0, v20"
                                                                     :: "f"(scalar_1) : "v8", "v9");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n][k][h + 4 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v8, %0, v20"
                                                                     :: "f"(scalar_2) : "v8", "v9");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                                 :: "f"(scalar_0) : "v10", "v11");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v10, %0, v20"
                                                                     :: "f"(scalar_1) : "v10", "v11");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v10, %0, v20"
                                                                     :: "f"(scalar_2) : "v10", "v11");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 1 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(scalar_0) : "v12", "v13");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v12, %0, v20"
                                                                     :: "f"(scalar_1) : "v12", "v13");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v12, %0, v20"
                                                                     :: "f"(scalar_2) : "v12", "v13");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 2 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                                 :: "f"(scalar_0) : "v14", "v15");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v14, %0, v20"
                                                                     :: "f"(scalar_1) : "v14", "v15");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v14, %0, v20"
                                                                     :: "f"(scalar_2) : "v14", "v15");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 3 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                                 :: "f"(scalar_0) : "v16", "v17");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 3 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v16, %0, v20"
                                                                     :: "f"(scalar_1) : "v16", "v17");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 3 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v16, %0, v20"
                                                                     :: "f"(scalar_2) : "v16", "v17");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + 4 + r][w + s_lo]) : "v20", "v21", "memory");
                                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                                 :: "f"(scalar_0) : "v18", "v19");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 4 + r][w + s_lo + 1 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v18, %0, v20"
                                                                     :: "f"(scalar_1) : "v18", "v19");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v20, v20, %0"
                                                                     :: "f"(dO[n + 1][k][h + 4 + r][w + s_lo + 2 + vl - 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v18, %0, v20"
                                                                     :: "f"(scalar_2) : "v18", "v19");
                                                    }
                                                }
                                            }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                }
                                {
                                    const int h = 16 * h_tile + 15;
                                    size_t avl = 32;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t w = 32 - avl;
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][h][w]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dI[n + 1][c][h][w]) : "v2", "v3", "memory");
                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                 t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                const int r = t13 - 2 * k;
                                                const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                if (s_lo <= s_hi) {
                                                    const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                    const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                    const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][k][h + r][w + s_lo]) : "v4", "v5", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_0) : "v0", "v1");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v0, %0, v4"
                                                                     :: "f"(scalar_1) : "v0", "v1");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(dO[n][k][h + r][w + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v0, %0, v4"
                                                                     :: "f"(scalar_2) : "v0", "v1");
                                                    }
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n + 1][k][h + r][w + s_lo]) : "v4", "v5", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_0) : "v2", "v3");
                                                    if (s_lo < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(scalar_1) : "v2", "v3");
                                                    }
                                                    if (s_lo + 1 < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(dO[n + 1][k][h + r][w + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(scalar_2) : "v2", "v3");
                                                    }
                                                }
                                            }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                }
                            }
                        }
                    }
}
