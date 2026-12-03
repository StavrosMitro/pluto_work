/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped, LMUL=1, factors=(15, 1, 1, 1, 1).
 * Peak physical vector registers=31.
 */
/* Handwritten RVV reduction of Pluto's t12 (t) loop. */
#include <stddef.h>

#include "../../memcpy_vec.h"
#include "../../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I_raw[32][64][16][16];
float dO_raw[32][64][16][16];
float I[32][64][326];
float dO[32][64][288];
float dW[64][64][3][3];

void pad_dWeights_FLAT(void)
{
    /* I has an 18 x 18 padded plane plus two trailing guard elements. */
    memset_vectorized_zero_f32(&I[0][0][0], sizeof(I) / sizeof(float));
    /* Positions 16 and 17 of each dO row stay zero. */
    memset_vectorized_zero_f32(&dO[0][0][0], sizeof(dO) / sizeof(float));
    for (int n = 0; n < 32; ++n) {
        for (int c = 0; c < 64; ++c)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&I[n][c][18 * (h + 1) + 1], I_raw[n][c][h],
                                      sizeof(I_raw[n][c][h]) / sizeof(float));
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * h], dO_raw[n][k][h],
                                      sizeof(dO_raw[n][k][h]) / sizeof(float));
    }
}

void dWeights_FLAT(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, tu, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));
                if (c_tile == 0) {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 15) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 3; r += 1) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8");
                                    asm volatile("vmv.v.i v9, 0" ::: "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10");
                                    asm volatile("vmv.v.i v11, 0" ::: "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v16", "memory");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v17", "memory");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k + 3][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n][k + 4][t]) : "v19", "memory");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k + 5][t]) : "v20", "memory");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n][k + 6][t]) : "v21", "memory");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&dO[n][k + 7][t]) : "v22", "memory");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&dO[n][k + 8][t]) : "v23", "memory");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k + 9][t]) : "v24", "memory");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k + 10][t]) : "v25", "memory");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&dO[n][k + 11][t]) : "v26", "memory");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n][k + 12][t]) : "v27", "memory");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][k + 13][t]) : "v28", "memory");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&dO[n][k + 14][t]) : "v29", "memory");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v0, v30, v15" ::: "v0");
                                                asm volatile("vfmacc.vv v1, v30, v16" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v30, v17" ::: "v2");
                                                asm volatile("vfmacc.vv v3, v30, v18" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v30, v19" ::: "v4");
                                                asm volatile("vfmacc.vv v5, v30, v20" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v30, v21" ::: "v6");
                                                asm volatile("vfmacc.vv v7, v30, v22" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v30, v23" ::: "v8");
                                                asm volatile("vfmacc.vv v9, v30, v24" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v30, v25" ::: "v10");
                                                asm volatile("vfmacc.vv v11, v30, v26" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v30, v27" ::: "v12");
                                                asm volatile("vfmacc.vv v13, v30, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v14, v30, v29" ::: "v14");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v15, zero" ::: "v15");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v0, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v1, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v2, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v3, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 3][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v4, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 4][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v5, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 5][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v6, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 6][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v7, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 7][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v8, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 8][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v9, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 9][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v10, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 10][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v11, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 11][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v12, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 12][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v13, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 13][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v14, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 14][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 3; r += 1) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v2", "memory");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v3", "memory");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v4", "memory");
                                                asm volatile("vfmacc.vv v0, v4, v2" ::: "v0");
                                                asm volatile("vfmacc.vv v1, v4, v3" ::: "v1");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v2, zero" ::: "v2");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v3, v0, v2\n\t"
                                                     "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v3, v1, v2\n\t"
                                                     "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 15) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 3; r += 1) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8");
                                    asm volatile("vmv.v.i v9, 0" ::: "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10");
                                    asm volatile("vmv.v.i v11, 0" ::: "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v16", "memory");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v17", "memory");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k + 3][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&dO[n][k + 4][t]) : "v19", "memory");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k + 5][t]) : "v20", "memory");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n][k + 6][t]) : "v21", "memory");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&dO[n][k + 7][t]) : "v22", "memory");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&dO[n][k + 8][t]) : "v23", "memory");
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k + 9][t]) : "v24", "memory");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k + 10][t]) : "v25", "memory");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&dO[n][k + 11][t]) : "v26", "memory");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&dO[n][k + 12][t]) : "v27", "memory");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][k + 13][t]) : "v28", "memory");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&dO[n][k + 14][t]) : "v29", "memory");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v0, v30, v15" ::: "v0");
                                                asm volatile("vfmacc.vv v1, v30, v16" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v30, v17" ::: "v2");
                                                asm volatile("vfmacc.vv v3, v30, v18" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v30, v19" ::: "v4");
                                                asm volatile("vfmacc.vv v5, v30, v20" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v30, v21" ::: "v6");
                                                asm volatile("vfmacc.vv v7, v30, v22" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v30, v23" ::: "v8");
                                                asm volatile("vfmacc.vv v9, v30, v24" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v30, v25" ::: "v10");
                                                asm volatile("vfmacc.vv v11, v30, v26" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v30, v27" ::: "v12");
                                                asm volatile("vfmacc.vv v13, v30, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v14, v30, v29" ::: "v14");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v15, zero" ::: "v15");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v0, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v1, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v2, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v3, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 3][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v4, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 4][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v5, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 5][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v6, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 6][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v7, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 7][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v8, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 8][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v9, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 9][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v10, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 10][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v11, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 11][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v12, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 12][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v13, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 13][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v14, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k + 14][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 3; r += 1) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v2", "memory");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v3", "memory");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v4", "memory");
                                                asm volatile("vfmacc.vv v0, v4, v2" ::: "v0");
                                                asm volatile("vfmacc.vv v1, v4, v3" ::: "v1");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v2, zero" ::: "v2");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v3, v0, v2\n\t"
                                                     "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v3, v1, v2\n\t"
                                                     "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
