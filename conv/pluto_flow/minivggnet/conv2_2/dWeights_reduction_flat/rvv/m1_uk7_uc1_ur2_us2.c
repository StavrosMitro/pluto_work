/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(7, 1, 2, 2), peak vector registers=30.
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
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));
                if (c_tile == 0) {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 28; k += 7) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16");
                                    asm volatile("vmv.v.i v17, 0" ::: "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18");
                                    asm volatile("vmv.v.i v19, 0" ::: "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20");
                                    asm volatile("vmv.v.i v21, 0" ::: "v21");
                                    asm volatile("vmv.v.i v22, 0" ::: "v22");
                                    asm volatile("vmv.v.i v23, 0" ::: "v23");
                                    asm volatile("vmv.v.i v24, 0" ::: "v24");
                                    asm volatile("vmv.v.i v25, 0" ::: "v25");
                                    asm volatile("vmv.v.i v26, 0" ::: "v26");
                                    asm volatile("vmv.v.i v27, 0" ::: "v27");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v0, v28, v29" ::: "v0");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v1, v28, v29" ::: "v1");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v2, v28, v29" ::: "v2");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v3, v28, v29" ::: "v3");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v4, v28, v29" ::: "v4");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v5, v28, v29" ::: "v5");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v6, v28, v29" ::: "v6");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v7, v28, v29" ::: "v7");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v8, v28, v29" ::: "v8");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v9, v28, v29" ::: "v9");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v10, v28, v29" ::: "v10");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v11, v28, v29" ::: "v11");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v12, v28, v29" ::: "v12");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v13, v28, v29" ::: "v13");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v14, v28, v29" ::: "v14");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v15, v28, v29" ::: "v15");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v16, v28, v29" ::: "v16");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v17, v28, v29" ::: "v17");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v18, v28, v29" ::: "v18");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v19, v28, v29" ::: "v19");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v20, v28, v29" ::: "v20");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v21, v28, v29" ::: "v21");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v22, v28, v29" ::: "v22");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v23, v28, v29" ::: "v23");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v24, v28, v29" ::: "v24");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v25, v28, v29" ::: "v25");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v26, v28, v29" ::: "v26");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v27, v28, v29" ::: "v27");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v28, zero" ::: "v28");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v0, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v1, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v14, v15" ::: "v0");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v1, v14, v15" ::: "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v14, v15" ::: "v2");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v3, v14, v15" ::: "v3");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v14, v15" ::: "v4");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v5, v14, v15" ::: "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v14, v15" ::: "v6");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v7, v14, v15" ::: "v7");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v14, v15" ::: "v8");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v9, v14, v15" ::: "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v14, v15" ::: "v10");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v11, v14, v15" ::: "v11");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v12, v14, v15" ::: "v12");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v13, v14, v15" ::: "v13");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v14, v15" ::: "v0");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v1, v14, v15" ::: "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v14, v15" ::: "v2");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v3, v14, v15" ::: "v3");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v14, v15" ::: "v4");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v5, v14, v15" ::: "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v14, v15" ::: "v6");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v7, v14, v15" ::: "v7");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v14, v15" ::: "v8");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v9, v14, v15" ::: "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v14, v15" ::: "v10");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v11, v14, v15" ::: "v11");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v12, v14, v15" ::: "v12");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v13, v14, v15" ::: "v13");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v0, v7, v8" ::: "v0");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v1, v7, v8" ::: "v1");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v2, v7, v8" ::: "v2");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v3, v7, v8" ::: "v3");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v4, v7, v8" ::: "v4");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v5, v7, v8" ::: "v5");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v6, v7, v8" ::: "v6");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v7, zero" ::: "v7");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v1, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v3, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v5, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v6, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 28;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v0, v16, v17" ::: "v0");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v1, v16, v17" ::: "v1");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v2, v16, v17" ::: "v2");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v3, v16, v17" ::: "v3");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v4, v16, v17" ::: "v4");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v5, v16, v17" ::: "v5");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v6, v16, v17" ::: "v6");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v7, v16, v17" ::: "v7");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v8, v16, v17" ::: "v8");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v9, v16, v17" ::: "v9");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v10, v16, v17" ::: "v10");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v11, v16, v17" ::: "v11");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v12, v16, v17" ::: "v12");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v13, v16, v17" ::: "v13");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v14, v16, v17" ::: "v14");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v15, v16, v17" ::: "v15");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v0, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v1, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v2, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v3, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v4, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v0, v4, v5" ::: "v0");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v1, v4, v5" ::: "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v5" ::: "v2");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v3, v4, v5" ::: "v3");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v0, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v1, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 28; k += 7) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16");
                                    asm volatile("vmv.v.i v17, 0" ::: "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18");
                                    asm volatile("vmv.v.i v19, 0" ::: "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20");
                                    asm volatile("vmv.v.i v21, 0" ::: "v21");
                                    asm volatile("vmv.v.i v22, 0" ::: "v22");
                                    asm volatile("vmv.v.i v23, 0" ::: "v23");
                                    asm volatile("vmv.v.i v24, 0" ::: "v24");
                                    asm volatile("vmv.v.i v25, 0" ::: "v25");
                                    asm volatile("vmv.v.i v26, 0" ::: "v26");
                                    asm volatile("vmv.v.i v27, 0" ::: "v27");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v0, v28, v29" ::: "v0");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v1, v28, v29" ::: "v1");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v2, v28, v29" ::: "v2");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v3, v28, v29" ::: "v3");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v4, v28, v29" ::: "v4");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v5, v28, v29" ::: "v5");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v6, v28, v29" ::: "v6");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v7, v28, v29" ::: "v7");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v8, v28, v29" ::: "v8");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v9, v28, v29" ::: "v9");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v10, v28, v29" ::: "v10");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v11, v28, v29" ::: "v11");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v12, v28, v29" ::: "v12");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v13, v28, v29" ::: "v13");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v14, v28, v29" ::: "v14");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v15, v28, v29" ::: "v15");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v16, v28, v29" ::: "v16");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v17, v28, v29" ::: "v17");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v18, v28, v29" ::: "v18");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v19, v28, v29" ::: "v19");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v20, v28, v29" ::: "v20");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v21, v28, v29" ::: "v21");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v22, v28, v29" ::: "v22");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v23, v28, v29" ::: "v23");
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v28", "memory");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v24, v28, v29" ::: "v24");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v25, v28, v29" ::: "v25");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v26, v28, v29" ::: "v26");
                                            asm volatile("vle32.v v29, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v29", "memory");
                                            asm volatile("vfmacc.vv v27, v28, v29" ::: "v27");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v28, zero" ::: "v28");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v0, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v1, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 3][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 4][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 5][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        dW[k + 6][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v14, v15" ::: "v0");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v1, v14, v15" ::: "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v14, v15" ::: "v2");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v3, v14, v15" ::: "v3");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v14, v15" ::: "v4");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v5, v14, v15" ::: "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v14, v15" ::: "v6");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v7, v14, v15" ::: "v7");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v14, v15" ::: "v8");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v9, v14, v15" ::: "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v14, v15" ::: "v10");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v11, v14, v15" ::: "v11");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v12, v14, v15" ::: "v12");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v13, v14, v15" ::: "v13");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v0, v14, v15" ::: "v0");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v1, v14, v15" ::: "v1");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v2, v14, v15" ::: "v2");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v3, v14, v15" ::: "v3");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v4, v14, v15" ::: "v4");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v5, v14, v15" ::: "v5");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v6, v14, v15" ::: "v6");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v7, v14, v15" ::: "v7");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v8, v14, v15" ::: "v8");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v9, v14, v15" ::: "v9");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v10, v14, v15" ::: "v10");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v11, v14, v15" ::: "v11");
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v14", "memory");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v12, v14, v15" ::: "v12");
                                            asm volatile("vle32.v v15, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v15", "memory");
                                            asm volatile("vfmacc.vv v13, v14, v15" ::: "v13");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 4][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 5][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        dW[k + 6][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v0, v7, v8" ::: "v0");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v1, v7, v8" ::: "v1");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v2, v7, v8" ::: "v2");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v3, v7, v8" ::: "v3");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 4][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v4, v7, v8" ::: "v4");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 5][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v5, v7, v8" ::: "v5");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&dO[n][k + 6][t]) : "v7", "memory");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                            asm volatile("vfmacc.vv v6, v7, v8" ::: "v6");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v7, zero" ::: "v7");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v1, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v3, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 4][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v5, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 5][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v6, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        dW[k + 6][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 28;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v0, v16, v17" ::: "v0");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v1, v16, v17" ::: "v1");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v2, v16, v17" ::: "v2");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v3, v16, v17" ::: "v3");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v4, v16, v17" ::: "v4");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v5, v16, v17" ::: "v5");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v6, v16, v17" ::: "v6");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v7, v16, v17" ::: "v7");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v8, v16, v17" ::: "v8");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v9, v16, v17" ::: "v9");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v10, v16, v17" ::: "v10");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v11, v16, v17" ::: "v11");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v12, v16, v17" ::: "v12");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v13, v16, v17" ::: "v13");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v14, v16, v17" ::: "v14");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v15, v16, v17" ::: "v15");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v0, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v1, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v2, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v3, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v4, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 1][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 2][c][r + 1][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        dW[k + 3][c][r + 1][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r + 1][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r + 1][s] += partial;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    asm volatile("vmv.v.i v4, 0" ::: "v4");
                                    asm volatile("vmv.v.i v5, 0" ::: "v5");
                                    asm volatile("vmv.v.i v6, 0" ::: "v6");
                                    asm volatile("vmv.v.i v7, 0" ::: "v7");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 1][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 2][c][r][s + 1] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        dW[k + 3][c][r][s + 1] += partial;
                                    }
                                }
                                {
                                    const int s = 2;
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.v.i v0, 0" ::: "v0");
                                    asm volatile("vmv.v.i v1, 0" ::: "v1");
                                    asm volatile("vmv.v.i v2, 0" ::: "v2");
                                    asm volatile("vmv.v.i v3, 0" ::: "v3");
                                    for (int n = n_lo; n <= n_hi; ++n) {
                                        const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                        const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                        size_t avl = (size_t)(t_hi - t_lo + 1);
                                        int t = t_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v0, v4, v5" ::: "v0");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v1, v4, v5" ::: "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 2][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v5" ::: "v2");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 3][t]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][t + 18 * (r) + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v3, v4, v5" ::: "v3");
                                            t += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                    asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v0, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v1, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 1][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 2][c][r][s] += partial;
                                    }
                                    {
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        dW[k + 3][c][r][s] += partial;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
