/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sp, LMUL=1, factors=(3, 3, 3).
 * Peak physical vector registers=29.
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
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 3 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 1 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t + 1 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t + 1 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 2 * vl]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 2 * vl]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 2 * vl]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 2 * vl]) : "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 2 * vl]) : "v24", "memory");
                                    asm volatile("vle32.v v25, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t + 2 * vl]) : "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t + 2 * vl]) : "v26", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v27"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v27"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v27"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v28"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v28"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v28"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v3, %0, v28"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v28"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v3, %0, v28"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v28"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v27"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v7, %0, v27"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v27"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v28"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v10, %0, v28"
                                                             :: "f"(scalar_3) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v28"
                                                             :: "f"(scalar_6) : "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v28"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                                 :: "f"(scalar_7) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v28"
                                                                 :: "f"(scalar_5) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v27"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v13, %0, v27"
                                                             :: "f"(scalar_3) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v27"
                                                             :: "f"(scalar_6) : "v14");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                                 :: "f"(scalar_1) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                                 :: "f"(scalar_7) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                                 :: "f"(scalar_2) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                                 :: "f"(scalar_5) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v28"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v16, %0, v28"
                                                             :: "f"(scalar_3) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v28"
                                                             :: "f"(scalar_6) : "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                                 :: "f"(scalar_1) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                                 :: "f"(scalar_7) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                                 :: "f"(scalar_2) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                                 :: "f"(scalar_5) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v17");
                                                }
                                                asm volatile("vfmacc.vf v18, %0, v27"
                                                             :: "f"(scalar_0) : "v18");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v19, %0, v27"
                                                             :: "f"(scalar_3) : "v19");
                                                asm volatile("vfmacc.vf v20, %0, v27"
                                                             :: "f"(scalar_6) : "v20");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                                 :: "f"(scalar_1) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                                 :: "f"(scalar_4) : "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                                 :: "f"(scalar_7) : "v20");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                                 :: "f"(scalar_2) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                                 :: "f"(scalar_5) : "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v20");
                                                }
                                                asm volatile("vfmacc.vf v21, %0, v28"
                                                             :: "f"(scalar_0) : "v21");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 2 * vl + 34 * r + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v22, %0, v28"
                                                             :: "f"(scalar_3) : "v22");
                                                asm volatile("vfmacc.vf v23, %0, v28"
                                                             :: "f"(scalar_6) : "v23");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v21, %0, v28"
                                                                 :: "f"(scalar_1) : "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                                 :: "f"(scalar_4) : "v22");
                                                    asm volatile("vfmacc.vf v23, %0, v28"
                                                                 :: "f"(scalar_7) : "v23");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v21, %0, v28"
                                                                 :: "f"(scalar_2) : "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                                 :: "f"(scalar_5) : "v22");
                                                    asm volatile("vfmacc.vf v23, %0, v28"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v23");
                                                }
                                                asm volatile("vfmacc.vf v24, %0, v27"
                                                             :: "f"(scalar_0) : "v24");
                                                asm volatile("vfmacc.vf v25, %0, v27"
                                                             :: "f"(scalar_3) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v27"
                                                             :: "f"(scalar_6) : "v26");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                                 :: "f"(scalar_1) : "v24");
                                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                                 :: "f"(scalar_4) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                                 :: "f"(scalar_7) : "v26");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                                 :: "f"(scalar_2) : "v24");
                                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                                 :: "f"(scalar_5) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v26");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n][c + 1][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n][c + 2][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 1][c + 1][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 1][c + 2][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 2][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n + 2][c + 1][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 2][c + 2][t + 2 * vl]) : "memory");
                                    avl -= 3 * vl;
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 1 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n + 2][c][t + 1 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t + 1 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t + 1 * vl]) : "v17", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v18"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v19"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v19"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v18"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v7, %0, v18"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v18"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(scalar_3) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(scalar_6) : "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(scalar_7) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                                 :: "f"(scalar_5) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_3) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(scalar_6) : "v14");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                                 :: "f"(scalar_1) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                                 :: "f"(scalar_7) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                                 :: "f"(scalar_2) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_5) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v19"
                                                             :: "f"(scalar_3) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(scalar_6) : "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(scalar_1) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(scalar_7) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(scalar_2) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                                 :: "f"(scalar_5) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v17");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 2][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 2][c + 2][t + 1 * vl]) : "memory");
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v8", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v10", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v10"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v10"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v8", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v10", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v10"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v10"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 3 * vl) {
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
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v10"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v10"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v9"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 1 * vl + 34 * r + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v10"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v10"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 2 * vl + 34 * r + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(scalar_0) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(dO[n + 2][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_2) : "v8");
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
                                    avl -= 3 * vl;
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
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 3 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 1 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 1 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n][c][t + 2 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 2 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 2 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 2 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 2 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 2 * vl]) : "v17", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v18"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v19"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v19"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v18"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v7, %0, v18"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v18"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(scalar_3) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(scalar_6) : "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(scalar_7) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                                 :: "f"(scalar_5) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v11");
                                                }
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_0) : "v12");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_3) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(scalar_6) : "v14");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                                 :: "f"(scalar_1) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                                 :: "f"(scalar_7) : "v14");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                                 :: "f"(scalar_2) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_5) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v14");
                                                }
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v19"
                                                             :: "f"(scalar_3) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(scalar_6) : "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(scalar_1) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(scalar_7) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(scalar_2) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                                 :: "f"(scalar_5) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v17");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n][c + 1][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c + 2][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c + 1][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 1][c + 2][t + 2 * vl]) : "memory");
                                    avl -= 3 * vl;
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n][c][t + 1 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&dI[n][c + 1][t + 1 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n][c + 2][t + 1 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&dI[n + 1][c][t + 1 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "v11", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v12", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v13", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v12"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v13"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v12", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v13"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v13"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v13"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v13"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v12"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                                asm volatile("vfmacc.vf v7, %0, v12"
                                                             :: "f"(scalar_3) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v12"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(scalar_3) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(scalar_6) : "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                                 :: "f"(scalar_7) : "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                                 :: "f"(scalar_5) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v11");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 1][c + 2][t + 1 * vl]) : "memory");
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v7", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v7"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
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
                                                 :: "r"(&dI[n][c + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v5", "memory");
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
                                                const float scalar_3 = W_KRSC[k][r][s_lo][c + 1];
                                                const float scalar_4 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 1] : 0.0f;
                                                const float scalar_5 = s_lo + 1 < s_hi ? W_KRSC[k][r][s_lo + 2][c + 1] : 0.0f;
                                                const float scalar_6 = W_KRSC[k][r][s_lo][c + 2];
                                                const float scalar_7 = s_lo < s_hi ? W_KRSC[k][r][s_lo + 1][c + 2] : 0.0f;
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v7", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_5) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v7"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 3 * vl) {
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
                                                             :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s_lo]) : "v6", "memory");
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
                                                             :: "r"(&dO[n + 1][k][t + 1 * vl + 34 * r + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 2 * vl + 34 * r + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(dO[n][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_0) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(dO[n + 1][k][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][t + 2 * vl]) : "memory");
                                    avl -= 3 * vl;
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
