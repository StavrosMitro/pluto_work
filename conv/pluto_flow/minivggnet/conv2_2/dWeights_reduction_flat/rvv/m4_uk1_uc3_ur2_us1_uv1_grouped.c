/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped, LMUL=4, factors=(1, 3, 2, 1, 1).
 * Peak physical vector registers=32.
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
    asm volatile("vsetvli %0, zero, e32, m4, tu, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));
                if (c_tile == 0) {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 39; c += 3) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13", "v14", "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20", "v21", "v22", "v23");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v24", "v25", "v26", "v27", "memory");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v0, v28, v24" ::: "v0", "v1", "v2", "v3");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v4, v28, v24" ::: "v4", "v5", "v6", "v7");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v8, v28, v24" ::: "v8", "v9", "v10", "v11");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v12, v28, v24" ::: "v12", "v13", "v14", "v15");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v28, v24" ::: "v16", "v17", "v18", "v19");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v28, v24" ::: "v20", "v21", "v22", "v23");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v24, zero" ::: "v24");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v0, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v4, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v8, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v12, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v16, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v20, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "v13", "v14", "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v0, v16, v12" ::: "v0", "v1", "v2", "v3");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v4, v16, v12" ::: "v4", "v5", "v6", "v7");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v8, v16, v12" ::: "v8", "v9", "v10", "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v0, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v4, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v8, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 39;
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v8", "v9", "v10", "v11", "memory");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v12", "v13", "v14", "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v12, v8" ::: "v0", "v1", "v2", "v3");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v12", "v13", "v14", "v15", "memory");
                                                asm volatile("vfmacc.vv v4, v12, v8" ::: "v4", "v5", "v6", "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v12, v0, v8\n\t"
                                                     "vfmv.f.s %0, v12" : "=f"(partial) :: "v12");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v12, v4, v8\n\t"
                                                     "vfmv.f.s %0, v12" : "=f"(partial) :: "v12");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v4", "v5", "v6", "v7", "memory");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "v10", "v11", "memory");
                                                asm volatile("vfmacc.vv v0, v8, v4" ::: "v0", "v1", "v2", "v3");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v4\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 3) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13", "v14", "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16", "v17", "v18", "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20", "v21", "v22", "v23");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v24", "v25", "v26", "v27", "memory");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v0, v28, v24" ::: "v0", "v1", "v2", "v3");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v4, v28, v24" ::: "v4", "v5", "v6", "v7");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v8, v28, v24" ::: "v8", "v9", "v10", "v11");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v12, v28, v24" ::: "v12", "v13", "v14", "v15");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v28, v24" ::: "v16", "v17", "v18", "v19");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v28", "v29", "v30", "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v28, v24" ::: "v20", "v21", "v22", "v23");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v24, zero" ::: "v24");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v0, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v4, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v8, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v12, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v16, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v28, v20, v24\n\t"
                                                     "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 3; s += 1) {
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1", "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9", "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "v13", "v14", "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v0, v16, v12" ::: "v0", "v1", "v2", "v3");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v4, v16, v12" ::: "v4", "v5", "v6", "v7");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vv v8, v16, v12" ::: "v8", "v9", "v10", "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m4, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v0, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v4, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v8, v12\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
