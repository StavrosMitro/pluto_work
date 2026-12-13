/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sc, LMUL=2, factors=(5, 3, 1).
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
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(vlmax));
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
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile(
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [output] "r"(&dI[n][c][t])
                        : "v0", "v1", "memory");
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
                        for (int n = 0; n < 30; n += 5) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v12", "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v14", "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v16", "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n + 3][c][t]) : "v18", "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dI[n + 3][c + 1][t]) : "v20", "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dI[n + 3][c + 2][t]) : "v22", "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&dI[n + 4][c][t]) : "v24", "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&dI[n + 4][c + 1][t]) : "v26", "v27", "memory");
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&dI[n + 4][c + 2][t]) : "v28", "v29", "memory");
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
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(scalar_6) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_4) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_7) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_5) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(scalar_3) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(scalar_6) : "v10", "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_4) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_7) : "v10", "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_5) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v10", "v11");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(scalar_0) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(scalar_3) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(scalar_6) : "v16", "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_1) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_4) : "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_7) : "v16", "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_2) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_5) : "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v16", "v17");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 3][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(scalar_0) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(scalar_3) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(scalar_6) : "v22", "v23");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_1) : "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_4) : "v20", "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_7) : "v22", "v23");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_2) : "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_5) : "v20", "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v22", "v23");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 4][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(scalar_0) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(scalar_3) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(scalar_6) : "v28", "v29");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_1) : "v24", "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_4) : "v26", "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(scalar_7) : "v28", "v29");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_2) : "v24", "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_5) : "v26", "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v28", "v29");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 3][c][t]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 3][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 3][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 4][c][t]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 4][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 4][c + 2][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v12", "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dI[n + 2][c + 1][t]) : "v14", "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dI[n + 2][c + 2][t]) : "v16", "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dI[n + 3][c][t]) : "v18", "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dI[n + 3][c + 1][t]) : "v20", "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dI[n + 3][c + 2][t]) : "v22", "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&dI[n + 4][c][t]) : "v24", "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&dI[n + 4][c + 1][t]) : "v26", "v27", "memory");
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&dI[n + 4][c + 2][t]) : "v28", "v29", "memory");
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
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(scalar_6) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_4) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_7) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_5) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(scalar_3) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(scalar_6) : "v10", "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_4) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_7) : "v10", "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_5) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v10", "v11");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(scalar_0) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(scalar_3) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(scalar_6) : "v16", "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_1) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_4) : "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_7) : "v16", "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_2) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_5) : "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v16", "v17");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 3][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(scalar_0) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(scalar_3) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(scalar_6) : "v22", "v23");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_1) : "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_4) : "v20", "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_7) : "v22", "v23");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_2) : "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_5) : "v20", "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v22", "v23");
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n + 4][k][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(scalar_0) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(scalar_3) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(scalar_6) : "v28", "v29");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_1) : "v24", "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_4) : "v26", "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(scalar_7) : "v28", "v29");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(scalar_2) : "v24", "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(scalar_5) : "v26", "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v28", "v29");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 2][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 3][c][t]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 3][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 3][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 4][c][t]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 4][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 4][c + 2][t]) : "memory");
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 3][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 4][c][t]) : "v8", "v9", "memory");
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
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v10"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v10"
                                                             :: "f"(scalar_0) : "v2", "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_1) : "v2", "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_2) : "v2", "v3");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(scalar_0) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_1) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_2) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 3][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v10"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 4][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v8, %0, v10"
                                                             :: "f"(scalar_0) : "v8", "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(scalar_1) : "v8", "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(scalar_2) : "v8", "v9");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][c][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n + 2][c][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 3][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 4][c][t]) : "v8", "v9", "memory");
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
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v10"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v10"
                                                             :: "f"(scalar_0) : "v2", "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_1) : "v2", "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_2) : "v2", "v3");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 2][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(scalar_0) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_1) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 2][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_2) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 3][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v10"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 3][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n + 4][k][t + 34 * r + s_lo]) : "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v8, %0, v10"
                                                             :: "f"(scalar_0) : "v8", "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(scalar_1) : "v8", "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(dO[n + 4][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(scalar_2) : "v8", "v9");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 2][c][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 3][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 4][c][t]) : "memory");
                                }
                            }
                        }
                        {
                            const int n = 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v10", "v11", "memory");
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
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(scalar_6) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_4) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_7) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_5) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v12"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v12"
                                                             :: "f"(scalar_3) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v12"
                                                             :: "f"(scalar_6) : "v10", "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_4) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_7) : "v10", "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_5) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v10", "v11");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n][c + 1][t]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dI[n][c + 2][t]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dI[n + 1][c + 1][t]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dI[n + 1][c + 2][t]) : "v10", "v11", "memory");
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
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(scalar_6) : "v4", "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_4) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_7) : "v4", "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_5) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                }
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v12"
                                                             :: "f"(scalar_0) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v12"
                                                             :: "f"(scalar_3) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v12"
                                                             :: "f"(scalar_6) : "v10", "v11");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_1) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_4) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_7) : "v10", "v11");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_5) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v10", "v11");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c + 1][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 1][c + 2][t]) : "memory");
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                size_t avl = tile_span;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v2", "v3", "memory");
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
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v4", "v5", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                }
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v4", "v5", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                             :: "f"(scalar_0) : "v2", "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_1) : "v2", "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2", "v3");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                    avl -= 1 * vl;
                                }
                                if (avl > 0) {
                                    const size_t vl = avl;
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (active_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                        active_vl = vl;
                                    }
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dI[n + 1][c][t]) : "v2", "v3", "memory");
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
                                                             :: "r"(&dO[n][k][t + 34 * r + s_lo]) : "v4", "v5", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                             :: "f"(scalar_0) : "v0", "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_1) : "v0", "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_2) : "v0", "v1");
                                                }
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n + 1][k][t + 34 * r + s_lo]) : "v4", "v5", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                             :: "f"(scalar_0) : "v2", "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 1 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_1) : "v2", "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(dO[n + 1][k][t + 34 * r + s_lo + 2 + vl - 1]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2", "v3");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 1][c][t]) : "memory");
                                }
                            }
                        }
                    }
}
