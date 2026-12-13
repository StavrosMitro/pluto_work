/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sp, LMUL=1, factors=(3, 1, 10).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>
#include "../../../memcpy_vec.h"
#include "../../../memset_vec.h"

#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][32][32][32];
float dO[32][32][1158];
float W[32][32][3][3];
static float W_KRSC[32][3][3][32];
float dI[32][32][1088];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 32; ++k)
            for (int h = 0; h < 32; ++h)
                memcpy_vectorized_f32(&dO[n][k][34 * (h + 1) + 1], dO_raw[n][k][h], 32);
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

void pad_dO_FLAT(void)
{
    pad_dO_data();
    prepare_dinput_weights();
}

void dInput_FLAT(void)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t full_vl = min(vlmax, 512u);

    for (int t_tile = 0; t_tile < 3; ++t_tile)
        for (int n = 0; n < 32; ++n)
            for (int c = 0; c < 32; ++c) {
                size_t avl = min(512, 1088 - 512 * t_tile);
                while (avl > 0) {
                    const size_t t = (size_t)min(1088, 512 * t_tile + 512) - avl;
                    const size_t vl = min(full_vl, avl);
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile(
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [output] "r"(&dI[n][c][t])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 2 * t5; t6 <= 2; ++t6)
                    for (int t7 = max(6 * t5, 3 * t6 - 1); t7 <= min(6 * t5 + 6, 3 * t6 + 2); ++t7) {
                        const int k_lo = max(max(24 * t5, 12 * t6 - 1), 4 * t7 - 1);
                        const int k_hi = min(min(31, 24 * t5 + 23), 4 * t7 + 3);
                        const size_t tile_span = min(512, 1088 - 512 * t_tile);
                        for (int n = 0; n < 30; n += 3) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 10 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 2 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 3 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n][c][t + 4 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 4 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 4 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n][c][t + 5 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 5 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 5 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n][c][t + 6 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 6 * vl]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 6 * vl]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&dI[n][c][t + 7 * vl]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 7 * vl]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 7 * vl]) : "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&dI[n][c][t + 8 * vl]) : "v24", "memory");
                                    asm volatile("vle32.v v25, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 8 * vl]) : "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 8 * vl]) : "v26", "memory");
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&dI[n][c][t + 9 * vl]) : "v27", "memory");
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 9 * vl]) : "v28", "memory");
                                    asm volatile("vle32.v v29, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 9 * vl]) : "v29", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v30", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v31"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v31"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v31"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v31"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 2 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(scalar_0) : "v8");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_2) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v31"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                                 :: "f"(scalar_1) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                                 :: "f"(scalar_2) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 3 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_1) : "v10");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_2) : "v10");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v31"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                                 :: "f"(scalar_1) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                                 :: "f"(scalar_2) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 4 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_1) : "v12");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_2) : "v12");
                                                }
                                                asm volatile("vfmacc.vf v13, %0, v31"
                                                             :: "f"(scalar_0) : "v13");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 4 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                                 :: "f"(scalar_1) : "v13");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                                 :: "f"(scalar_2) : "v13");
                                                }
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(scalar_0) : "v14");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_1) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_2) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 5 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                                 :: "f"(scalar_1) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                                 :: "f"(scalar_2) : "v15");
                                                }
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(scalar_0) : "v16");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 5 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_1) : "v16");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_2) : "v16");
                                                }
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(scalar_0) : "v17");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                                 :: "f"(scalar_1) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                                 :: "f"(scalar_2) : "v17");
                                                }
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(scalar_0) : "v18");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 6 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_1) : "v18");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_2) : "v18");
                                                }
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(scalar_0) : "v19");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 6 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                                 :: "f"(scalar_1) : "v19");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                                 :: "f"(scalar_2) : "v19");
                                                }
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(scalar_0) : "v20");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_1) : "v20");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_2) : "v20");
                                                }
                                                asm volatile("vfmacc.vf v21, %0, v31"
                                                             :: "f"(scalar_0) : "v21");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 7 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                                 :: "f"(scalar_1) : "v21");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                                 :: "f"(scalar_2) : "v21");
                                                }
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(scalar_0) : "v22");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 7 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_1) : "v22");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_2) : "v22");
                                                }
                                                asm volatile("vfmacc.vf v23, %0, v31"
                                                             :: "f"(scalar_0) : "v23");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 8 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                                 :: "f"(scalar_1) : "v23");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                                 :: "f"(scalar_2) : "v23");
                                                }
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(scalar_0) : "v24");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 8 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 8 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_1) : "v24");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 8 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_2) : "v24");
                                                }
                                                asm volatile("vfmacc.vf v25, %0, v31"
                                                             :: "f"(scalar_0) : "v25");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 8 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 8 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                                 :: "f"(scalar_1) : "v25");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 1][k][t + 8 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                                 :: "f"(scalar_2) : "v25");
                                                }
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(scalar_0) : "v26");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n][k][t + 9 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 8 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_1) : "v26");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 8 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_2) : "v26");
                                                }
                                                asm volatile("vfmacc.vf v27, %0, v31"
                                                             :: "f"(scalar_0) : "v27");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 9 * vl + 34 * r + s_lo]) : "v30", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 9 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                                 :: "f"(scalar_1) : "v27");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n][k][t + 9 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                                 :: "f"(scalar_2) : "v27");
                                                }
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(scalar_0) : "v28");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 9 * vl + 34 * r + s_lo]) : "v31", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 9 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(scalar_1) : "v28");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 9 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v30");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(scalar_2) : "v28");
                                                }
                                                asm volatile("vfmacc.vf v29, %0, v31"
                                                             :: "f"(scalar_0) : "v29");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 9 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                                 :: "f"(scalar_1) : "v29");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(dO[n + 2][k][t + 9 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                                 :: "f"(scalar_2) : "v29");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 2][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 1][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 2][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 1][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 2][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n][c][t + 8 * vl]) : "memory");
                                    asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n + 1][c][t + 8 * vl]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 2][c][t + 8 * vl]) : "memory");
                                    asm volatile("vse32.v v27, (%0)" :: "r"(&dI[n][c][t + 9 * vl]) : "memory");
                                    asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 1][c][t + 9 * vl]) : "memory");
                                    asm volatile("vse32.v v29, (%0)" :: "r"(&dI[n + 2][c][t + 9 * vl]) : "memory");
                                    avl -= 10 * vl;
                                }
                                if (avl >= 8 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 2 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 3 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n][c][t + 4 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 4 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 4 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n][c][t + 5 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 5 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 5 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n][c][t + 6 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 6 * vl]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 6 * vl]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&dI[n][c][t + 7 * vl]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 7 * vl]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 7 * vl]) : "v23", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v24", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v24"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v25"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v1, %0, v25"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v1, %0, v25"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v24"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v25"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v3, %0, v25"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v3, %0, v25"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v24"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v25"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v5, %0, v25"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v5, %0, v25"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v24"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v25"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 2 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v7, %0, v25"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v7, %0, v25"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v24"
                                                             :: "f"(scalar_0) : "v8");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                                 :: "f"(scalar_2) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v25"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v9, %0, v25"
                                                                 :: "f"(scalar_1) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v9, %0, v25"
                                                                 :: "f"(scalar_2) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v24"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 3 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                                 :: "f"(scalar_1) : "v10");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                                 :: "f"(scalar_2) : "v10");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v25"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v11, %0, v25"
                                                                 :: "f"(scalar_1) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v11, %0, v25"
                                                                 :: "f"(scalar_2) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v24"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 4 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                                 :: "f"(scalar_1) : "v12");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                                 :: "f"(scalar_2) : "v12");
                                                }
                                                asm volatile("vfmacc.vf v13, %0, v25"
                                                             :: "f"(scalar_0) : "v13");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 4 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v13, %0, v25"
                                                                 :: "f"(scalar_1) : "v13");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v13, %0, v25"
                                                                 :: "f"(scalar_2) : "v13");
                                                }
                                                asm volatile("vfmacc.vf v14, %0, v24"
                                                             :: "f"(scalar_0) : "v14");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                                 :: "f"(scalar_1) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                                 :: "f"(scalar_2) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v25"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 5 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v15, %0, v25"
                                                                 :: "f"(scalar_1) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v15, %0, v25"
                                                                 :: "f"(scalar_2) : "v15");
                                                }
                                                asm volatile("vfmacc.vf v16, %0, v24"
                                                             :: "f"(scalar_0) : "v16");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 5 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                                 :: "f"(scalar_1) : "v16");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                                 :: "f"(scalar_2) : "v16");
                                                }
                                                asm volatile("vfmacc.vf v17, %0, v25"
                                                             :: "f"(scalar_0) : "v17");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v17, %0, v25"
                                                                 :: "f"(scalar_1) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v17, %0, v25"
                                                                 :: "f"(scalar_2) : "v17");
                                                }
                                                asm volatile("vfmacc.vf v18, %0, v24"
                                                             :: "f"(scalar_0) : "v18");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 6 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                                 :: "f"(scalar_1) : "v18");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                                 :: "f"(scalar_2) : "v18");
                                                }
                                                asm volatile("vfmacc.vf v19, %0, v25"
                                                             :: "f"(scalar_0) : "v19");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 6 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v19, %0, v25"
                                                                 :: "f"(scalar_1) : "v19");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v19, %0, v25"
                                                                 :: "f"(scalar_2) : "v19");
                                                }
                                                asm volatile("vfmacc.vf v20, %0, v24"
                                                             :: "f"(scalar_0) : "v20");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                                 :: "f"(scalar_1) : "v20");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 2][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                                 :: "f"(scalar_2) : "v20");
                                                }
                                                asm volatile("vfmacc.vf v21, %0, v25"
                                                             :: "f"(scalar_0) : "v21");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 7 * vl + 34 * r + s_lo]) : "v24", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v21, %0, v25"
                                                                 :: "f"(scalar_1) : "v21");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v21, %0, v25"
                                                                 :: "f"(scalar_2) : "v21");
                                                }
                                                asm volatile("vfmacc.vf v22, %0, v24"
                                                             :: "f"(scalar_0) : "v22");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 7 * vl + 34 * r + s_lo]) : "v25", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                                 :: "f"(scalar_1) : "v22");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v24");
                                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                                 :: "f"(scalar_2) : "v22");
                                                }
                                                asm volatile("vfmacc.vf v23, %0, v25"
                                                             :: "f"(scalar_0) : "v23");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v23, %0, v25"
                                                                 :: "f"(scalar_1) : "v23");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v25, v25, %0"
                                                                 :: "f"(dO[n + 2][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v25");
                                                    asm volatile("vfmacc.vf v23, %0, v25"
                                                                 :: "f"(scalar_2) : "v23");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 2][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 1][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 2][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 1][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 2][c][t + 7 * vl]) : "memory");
                                    avl -= 8 * vl;
                                }
                                if (avl >= 4 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 2 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 3 * vl]) : "v11", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v12", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v13"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v12", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v1, %0, v13"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v1, %0, v13"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v13"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v12", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v13"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v12", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v12"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 2 * vl + 34 * r + s_lo]) : "v12", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v12"
                                                             :: "f"(scalar_0) : "v8");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_2) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v12", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                                 :: "f"(scalar_1) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                                 :: "f"(scalar_2) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v12"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 3 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_1) : "v10");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_2) : "v10");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(scalar_0) : "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                                 :: "f"(scalar_1) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 2][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                                 :: "f"(scalar_2) : "v11");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 2][c][t + 3 * vl]) : "memory");
                                    avl -= 4 * vl;
                                }
                                if (avl >= 2 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v5", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v7"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_0) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v3"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v4", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v4"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v3"
                                                             :: "f"(scalar_0) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v2", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v3"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v4", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v4"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v3"
                                                             :: "f"(scalar_0) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                }
                            }
                        }
                        {
                            const int n = 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 10 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n][c][t + 4 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 4 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n][c][t + 5 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 5 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n][c][t + 6 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 6 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n][c][t + 7 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 7 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n][c][t + 8 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 8 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n][c][t + 9 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 9 * vl]) : "v19", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v20", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v20"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v21"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v1, %0, v21"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v1, %0, v21"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v20"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v21"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v3, %0, v21"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v3, %0, v21"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v20"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v21"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v5, %0, v21"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v5, %0, v21"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v21"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v7, %0, v21"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v7, %0, v21"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                             :: "f"(scalar_0) : "v8");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 4 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(scalar_2) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v21"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v9, %0, v21"
                                                                 :: "f"(scalar_1) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v9, %0, v21"
                                                                 :: "f"(scalar_2) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v20"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 5 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                                 :: "f"(scalar_1) : "v10");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                                 :: "f"(scalar_2) : "v10");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v21"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v11, %0, v21"
                                                                 :: "f"(scalar_1) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v11, %0, v21"
                                                                 :: "f"(scalar_2) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v20"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 6 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(scalar_1) : "v12");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(scalar_2) : "v12");
                                                }
                                                asm volatile("vfmacc.vf v13, %0, v21"
                                                             :: "f"(scalar_0) : "v13");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v13, %0, v21"
                                                                 :: "f"(scalar_1) : "v13");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v13, %0, v21"
                                                                 :: "f"(scalar_2) : "v13");
                                                }
                                                asm volatile("vfmacc.vf v14, %0, v20"
                                                             :: "f"(scalar_0) : "v14");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 7 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                                 :: "f"(scalar_1) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                                 :: "f"(scalar_2) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 8 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v15, %0, v21"
                                                                 :: "f"(scalar_1) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v15, %0, v21"
                                                                 :: "f"(scalar_2) : "v15");
                                                }
                                                asm volatile("vfmacc.vf v16, %0, v20"
                                                             :: "f"(scalar_0) : "v16");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 8 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 8 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                                 :: "f"(scalar_1) : "v16");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 8 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                                 :: "f"(scalar_2) : "v16");
                                                }
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(scalar_0) : "v17");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t + 9 * vl + 34 * r + s_lo]) : "v20", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 8 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v17, %0, v21"
                                                                 :: "f"(scalar_1) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 8 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v17, %0, v21"
                                                                 :: "f"(scalar_2) : "v17");
                                                }
                                                asm volatile("vfmacc.vf v18, %0, v20"
                                                             :: "f"(scalar_0) : "v18");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 9 * vl + 34 * r + s_lo]) : "v21", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 9 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                                 :: "f"(scalar_1) : "v18");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                                 :: "f"(dO[n][k][t + 9 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v20");
                                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                                 :: "f"(scalar_2) : "v18");
                                                }
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(scalar_0) : "v19");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 9 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v19, %0, v21"
                                                                 :: "f"(scalar_1) : "v19");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(dO[n + 1][k][t + 9 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v19, %0, v21"
                                                                 :: "f"(scalar_2) : "v19");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 1][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][c][t + 8 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 1][c][t + 8 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][t + 9 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 1][c][t + 9 * vl]) : "memory");
                                    avl -= 10 * vl;
                                }
                                if (avl >= 8 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n][c][t + 4 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 4 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n][c][t + 5 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 5 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n][c][t + 6 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 6 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n][c][t + 7 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 7 * vl]) : "v15", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v16", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v16"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v17"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v1, %0, v17"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v1, %0, v17"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v16"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v17"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v3, %0, v17"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v3, %0, v17"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v16"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v17"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v5, %0, v17"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v5, %0, v17"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v16"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v17"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v7, %0, v17"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v7, %0, v17"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v16"
                                                             :: "f"(scalar_0) : "v8");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 4 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(scalar_2) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v17"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v9, %0, v17"
                                                                 :: "f"(scalar_1) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 4 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v9, %0, v17"
                                                                 :: "f"(scalar_2) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v16"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 5 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                                 :: "f"(scalar_1) : "v10");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                                 :: "f"(scalar_2) : "v10");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v17"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v11, %0, v17"
                                                                 :: "f"(scalar_1) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 5 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v11, %0, v17"
                                                                 :: "f"(scalar_2) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v16"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 6 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                                 :: "f"(scalar_1) : "v12");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                                 :: "f"(scalar_2) : "v12");
                                                }
                                                asm volatile("vfmacc.vf v13, %0, v17"
                                                             :: "f"(scalar_0) : "v13");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s_lo]) : "v16", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v13, %0, v17"
                                                                 :: "f"(scalar_1) : "v13");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 6 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v13, %0, v17"
                                                                 :: "f"(scalar_2) : "v13");
                                                }
                                                asm volatile("vfmacc.vf v14, %0, v16"
                                                             :: "f"(scalar_0) : "v14");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 7 * vl + 34 * r + s_lo]) : "v17", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                                 :: "f"(scalar_1) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(dO[n][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                                 :: "f"(scalar_2) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v17"
                                                             :: "f"(scalar_0) : "v15");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v15, %0, v17"
                                                                 :: "f"(scalar_1) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v17, v17, %0"
                                                                 :: "f"(dO[n + 1][k][t + 7 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v17");
                                                    asm volatile("vfmacc.vf v15, %0, v17"
                                                                 :: "f"(scalar_2) : "v15");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][t + 4 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][c][t + 5 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c][t + 6 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c][t + 7 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 1][c][t + 7 * vl]) : "memory");
                                    avl -= 8 * vl;
                                }
                                if (avl >= 4 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 3 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 3 * vl]) : "v7", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v8", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v8"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v8", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v8"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v9"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v8", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v8"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v9"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s_lo]) : "v8", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v8"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 3 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                                 :: "f"(dO[n][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(scalar_0) : "v7");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 3 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][t + 3 * vl]) : "memory");
                                    avl -= 4 * vl;
                                }
                                if (avl >= 2 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v3", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v4", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v5", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v5"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v4", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v5", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v5"
                                                             :: "f"(scalar_0) : "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v3"
                                                             :: "f"(scalar_0) : "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v1", "memory");
                                    for (int k = k_lo; k <= k_hi; ++k)
                                        for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                             t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                            const int r = t11 - 2 * k;
                                            const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                            const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W_KRSC[k][r][s_lo][c];
                                                const float scalar_1 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c] : 0.0f;
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v3"
                                                             :: "f"(scalar_0) : "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                }
                            }
                        }
                    }
}
