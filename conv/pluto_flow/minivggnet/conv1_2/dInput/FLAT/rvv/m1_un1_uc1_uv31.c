/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(1, 1, 31), peak vector registers=32.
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
    for (int t_tile = 0; t_tile < 3; ++t_tile)
        for (int n = 0; n < 32; ++n)
            for (int c = 0; c < 32; ++c) {
                size_t avl = min(512, 1088 - 512 * t_tile);
                while (avl > 0) {
                    const size_t t = (size_t)min(1088, 512 * t_tile + 512) - avl;
                    size_t vl;
                    asm volatile(
                        "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dI[n][c][t])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 2 * t5; t6 <= 2; ++t6)
                    for (int t7 = max(6 * t5, 3 * t6 - 1); t7 <= min(6 * t5 + 6, 3 * t6 + 2); ++t7) {
                        const int k_lo = max(max(24 * t5, 12 * t6 - 1), 4 * t7 - 1);
                        const int k_hi = min(min(31, 24 * t5 + 23), 4 * t7 + 3);
                        const size_t tile_span = min(512, 1088 - 512 * t_tile);
                        for (int n = 0; n < 32; n += 1) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 1) {
                                size_t avl = tile_span;
                                while (avl > 0) {
                                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                    if (avl > 30 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 30 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][t]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dI[n][c][t + 1 * vl]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dI[n][c][t + 2 * vl]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dI[n][c][t + 3 * vl]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dI[n][c][t + 4 * vl]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dI[n][c][t + 5 * vl]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dI[n][c][t + 6 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dI[n][c][t + 7 * vl]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dI[n][c][t + 8 * vl]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dI[n][c][t + 9 * vl]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dI[n][c][t + 10 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dI[n][c][t + 11 * vl]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dI[n][c][t + 12 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dI[n][c][t + 13 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dI[n][c][t + 14 * vl]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dI[n][c][t + 15 * vl]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dI[n][c][t + 16 * vl]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dI[n][c][t + 17 * vl]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dI[n][c][t + 18 * vl]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dI[n][c][t + 19 * vl]) : "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dI[n][c][t + 20 * vl]) : "v20", "memory");
                                        asm volatile("vle32.v v21, (%0)"
                                                     :: "r"(&dI[n][c][t + 21 * vl]) : "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dI[n][c][t + 22 * vl]) : "v22", "memory");
                                        asm volatile("vle32.v v23, (%0)"
                                                     :: "r"(&dI[n][c][t + 23 * vl]) : "v23", "memory");
                                        asm volatile("vle32.v v24, (%0)"
                                                     :: "r"(&dI[n][c][t + 24 * vl]) : "v24", "memory");
                                        asm volatile("vle32.v v25, (%0)"
                                                     :: "r"(&dI[n][c][t + 25 * vl]) : "v25", "memory");
                                        asm volatile("vle32.v v26, (%0)"
                                                     :: "r"(&dI[n][c][t + 26 * vl]) : "v26", "memory");
                                        asm volatile("vle32.v v27, (%0)"
                                                     :: "r"(&dI[n][c][t + 27 * vl]) : "v27", "memory");
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&dI[n][c][t + 28 * vl]) : "v28", "memory");
                                        asm volatile("vle32.v v29, (%0)"
                                                     :: "r"(&dI[n][c][t + 29 * vl]) : "v29", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v30, (%0)"
                                                     :: "r"(&dI[n][c][t + 30 * vl]) : "v30", "memory");
                                        if (tail_vl == vl) {
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                                     t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                                    const int r = t11 - 2 * k;
                                                    const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                                    const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v0, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 1 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v1, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 2 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v2, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 3 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v3, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 4 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v4, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 5 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v5, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 6 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v6, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v7, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 7 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v7, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 8 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 8 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v8, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 9 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v9, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 9 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v9, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 10 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 10 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v10, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 11 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v11, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 11 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v11, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 12 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 12 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v12, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 13 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v13, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 13 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v13, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 14 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v14, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 14 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v14, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 15 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v15, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 15 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v15, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 16 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v16, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 16 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v16, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 17 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v17, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 17 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v17, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 18 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v18, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 18 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v18, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 19 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v19, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 19 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v19, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 20 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v20, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v20");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 20 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v20, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v20");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 21 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v21, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v21");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 21 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v21, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v21");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 22 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v22, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v22");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 22 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v22, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v22");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 23 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v23, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v23");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 23 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v23, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v23");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 24 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v24, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v24");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 24 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v24, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v24");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 25 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v25, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v25");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 25 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v25, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v25");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 26 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v26, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v26");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 26 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v26, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v26");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 27 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v27, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v27");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 27 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v27, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v27");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 28 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v28, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v28");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 28 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v28, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v28");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 29 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v29, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v29");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 29 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v29, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v29");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 30 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v30, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v30");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 30 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v30, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v30");
                                                        }
                                                    }
                                                }
                                        } else {
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                                     t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                                    const int r = t11 - 2 * k;
                                                    const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                                    const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 30 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v30, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v30");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 30 * vl + 34 * r + s + tail_vl]) : "v31");
                                                            asm volatile("vfmacc.vf v30, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v30");
                                                        }
                                                    }
                                                }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int k = k_lo; k <= k_hi; ++k)
                                                for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                                     t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                                    const int r = t11 - 2 * k;
                                                    const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                                    const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v0, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 1 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v1, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v1");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 1 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v1, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v1");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 2 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v2");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 2 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v2, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v2");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 3 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v3");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 3 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v3, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v3");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 4 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v4");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 4 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v4, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v4");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 5 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v5");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 5 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v5, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v5");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 6 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v6");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 6 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v6, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v6");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 7 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v7, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v7");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 7 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v7, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v7");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 8 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v8");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 8 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v8, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v8");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 9 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v9, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v9");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 9 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v9, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v9");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 10 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v10");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 10 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v10, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v10");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 11 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v11, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v11");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 11 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v11, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v11");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 12 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v12");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 12 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v12, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v12");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 13 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v13, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v13");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 13 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v13, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v13");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 14 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v14, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v14");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 14 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v14, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v14");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 15 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v15, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v15");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 15 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v15, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v15");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 16 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v16, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v16");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 16 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v16, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v16");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 17 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v17, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v17");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 17 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v17, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v17");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 18 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v18, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v18");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 18 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v18, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v18");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 19 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v19, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v19");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 19 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v19, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v19");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 20 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v20, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v20");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 20 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v20, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v20");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 21 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v21, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v21");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 21 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v21, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v21");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 22 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v22, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v22");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 22 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v22, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v22");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 23 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v23, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v23");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 23 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v23, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v23");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 24 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v24, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v24");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 24 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v24, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v24");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 25 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v25, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v25");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 25 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v25, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v25");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 26 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v26, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v26");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 26 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v26, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v26");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 27 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v27, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v27");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 27 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v27, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v27");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 28 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v28, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v28");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 28 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v28, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v28");
                                                        }
                                                    }
                                                    for (int s = s_lo; s <= s_hi; s += 2) {
                                                        asm volatile("vle32.v v31, (%0)"
                                                                     :: "r"(&dO[n][k][t + 29 * vl + 34 * r + s]) : "v31", "memory");
                                                        asm volatile("vfmacc.vf v29, %0, v31"
                                                                     :: "f"(W_KRSC[k][r][s][c]) : "v29");
                                                        if (s < s_hi) {
                                                            asm volatile("vfslide1down.vf v31, v31, %0"
                                                                         :: "f"(dO[n][k][t + 29 * vl + 34 * r + s + vl]) : "v31");
                                                            asm volatile("vfmacc.vf v29, %0, v31"
                                                                         :: "f"(W_KRSC[k][r][s + 1][c]) : "v29");
                                                        }
                                                    }
                                                }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dI[n][c][t + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dI[n][c][t + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dI[n][c][t + 3 * vl]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dI[n][c][t + 4 * vl]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dI[n][c][t + 5 * vl]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dI[n][c][t + 6 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dI[n][c][t + 7 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dI[n][c][t + 8 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dI[n][c][t + 9 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dI[n][c][t + 10 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dI[n][c][t + 11 * vl]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dI[n][c][t + 12 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dI[n][c][t + 13 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dI[n][c][t + 14 * vl]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dI[n][c][t + 15 * vl]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dI[n][c][t + 16 * vl]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dI[n][c][t + 17 * vl]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dI[n][c][t + 18 * vl]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dI[n][c][t + 19 * vl]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dI[n][c][t + 20 * vl]) : "memory");
                                        asm volatile("vse32.v v21, (%0)" :: "r"(&dI[n][c][t + 21 * vl]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dI[n][c][t + 22 * vl]) : "memory");
                                        asm volatile("vse32.v v23, (%0)" :: "r"(&dI[n][c][t + 23 * vl]) : "memory");
                                        asm volatile("vse32.v v24, (%0)" :: "r"(&dI[n][c][t + 24 * vl]) : "memory");
                                        asm volatile("vse32.v v25, (%0)" :: "r"(&dI[n][c][t + 25 * vl]) : "memory");
                                        asm volatile("vse32.v v26, (%0)" :: "r"(&dI[n][c][t + 26 * vl]) : "memory");
                                        asm volatile("vse32.v v27, (%0)" :: "r"(&dI[n][c][t + 27 * vl]) : "memory");
                                        asm volatile("vse32.v v28, (%0)" :: "r"(&dI[n][c][t + 28 * vl]) : "memory");
                                        asm volatile("vse32.v v29, (%0)" :: "r"(&dI[n][c][t + 29 * vl]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v30, (%0)" :: "r"(&dI[n][c][t + 30 * vl]) : "memory");
                                        avl -= 30 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dI[n][c][t]) : "v0", "memory");
                                        for (int k = k_lo; k <= k_hi; ++k)
                                            for (int t11 = max(max(2 * k, 24 * t6), 12 * t7 - k - 1);
                                                 t11 <= min(2 * k + 2, 24 * t6 + 23); ++t11) {
                                                const int r = t11 - 2 * k;
                                                const int s_lo = max(24 * t7, 2 * k + 2 * t11) - 2 * k - 2 * t11;
                                                const int s_hi = min(24 * t7 + 23, 2 * k + 2 * t11 + 2) - 2 * k - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v1, (%0)"
                                                                 :: "r"(&dO[n][k][t + 34 * r + s]) : "v1", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v1"
                                                                 :: "f"(W_KRSC[k][r][s][c]) : "v0");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v1, v1, %0"
                                                                     :: "f"(dO[n][k][t + 34 * r + s + vl]) : "v1");
                                                        asm volatile("vfmacc.vf v0, %0, v1"
                                                                     :: "f"(W_KRSC[k][r][s + 1][c]) : "v0");
                                                    }
                                                }
                                            }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dI[n][c][t]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
}
