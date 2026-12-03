/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(3, 1, 5, 2), peak vector registers=31.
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
    for (int n = 0; n < 32; ++n)
        for (int c = 0; c < 32; ++c)
            for (int h = 0; h < 32; ++h) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t w = 32 - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dI[n][c][h][w])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));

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
                                    while (avl > 0) {
                                        const size_t w = 32 - avl;
                                        if (avl > 1 * vlmax) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                            const size_t tail_vl = min(vl, avl - 1 * vl);
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w]) : "v2", "memory");
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w]) : "v3", "memory");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w]) : "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w]) : "v10", "memory");
                                            asm volatile("vle32.v v11, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 1][w]) : "v11", "memory");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 2][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 3][w]) : "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 4][w]) : "v14", "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&dI[n][c][h][w + 1 * vl]) : "v15", "memory");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w + 1 * vl]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w + 1 * vl]) : "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w + 1 * vl]) : "v18", "memory");
                                            asm volatile("vle32.v v19, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w + 1 * vl]) : "v19", "memory");
                                            asm volatile("vle32.v v20, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "v20", "memory");
                                            asm volatile("vle32.v v21, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w + 1 * vl]) : "v21", "memory");
                                            asm volatile("vle32.v v22, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w + 1 * vl]) : "v22", "memory");
                                            asm volatile("vle32.v v23, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w + 1 * vl]) : "v23", "memory");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w + 1 * vl]) : "v24", "memory");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w + 1 * vl]) : "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 1][w + 1 * vl]) : "v26", "memory");
                                            asm volatile("vle32.v v27, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 2][w + 1 * vl]) : "v27", "memory");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 3][w + 1 * vl]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 4][w + 1 * vl]) : "v29", "memory");
                                            if (tail_vl == vl) {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v1, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v3, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v7, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v9, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v10, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v11, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v11, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v12, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v13, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v13, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v14, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v15, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v15, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v16, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v17, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v17, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v18, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v19, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v19, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v20, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v20");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v20");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v21, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v21");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v21, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v21");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v22, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v22");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v22");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v23, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v23");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v23, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v23");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v24, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v24");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v24");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v25, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v25");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v25");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v26");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 1 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v26");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v27, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v27");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 2 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v27");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v28");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 3 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v28");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v29, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v29");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 4 + r][w + 1 * vl + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v29");
                                                            }
                                                        }
                                                    }
                                            } else {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v15, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v15, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v16, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v17, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v17, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v18, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v19, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v19, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v20, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v20");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v20");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v21, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v21");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v21, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v21");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v22, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v22");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v22");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v23, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v23");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v23, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v23");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v24, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v24");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v24");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v25, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v25");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v25");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 1 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v26");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 1 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v26");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 2 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v27, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v27");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 2 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v27");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 3 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v28");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 3 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v28");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 4 + r][w + 1 * vl + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v29, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v29");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 4 + r][w + 1 * vl + s + tail_vl]) : "v30");
                                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v29");
                                                            }
                                                        }
                                                    }
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v1, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v3, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v7, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v9, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v10, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 1 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v11, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 1 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v11, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 2 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v12, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 2 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 3 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v13, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 3 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v13, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v30, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + 4 + r][w + s]) : "v30", "memory");
                                                            asm volatile("vfmacc.vf v14, %0, v30"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                                             :: "f"(dO[n + 2][k][h + 4 + r][w + s + vl]) : "v30");
                                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                            }
                                                        }
                                                    }
                                            }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                            asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 2][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 2][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 2][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c][h + 4][w]) : "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][c][h + 1][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n][c][h + 2][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][h + 3][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n][c][h + 4][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n + 1][c][h + 1][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n + 1][c][h + 2][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n + 1][c][h + 3][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n + 1][c][h + 4][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n + 2][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n + 2][c][h + 1][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v27, (%0)" :: "r"(&dI[n + 2][c][h + 2][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n + 2][c][h + 3][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v29, (%0)" :: "r"(&dI[n + 2][c][h + 4][w + 1 * vl]) : "memory");
                                            avl -= 1 * vl + tail_vl;
                                        } else {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w]) : "v2", "memory");
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w]) : "v3", "memory");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w]) : "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w]) : "v10", "memory");
                                            asm volatile("vle32.v v11, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 1][w]) : "v11", "memory");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 2][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 3][w]) : "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dI[n + 2][c][h + 4][w]) : "v14", "memory");
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                     t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                    const int r = t13 - 2 * k;
                                                    const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                    const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][k][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n][k][h + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v0, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v1, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v2, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v3, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v4, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v5, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v6, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v7, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v7, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v8, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v9, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v9, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v10, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + 1 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v11, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 2][k][h + 1 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v11, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + 2 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 2][k][h + 2 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v12, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + 3 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v13, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 2][k][h + 3 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v13, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + 4 + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v14, %0, v15"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v15, v15, %0"
                                                                         :: "f"(dO[n + 2][k][h + 4 + r][w + s + vl]) : "v15");
                                                            asm volatile("vfmacc.vf v14, %0, v15"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                        }
                                                    }
                                                }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                            asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n + 2][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n + 2][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n + 2][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n + 2][c][h + 4][w]) : "memory");
                                            avl -= vl;
                                        }
                                    }
                                }
                                {
                                    const int h = 16 * h_tile + 15;
                                    size_t avl = 32;
                                    while (avl > 0) {
                                        const size_t w = 32 - avl;
                                        if (avl > 1 * vlmax) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                            const size_t tail_vl = min(vl, avl - 1 * vl);
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w]) : "v2", "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n][c][h][w + 1 * vl]) : "v3", "memory");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w + 1 * vl]) : "v5", "memory");
                                            if (tail_vl == vl) {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v3, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + 1 * vl + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v5, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                    }
                                            } else {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + tail_vl]) : "v6");
                                                                asm volatile("vfmacc.vf v3, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + tail_vl]) : "v6");
                                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + 1 * vl + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + 1 * vl + s + tail_vl]) : "v6");
                                                                asm volatile("vfmacc.vf v5, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                    }
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v6, (%0)"
                                                                         :: "r"(&dO[n + 2][k][h + r][w + s]) : "v6", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v6"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v6, v6, %0"
                                                                             :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v6");
                                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                    }
                                            }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 2][c][h][w + 1 * vl]) : "memory");
                                            avl -= 1 * vl + tail_vl;
                                        } else {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n + 2][c][h][w]) : "v2", "memory");
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                     t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                    const int r = t13 - 2 * k;
                                                    const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                    const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v3, (%0)"
                                                                     :: "r"(&dO[n][k][h + r][w + s]) : "v3", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v3"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v3, v3, %0"
                                                                         :: "f"(dO[n][k][h + r][w + s + vl]) : "v3");
                                                            asm volatile("vfmacc.vf v0, %0, v3"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v3, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + r][w + s]) : "v3", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v3"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v3, v3, %0"
                                                                         :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v3");
                                                            asm volatile("vfmacc.vf v1, %0, v3"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v3, (%0)"
                                                                     :: "r"(&dO[n + 2][k][h + r][w + s]) : "v3", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v3"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v3, v3, %0"
                                                                         :: "f"(dO[n + 2][k][h + r][w + s + vl]) : "v3");
                                                            asm volatile("vfmacc.vf v2, %0, v3"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                        }
                                                    }
                                                }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n + 2][c][h][w]) : "memory");
                                            avl -= vl;
                                        }
                                    }
                                }
                            }
                        }
                        {
                            const int n = 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 5) {
                                    size_t avl = 32;
                                    while (avl > 0) {
                                        const size_t w = 32 - avl;
                                        if (avl > 1 * vlmax) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                            const size_t tail_vl = min(vl, avl - 1 * vl);
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w]) : "v2", "memory");
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w]) : "v3", "memory");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w]) : "v9", "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&dI[n][c][h][w + 1 * vl]) : "v10", "memory");
                                            asm volatile("vle32.v v11, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w + 1 * vl]) : "v11", "memory");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w + 1 * vl]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w + 1 * vl]) : "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w + 1 * vl]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "v15", "memory");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w + 1 * vl]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w + 1 * vl]) : "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w + 1 * vl]) : "v18", "memory");
                                            asm volatile("vle32.v v19, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w + 1 * vl]) : "v19", "memory");
                                            if (tail_vl == vl) {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v0, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v1, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v2, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v3, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v4, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v6, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v7, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v8, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v9, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v10, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v10, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v11, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v11, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v12, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v12, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v13, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v13, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v14, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v14, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v15, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v15, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v16, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v16, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v17, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v17, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v18, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v18, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v19, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + 1 * vl + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v19, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                            }
                                                        }
                                                    }
                                            } else {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v10, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v10, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v11, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v11, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v12, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v12, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v13, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v13, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v14, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v14, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v15, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v15, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v16, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v16, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v17, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v17, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v18, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v18, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + 1 * vl + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v19, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + 1 * vl + s + tail_vl]) : "v20");
                                                                asm volatile("vfmacc.vf v19, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                            }
                                                        }
                                                    }
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v0, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v1, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v2, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v3, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v4, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v4, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v5, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v6, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v7, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v8, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v20, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v20", "memory");
                                                            asm volatile("vfmacc.vf v9, %0, v20"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                                             :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v20");
                                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                            }
                                                        }
                                                    }
                                            }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][c][h + 1][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][h + 2][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n][c][h + 3][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c][h + 4][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n + 1][c][h + 1][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n + 1][c][h + 2][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n + 1][c][h + 3][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n + 1][c][h + 4][w + 1 * vl]) : "memory");
                                            avl -= 1 * vl + tail_vl;
                                        } else {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n][c][h + 1][w]) : "v1", "memory");
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n][c][h + 2][w]) : "v2", "memory");
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n][c][h + 3][w]) : "v3", "memory");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dI[n][c][h + 4][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 1][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 2][w]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 3][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&dI[n + 1][c][h + 4][w]) : "v9", "memory");
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                     t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                    const int r = t13 - 2 * k;
                                                    const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                    const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n][k][h + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n][k][h + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v0, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n][k][h + 1 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n][k][h + 1 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v1, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n][k][h + 2 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n][k][h + 2 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v2, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n][k][h + 3 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n][k][h + 3 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v3, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n][k][h + 4 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n][k][h + 4 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v4, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v5, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 1 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n + 1][k][h + 1 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v6, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 2 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v7, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n + 1][k][h + 2 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v7, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 3 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n + 1][k][h + 3 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v8, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + 4 + r][w + s]) : "v10", "memory");
                                                        asm volatile("vfmacc.vf v9, %0, v10"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v10, v10, %0"
                                                                         :: "f"(dO[n + 1][k][h + 4 + r][w + s + vl]) : "v10");
                                                            asm volatile("vfmacc.vf v9, %0, v10"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                        }
                                                    }
                                                }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][h + 4][w]) : "memory");
                                            asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n + 1][c][h + 1][w]) : "memory");
                                            asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n + 1][c][h + 2][w]) : "memory");
                                            asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n + 1][c][h + 3][w]) : "memory");
                                            asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n + 1][c][h + 4][w]) : "memory");
                                            avl -= vl;
                                        }
                                    }
                                }
                                {
                                    const int h = 16 * h_tile + 15;
                                    size_t avl = 32;
                                    while (avl > 0) {
                                        const size_t w = 32 - avl;
                                        if (avl > 1 * vlmax) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                            const size_t tail_vl = min(vl, avl - 1 * vl);
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v1", "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vle32.v v2, (%0)"
                                                         :: "r"(&dI[n][c][h][w + 1 * vl]) : "v2", "memory");
                                            asm volatile("vle32.v v3, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "v3", "memory");
                                            if (tail_vl == vl) {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v1, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v3, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                    }
                                            } else {
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + 1 * vl + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v2, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n][k][h + r][w + 1 * vl + s + tail_vl]) : "v4");
                                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + 1 * vl + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v3, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + 1 * vl + s + tail_vl]) : "v4");
                                                                asm volatile("vfmacc.vf v3, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                            }
                                                        }
                                                    }
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                                for (int k = k_lo; k <= k_hi; ++k)
                                                    for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                         t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                        const int r = t13 - 2 * k;
                                                        const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                        const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n][k][h + r][w + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v0, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n][k][h + r][w + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                            }
                                                        }
                                                        for (int s = s_lo; s <= s_hi; s += 2) {
                                                            asm volatile("vle32.v v4, (%0)"
                                                                         :: "r"(&dO[n + 1][k][h + r][w + s]) : "v4", "memory");
                                                            asm volatile("vfmacc.vf v1, %0, v4"
                                                                         :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                            if (s < s_hi) {
                                                                asm volatile("vfslide1down.vf v4, v4, %0"
                                                                             :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v4");
                                                                asm volatile("vfmacc.vf v1, %0, v4"
                                                                             :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                            }
                                                        }
                                                    }
                                            }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            if (tail_vl != vl) {
                                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                            }
                                            asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][h][w + 1 * vl]) : "memory");
                                            asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n + 1][c][h][w + 1 * vl]) : "memory");
                                            avl -= 1 * vl + tail_vl;
                                        } else {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v0, (%0)"
                                                         :: "r"(&dI[n][c][h][w]) : "v0", "memory");
                                            asm volatile("vle32.v v1, (%0)"
                                                         :: "r"(&dI[n + 1][c][h][w]) : "v1", "memory");
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t13 = max(max(2 * k, 24 * t7), 12 * t8 - k - 1);
                                                     t13 <= min(2 * k + 2, 24 * t7 + 23); ++t13) {
                                                    const int r = t13 - 2 * k;
                                                    const int s_lo = max(24 * t8, 2 * k + 2 * t13) - 2 * k - 2 * t13;
                                                    const int s_hi = min(24 * t8 + 23, 2 * k + 2 * t13 + 2) - 2 * k - 2 * t13;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v2, (%0)"
                                                                     :: "r"(&dO[n][k][h + r][w + s]) : "v2", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v2"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v2, v2, %0"
                                                                         :: "f"(dO[n][k][h + r][w + s + vl]) : "v2");
                                                            asm volatile("vfmacc.vf v0, %0, v2"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v2, (%0)"
                                                                     :: "r"(&dO[n + 1][k][h + r][w + s]) : "v2", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v2"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v2, v2, %0"
                                                                         :: "f"(dO[n + 1][k][h + r][w + s + vl]) : "v2");
                                                            asm volatile("vfmacc.vf v1, %0, v2"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                }
                                            asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][h][w]) : "memory");
                                            asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n + 1][c][h][w]) : "memory");
                                            avl -= vl;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
