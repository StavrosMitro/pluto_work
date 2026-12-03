/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sc, LMUL=2, factors=(1, 15, 1).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include "../../../memset_vec.h"
#include "../../../memcpy_vec.h"
#include <stddef.h>

#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float dO_raw[32][64][16][16];
float dO[32][64][326];
float W[64][64][3][3];
static float W_KRSC[64][3][3][64];
float dI[32][64][288];

void pad_dO_data(void)
{
    memset_vectorized_zero_f32((float *)dO, sizeof dO / sizeof(float));
    for (int n = 0; n < 32; ++n)
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * (h + 1) + 1], dO_raw[n][k][h], 16);
}

void prepare_dinput_weights(void)
{
    /* Pack by input channel and rotate the kernel taps during preparation. */
    for (int k = 0; k < 64; ++k)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 0; c < 64; ++c)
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
    const size_t full_vl = min(vlmax, 288u);

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int n = 0; n < 32; ++n)
            for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c) {
                size_t avl = 288;
                while (avl > 0) {
                    const size_t t = 288 - avl;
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

    for (int c_tile = 0; c_tile < 4; ++c_tile)
        for (int t5 = 0; t5 <= 2; ++t5)
            for (int t6 = 2 * t5; t6 <= min(5, 2 * t5 + 2); ++t6)
                for (int t7 = max(6 * t5, 3 * t6 - 1); t7 <= min(min(16, 6 * t5 + 6), 3 * t6 + 2); ++t7) {
                    const int k_lo = max(max(24 * t5, 12 * t6 - 1), 4 * t7 - 1);
                    const int k_hi = min(min(63, 24 * t5 + 23), 4 * t7 + 3);
                    for (int n = 0; n < 32; n += 1) {
                        for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 15) {
                            size_t avl = 288;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t t = 288 - avl;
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
                                             :: "r"(&dI[n][c + 3][t]) : "v6", "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&dI[n][c + 4][t]) : "v8", "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&dI[n][c + 5][t]) : "v10", "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&dI[n][c + 6][t]) : "v12", "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&dI[n][c + 7][t]) : "v14", "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&dI[n][c + 8][t]) : "v16", "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&dI[n][c + 9][t]) : "v18", "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&dI[n][c + 10][t]) : "v20", "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&dI[n][c + 11][t]) : "v22", "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&dI[n][c + 12][t]) : "v24", "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&dI[n][c + 13][t]) : "v26", "v27", "memory");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&dI[n][c + 14][t]) : "v28", "v29", "memory");
                                for (int k = k_lo; k <= k_hi; ++k)
                                    for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                         t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                        const int r = t11 - 2 * k;
                                        const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                        const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                        if (s_lo <= s_hi) {
                                            asm volatile("vle32.v v30, (%0)"
                                                         :: "r"(&dO[n][k][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c]) : "v0", "v1");
                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 1]) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 2]) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 3]) : "v6", "v7");
                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 4]) : "v8", "v9");
                                            asm volatile("vfmacc.vf v10, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 5]) : "v10", "v11");
                                            asm volatile("vfmacc.vf v12, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 6]) : "v12", "v13");
                                            asm volatile("vfmacc.vf v14, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 7]) : "v14", "v15");
                                            asm volatile("vfmacc.vf v16, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 8]) : "v16", "v17");
                                            asm volatile("vfmacc.vf v18, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 9]) : "v18", "v19");
                                            asm volatile("vfmacc.vf v20, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 10]) : "v20", "v21");
                                            asm volatile("vfmacc.vf v22, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 11]) : "v22", "v23");
                                            asm volatile("vfmacc.vf v24, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 12]) : "v24", "v25");
                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 13]) : "v26", "v27");
                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 14]) : "v28", "v29");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 6]) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 7]) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 8]) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 9]) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 10]) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 11]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 12]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 13]) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 14]) : "v28", "v29");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 6]) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 7]) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 8]) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 9]) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 10]) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 11]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 12]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 13]) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 14]) : "v28", "v29");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c + 3][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c + 4][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c + 5][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c + 6][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c + 7][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][c + 8][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c + 9][t]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n][c + 10][t]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n][c + 11][t]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n][c + 12][t]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n][c + 13][t]) : "memory");
                                asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n][c + 14][t]) : "memory");
                                avl -= 1 * vl;
                            }
                            if (avl > 0) {
                                const size_t vl = avl;
                                const size_t t = 288 - avl;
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
                                             :: "r"(&dI[n][c + 3][t]) : "v6", "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&dI[n][c + 4][t]) : "v8", "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&dI[n][c + 5][t]) : "v10", "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&dI[n][c + 6][t]) : "v12", "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&dI[n][c + 7][t]) : "v14", "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&dI[n][c + 8][t]) : "v16", "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&dI[n][c + 9][t]) : "v18", "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&dI[n][c + 10][t]) : "v20", "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&dI[n][c + 11][t]) : "v22", "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&dI[n][c + 12][t]) : "v24", "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&dI[n][c + 13][t]) : "v26", "v27", "memory");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&dI[n][c + 14][t]) : "v28", "v29", "memory");
                                for (int k = k_lo; k <= k_hi; ++k)
                                    for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                         t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                        const int r = t11 - 2 * k;
                                        const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                        const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                        if (s_lo <= s_hi) {
                                            asm volatile("vle32.v v30, (%0)"
                                                         :: "r"(&dO[n][k][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c]) : "v0", "v1");
                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 1]) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 2]) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 3]) : "v6", "v7");
                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 4]) : "v8", "v9");
                                            asm volatile("vfmacc.vf v10, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 5]) : "v10", "v11");
                                            asm volatile("vfmacc.vf v12, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 6]) : "v12", "v13");
                                            asm volatile("vfmacc.vf v14, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 7]) : "v14", "v15");
                                            asm volatile("vfmacc.vf v16, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 8]) : "v16", "v17");
                                            asm volatile("vfmacc.vf v18, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 9]) : "v18", "v19");
                                            asm volatile("vfmacc.vf v20, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 10]) : "v20", "v21");
                                            asm volatile("vfmacc.vf v22, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 11]) : "v22", "v23");
                                            asm volatile("vfmacc.vf v24, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 12]) : "v24", "v25");
                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 13]) : "v26", "v27");
                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                         :: "f"(W_KRSC[k][r][s_lo][c + 14]) : "v28", "v29");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 6]) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 7]) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 8]) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 9]) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 10]) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 11]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 12]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 13]) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c + 14]) : "v28", "v29");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 6]) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 7]) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 8]) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 9]) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 10]) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 11]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 12]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 13]) : "v26", "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c + 14]) : "v28", "v29");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c + 1][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c + 2][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c + 3][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c + 4][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c + 5][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c + 6][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c + 7][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][c + 8][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c + 9][t]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n][c + 10][t]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n][c + 11][t]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n][c + 12][t]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n][c + 13][t]) : "memory");
                                asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n][c + 14][t]) : "memory");
                            }
                        }
                        {
                            const int c = 16 * c_tile + 15;
                            size_t avl = 288;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t t = 288 - avl;
                                if (active_vl != vl) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                    active_vl = vl;
                                }
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                for (int k = k_lo; k <= k_hi; ++k)
                                    for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                         t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                        const int r = t11 - 2 * k;
                                        const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                        const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                        if (s_lo <= s_hi) {
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dO[n][k][t + 18 * r + s_lo]) : "v2", "v3", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v2"
                                                         :: "f"(W_KRSC[k][r][s_lo][c]) : "v0", "v1");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v2, v2, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 1 + vl - 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c]) : "v0", "v1");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v2, v2, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 2 + vl - 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c]) : "v0", "v1");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                avl -= 1 * vl;
                            }
                            if (avl > 0) {
                                const size_t vl = avl;
                                const size_t t = 288 - avl;
                                if (active_vl != vl) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                    active_vl = vl;
                                }
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&dI[n][c][t]) : "v0", "v1", "memory");
                                for (int k = k_lo; k <= k_hi; ++k)
                                    for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                         t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                        const int r = t11 - 2 * k;
                                        const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                        const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                        if (s_lo <= s_hi) {
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dO[n][k][t + 18 * r + s_lo]) : "v2", "v3", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v2"
                                                         :: "f"(W_KRSC[k][r][s_lo][c]) : "v0", "v1");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v2, v2, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 1 + vl - 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(W_KRSC[k][r][s_lo + 1][c]) : "v0", "v1");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v2, v2, %0"
                                                             :: "f"(dO[n][k][t + 18 * r + s_lo + 2 + vl - 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(W_KRSC[k][r][s_lo + 2][c]) : "v0", "v1");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                            }
                        }
                    }
                }
}
