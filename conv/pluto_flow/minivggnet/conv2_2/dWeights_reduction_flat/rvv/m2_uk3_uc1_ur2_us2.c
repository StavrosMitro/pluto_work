/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=2, factors=(3, 1, 2, 2), peak vector registers=28.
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
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));
                if (c_tile == 0) {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
                                    asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v0, v24, v26" ::: "v0", "v1");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v2, v24, v26" ::: "v2", "v3");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v4, v24, v26" ::: "v4", "v5");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v6, v24, v26" ::: "v6", "v7");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v8, v24, v26" ::: "v8", "v9");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v10, v24, v26" ::: "v10", "v11");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v12, v24, v26" ::: "v12", "v13");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v14, v24, v26" ::: "v14", "v15");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v16, v24, v26" ::: "v16", "v17");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v18, v24, v26" ::: "v18", "v19");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v20, v24, v26" ::: "v20", "v21");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v22, v24, v26" ::: "v22", "v23");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v24, zero" ::: "v24");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v0, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v2, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v4, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v6, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v8, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v10, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v12, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v14, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v16, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v18, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v20, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v22, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v14" ::: "v0", "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v14" ::: "v2", "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v14" ::: "v4", "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v14" ::: "v6", "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v14" ::: "v8", "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v14" ::: "v10", "v11");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v0, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v2, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v4, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v6, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v8, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v10, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v14" ::: "v0", "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v14" ::: "v2", "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v14" ::: "v4", "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v14" ::: "v6", "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v14" ::: "v8", "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v14" ::: "v10", "v11");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v0, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v2, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v4, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v6, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v8, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v10, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v6, v8" ::: "v0", "v1");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v6, v8" ::: "v2", "v3");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v6, v8" ::: "v4", "v5");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v6, zero" ::: "v6");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v16", "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v0, v16, v18" ::: "v0", "v1");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v2, v16, v18" ::: "v2", "v3");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v4, v16, v18" ::: "v4", "v5");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v6, v16, v18" ::: "v6", "v7");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v16", "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v8, v16, v18" ::: "v8", "v9");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v10, v16, v18" ::: "v10", "v11");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v12, v16, v18" ::: "v12", "v13");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v14, v16, v18" ::: "v14", "v15");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v0, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v2, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v4, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v6, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v8, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v10, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v12, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v14, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v10" ::: "v0", "v1");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v10" ::: "v2", "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v10" ::: "v4", "v5");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v10" ::: "v6", "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v0, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v2, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v4, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v6, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v10" ::: "v0", "v1");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v10" ::: "v2", "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v10" ::: "v4", "v5");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v10" ::: "v6", "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v0, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v2, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v4, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v6, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v4", "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "v7", "memory");
                                            asm volatile("vfmacc.vv v0, v4, v6" ::: "v0", "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v4", "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "v7", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v6" ::: "v2", "v3");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v0, v4\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v2, v4\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16", "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18", "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20", "v21");
                                    asm volatile("vmv.v.i v22, 0" ::: "v22", "v23");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v0, v24, v26" ::: "v0", "v1");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v2, v24, v26" ::: "v2", "v3");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v4, v24, v26" ::: "v4", "v5");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v6, v24, v26" ::: "v6", "v7");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v8, v24, v26" ::: "v8", "v9");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v10, v24, v26" ::: "v10", "v11");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v12, v24, v26" ::: "v12", "v13");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v14, v24, v26" ::: "v14", "v15");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v24", "v25", "memory");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v16, v24, v26" ::: "v16", "v17");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v18, v24, v26" ::: "v18", "v19");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v20, v24, v26" ::: "v20", "v21");
                                            asm volatile("vle32.v v26, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v26", "v27", "memory");
                                            asm volatile("vfmacc.vv v22, v24, v26" ::: "v22", "v23");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v24, zero" ::: "v24");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v0, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v2, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v4, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v6, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v8, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v10, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v12, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v14, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v16, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v18, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v20, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v26, v22, v24\n\t"
                                                     "vfmv.f.s %0, v26" : "=f"(partial) :: "v26");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v14" ::: "v0", "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v14" ::: "v2", "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v14" ::: "v4", "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v14" ::: "v6", "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v14" ::: "v8", "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v14" ::: "v10", "v11");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v0, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v2, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v4, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v6, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v8, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v10, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v14" ::: "v0", "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v14" ::: "v2", "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v14" ::: "v4", "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v14" ::: "v6", "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v12", "v13", "memory");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v14" ::: "v8", "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v14" ::: "v10", "v11");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v0, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v2, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v4, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v6, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v8, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v14, v10, v12\n\t"
                                                     "vfmv.f.s %0, v14" : "=f"(partial) :: "v14");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v6, v8" ::: "v0", "v1");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v6, v8" ::: "v2", "v3");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v6", "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v6, v8" ::: "v4", "v5");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v6, zero" ::: "v6");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v6\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    asm volatile("vmv.v.i v8, 0" ::: "v8", "v9");
                                    asm volatile("vmv.v.i v10, 0" ::: "v10", "v11");
                                    asm volatile("vmv.v.i v12, 0" ::: "v12", "v13");
                                    asm volatile("vmv.v.i v14, 0" ::: "v14", "v15");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v16", "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v0, v16, v18" ::: "v0", "v1");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v2, v16, v18" ::: "v2", "v3");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v4, v16, v18" ::: "v4", "v5");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v6, v16, v18" ::: "v6", "v7");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v16", "v17", "memory");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v8, v16, v18" ::: "v8", "v9");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v10, v16, v18" ::: "v10", "v11");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v12, v16, v18" ::: "v12", "v13");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v18", "v19", "memory");
                                            asm volatile("vfmacc.vv v14, v16, v18" ::: "v14", "v15");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v0, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v2, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v4, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v6, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v8, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v10, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v12, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v18, v14, v16\n\t"
                                                     "vfmv.f.s %0, v18" : "=f"(partial) :: "v18");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v10" ::: "v0", "v1");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v10" ::: "v2", "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v10" ::: "v4", "v5");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v10" ::: "v6", "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v0, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v2, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v4, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v6, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4", "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6", "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v10" ::: "v0", "v1");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v10" ::: "v2", "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "v9", "memory");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v10" ::: "v4", "v5");
                                            asm volatile("vle32.v v10, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v10", "v11", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v10" ::: "v6", "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v0, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v2, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v4, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v10, v6, v8\n\t"
                                                     "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0", "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m2, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v4", "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "v7", "memory");
                                            asm volatile("vfmacc.vv v0, v4, v6" ::: "v0", "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v4", "v5", "memory");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "v7", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v6" ::: "v2", "v3");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v0, v4\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v2, v4\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
