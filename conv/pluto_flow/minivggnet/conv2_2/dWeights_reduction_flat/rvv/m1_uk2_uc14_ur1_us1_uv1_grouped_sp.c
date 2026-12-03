/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(2, 14, 1, 1, 1).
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
    asm volatile("vsetvli %0, zero, e32, m1, tu, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));
                if (c_tile == 0) {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 2) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 28; c += 14) {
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
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v28", "memory");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v29", "memory");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v0, v30, v28" ::: "v0");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v14, v30, v29" ::: "v14");
                                                asm volatile("vfmacc.vv v1, v31, v28" ::: "v1");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v15, v31, v29" ::: "v15");
                                                asm volatile("vfmacc.vv v2, v30, v28" ::: "v2");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v30, v29" ::: "v16");
                                                asm volatile("vfmacc.vv v3, v31, v28" ::: "v3");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v17, v31, v29" ::: "v17");
                                                asm volatile("vfmacc.vv v4, v30, v28" ::: "v4");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v18, v30, v29" ::: "v18");
                                                asm volatile("vfmacc.vv v5, v31, v28" ::: "v5");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v19, v31, v29" ::: "v19");
                                                asm volatile("vfmacc.vv v6, v30, v28" ::: "v6");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 7][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v30, v29" ::: "v20");
                                                asm volatile("vfmacc.vv v7, v31, v28" ::: "v7");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 8][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v21, v31, v29" ::: "v21");
                                                asm volatile("vfmacc.vv v8, v30, v28" ::: "v8");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 9][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v22, v30, v29" ::: "v22");
                                                asm volatile("vfmacc.vv v9, v31, v28" ::: "v9");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 10][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v23, v31, v29" ::: "v23");
                                                asm volatile("vfmacc.vv v10, v30, v28" ::: "v10");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 11][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v24, v30, v29" ::: "v24");
                                                asm volatile("vfmacc.vv v11, v31, v28" ::: "v11");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 12][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v25, v31, v29" ::: "v25");
                                                asm volatile("vfmacc.vv v12, v30, v28" ::: "v12");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 13][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v26, v30, v29" ::: "v26");
                                                asm volatile("vfmacc.vv v13, v31, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v27, v31, v29" ::: "v27");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v28, zero" ::: "v28");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v0, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v1, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 11][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 12][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 13][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 11][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 12][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 13][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 28;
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16");
                                    asm volatile("vmv.v.i v17, 0" ::: "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18");
                                    asm volatile("vmv.v.i v19, 0" ::: "v19");
                                    asm volatile("vmv.v.i v20, 0" ::: "v20");
                                    asm volatile("vmv.v.i v21, 0" ::: "v21");
                                    asm volatile("vmv.v.i v22, 0" ::: "v22");
                                    asm volatile("vmv.v.i v23, 0" ::: "v23");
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
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v24", "memory");
                                                asm volatile("vle32.v v25, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v25", "memory");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v0, v26, v24" ::: "v0");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v12, v26, v25" ::: "v12");
                                                asm volatile("vfmacc.vv v1, v27, v24" ::: "v1");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v13, v27, v25" ::: "v13");
                                                asm volatile("vfmacc.vv v2, v26, v24" ::: "v2");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v14, v26, v25" ::: "v14");
                                                asm volatile("vfmacc.vv v3, v27, v24" ::: "v3");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v15, v27, v25" ::: "v15");
                                                asm volatile("vfmacc.vv v4, v26, v24" ::: "v4");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v16, v26, v25" ::: "v16");
                                                asm volatile("vfmacc.vv v5, v27, v24" ::: "v5");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v17, v27, v25" ::: "v17");
                                                asm volatile("vfmacc.vv v6, v26, v24" ::: "v6");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 7][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v18, v26, v25" ::: "v18");
                                                asm volatile("vfmacc.vv v7, v27, v24" ::: "v7");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c + 8][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v19, v27, v25" ::: "v19");
                                                asm volatile("vfmacc.vv v8, v26, v24" ::: "v8");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 9][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v20, v26, v25" ::: "v20");
                                                asm volatile("vfmacc.vv v9, v27, v24" ::: "v9");
                                                asm volatile("vle32.v v26, (%0)"
                                                             :: "r"(&I[n][c + 10][t + 18 * (r) + s]) : "v26", "memory");
                                                asm volatile("vfmacc.vv v21, v27, v25" ::: "v21");
                                                asm volatile("vfmacc.vv v10, v26, v24" ::: "v10");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 11][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v22, v26, v25" ::: "v22");
                                                asm volatile("vfmacc.vv v11, v27, v24" ::: "v11");
                                                asm volatile("vfmacc.vv v23, v27, v25" ::: "v23");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v24, zero" ::: "v24");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v0, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v1, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v2, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v3, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v4, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v5, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v6, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v7, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v8, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v9, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v10, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v11, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 11][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v12, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v13, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v14, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v15, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v16, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v17, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v18, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v19, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v20, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v21, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v22, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v23, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 11][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 2) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 14; c += 14) {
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
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v28", "memory");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v29", "memory");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v0, v30, v28" ::: "v0");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v14, v30, v29" ::: "v14");
                                                asm volatile("vfmacc.vv v1, v31, v28" ::: "v1");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v15, v31, v29" ::: "v15");
                                                asm volatile("vfmacc.vv v2, v30, v28" ::: "v2");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v30, v29" ::: "v16");
                                                asm volatile("vfmacc.vv v3, v31, v28" ::: "v3");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v17, v31, v29" ::: "v17");
                                                asm volatile("vfmacc.vv v4, v30, v28" ::: "v4");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v18, v30, v29" ::: "v18");
                                                asm volatile("vfmacc.vv v5, v31, v28" ::: "v5");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v19, v31, v29" ::: "v19");
                                                asm volatile("vfmacc.vv v6, v30, v28" ::: "v6");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 7][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v30, v29" ::: "v20");
                                                asm volatile("vfmacc.vv v7, v31, v28" ::: "v7");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 8][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v21, v31, v29" ::: "v21");
                                                asm volatile("vfmacc.vv v8, v30, v28" ::: "v8");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 9][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v22, v30, v29" ::: "v22");
                                                asm volatile("vfmacc.vv v9, v31, v28" ::: "v9");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 10][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v23, v31, v29" ::: "v23");
                                                asm volatile("vfmacc.vv v10, v30, v28" ::: "v10");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 11][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v24, v30, v29" ::: "v24");
                                                asm volatile("vfmacc.vv v11, v31, v28" ::: "v11");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 12][t + 18 * (r) + s]) : "v30", "memory");
                                                asm volatile("vfmacc.vv v25, v31, v29" ::: "v25");
                                                asm volatile("vfmacc.vv v12, v30, v28" ::: "v12");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 13][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v26, v30, v29" ::: "v26");
                                                asm volatile("vfmacc.vv v13, v31, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v27, v31, v29" ::: "v27");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v28, zero" ::: "v28");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v0, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v1, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 11][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 12][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 13][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 10][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 11][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 12][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k + 1][c + 13][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 14;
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
                                    asm volatile("vmv.v.i v15, 0" ::: "v15");
                                    asm volatile("vmv.v.i v16, 0" ::: "v16");
                                    asm volatile("vmv.v.i v17, 0" ::: "v17");
                                    asm volatile("vmv.v.i v18, 0" ::: "v18");
                                    asm volatile("vmv.v.i v19, 0" ::: "v19");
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
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v20", "memory");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v21", "memory");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v22", "memory");
                                                asm volatile("vfmacc.vv v0, v22, v20" ::: "v0");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v23", "memory");
                                                asm volatile("vfmacc.vv v10, v22, v21" ::: "v10");
                                                asm volatile("vfmacc.vv v1, v23, v20" ::: "v1");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v22", "memory");
                                                asm volatile("vfmacc.vv v11, v23, v21" ::: "v11");
                                                asm volatile("vfmacc.vv v2, v22, v20" ::: "v2");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v23", "memory");
                                                asm volatile("vfmacc.vv v12, v22, v21" ::: "v12");
                                                asm volatile("vfmacc.vv v3, v23, v20" ::: "v3");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v22", "memory");
                                                asm volatile("vfmacc.vv v13, v23, v21" ::: "v13");
                                                asm volatile("vfmacc.vv v4, v22, v20" ::: "v4");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v23", "memory");
                                                asm volatile("vfmacc.vv v14, v22, v21" ::: "v14");
                                                asm volatile("vfmacc.vv v5, v23, v20" ::: "v5");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v22", "memory");
                                                asm volatile("vfmacc.vv v15, v23, v21" ::: "v15");
                                                asm volatile("vfmacc.vv v6, v22, v20" ::: "v6");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&I[n][c + 7][t + 18 * (r) + s]) : "v23", "memory");
                                                asm volatile("vfmacc.vv v16, v22, v21" ::: "v16");
                                                asm volatile("vfmacc.vv v7, v23, v20" ::: "v7");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 8][t + 18 * (r) + s]) : "v22", "memory");
                                                asm volatile("vfmacc.vv v17, v23, v21" ::: "v17");
                                                asm volatile("vfmacc.vv v8, v22, v20" ::: "v8");
                                                asm volatile("vle32.v v23, (%0)"
                                                             :: "r"(&I[n][c + 9][t + 18 * (r) + s]) : "v23", "memory");
                                                asm volatile("vfmacc.vv v18, v22, v21" ::: "v18");
                                                asm volatile("vfmacc.vv v9, v23, v20" ::: "v9");
                                                asm volatile("vfmacc.vv v19, v23, v21" ::: "v19");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v20, zero" ::: "v20");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v0, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v1, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v2, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v3, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v4, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v5, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v6, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v7, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v8, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v9, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 9][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v10, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v11, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v12, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v13, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v14, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v15, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v16, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v17, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 7][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v18, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 8][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v19, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k + 1][c + 9][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
