/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(3, 2, 2, 2, 1).
 * Peak physical vector registers=29.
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
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 2) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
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
                                                             :: "r"(&dO[n][k + 2][t]) : "v26", "memory");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v0, v27, v24" ::: "v0");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v28", "memory");
                                                asm volatile("vfmacc.vv v8, v27, v25" ::: "v8");
                                                asm volatile("vfmacc.vv v16, v27, v26" ::: "v16");
                                                asm volatile("vfslide1down.vf v27, v27, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v27");
                                                asm volatile("vfmacc.vv v1, v27, v24" ::: "v1");
                                                asm volatile("vfmacc.vv v9, v27, v25" ::: "v9");
                                                asm volatile("vfmacc.vv v17, v27, v26" ::: "v17");
                                                asm volatile("vfmacc.vv v2, v28, v24" ::: "v2");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v10, v28, v25" ::: "v10");
                                                asm volatile("vfmacc.vv v18, v28, v26" ::: "v18");
                                                asm volatile("vfslide1down.vf v28, v28, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v28");
                                                asm volatile("vfmacc.vv v3, v28, v24" ::: "v3");
                                                asm volatile("vfmacc.vv v11, v28, v25" ::: "v11");
                                                asm volatile("vfmacc.vv v19, v28, v26" ::: "v19");
                                                asm volatile("vfmacc.vv v4, v27, v24" ::: "v4");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v28", "memory");
                                                asm volatile("vfmacc.vv v12, v27, v25" ::: "v12");
                                                asm volatile("vfmacc.vv v20, v27, v26" ::: "v20");
                                                asm volatile("vfslide1down.vf v27, v27, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v27");
                                                asm volatile("vfmacc.vv v5, v27, v24" ::: "v5");
                                                asm volatile("vfmacc.vv v13, v27, v25" ::: "v13");
                                                asm volatile("vfmacc.vv v21, v27, v26" ::: "v21");
                                                asm volatile("vfmacc.vv v6, v28, v24" ::: "v6");
                                                asm volatile("vfmacc.vv v14, v28, v25" ::: "v14");
                                                asm volatile("vfmacc.vv v22, v28, v26" ::: "v22");
                                                asm volatile("vfslide1down.vf v28, v28, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v28");
                                                asm volatile("vfmacc.vv v7, v28, v24" ::: "v7");
                                                asm volatile("vfmacc.vv v15, v28, v25" ::: "v15");
                                                asm volatile("vfmacc.vv v23, v28, v26" ::: "v23");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v2, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v3, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v4, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v5, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v6, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v7, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v8, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v9, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v10, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v11, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v12, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v13, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v14, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v15, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v16, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v17, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v18, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v19, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v20, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v21, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v22, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v23, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "memory");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v13", "memory");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v12" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v13" ::: "v4");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vfmacc.vv v1, v16, v12" ::: "v1");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v13" ::: "v5");
                                                asm volatile("vfmacc.vv v9, v16, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v15, v12" ::: "v2");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v6, v15, v13" ::: "v6");
                                                asm volatile("vfmacc.vv v10, v15, v14" ::: "v10");
                                                asm volatile("vfmacc.vv v3, v16, v12" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v16, v13" ::: "v7");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "memory");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v13", "memory");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v12" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v13" ::: "v4");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v1, v15, v12" ::: "v1");
                                                asm volatile("vfmacc.vv v5, v15, v13" ::: "v5");
                                                asm volatile("vfmacc.vv v9, v15, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v16, v12" ::: "v2");
                                                asm volatile("vfmacc.vv v6, v16, v13" ::: "v6");
                                                asm volatile("vfmacc.vv v10, v16, v14" ::: "v10");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v3, v16, v12" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v16, v13" ::: "v7");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v6", "memory");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v7", "memory");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v0, v9, v6" ::: "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v2, v9, v7" ::: "v2");
                                                asm volatile("vfmacc.vv v4, v9, v8" ::: "v4");
                                                asm volatile("vfmacc.vv v1, v10, v6" ::: "v1");
                                                asm volatile("vfmacc.vv v3, v10, v7" ::: "v3");
                                                asm volatile("vfmacc.vv v5, v10, v8" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v6, zero" ::: "v6");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v0, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v1, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v2, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 2) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v16", "memory");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v17", "memory");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vv v0, v18, v16" ::: "v0");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v8, v18, v17" ::: "v8");
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vv v1, v18, v16" ::: "v1");
                                                asm volatile("vfmacc.vv v9, v18, v17" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v19, v16" ::: "v2");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vv v10, v19, v17" ::: "v10");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v3, v19, v16" ::: "v3");
                                                asm volatile("vfmacc.vv v11, v19, v17" ::: "v11");
                                                asm volatile("vfmacc.vv v4, v18, v16" ::: "v4");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v12, v18, v17" ::: "v12");
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vv v5, v18, v16" ::: "v5");
                                                asm volatile("vfmacc.vv v13, v18, v17" ::: "v13");
                                                asm volatile("vfmacc.vv v6, v19, v16" ::: "v6");
                                                asm volatile("vfmacc.vv v14, v19, v17" ::: "v14");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v7, v19, v16" ::: "v7");
                                                asm volatile("vfmacc.vv v15, v19, v17" ::: "v15");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v0, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v1, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v2, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v3, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v4, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v9", "memory");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v0, v10, v8" ::: "v0");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v10, v9" ::: "v4");
                                                asm volatile("vfmacc.vv v1, v11, v8" ::: "v1");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v5, v11, v9" ::: "v5");
                                                asm volatile("vfmacc.vv v2, v10, v8" ::: "v2");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v6, v10, v9" ::: "v6");
                                                asm volatile("vfmacc.vv v3, v11, v8" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v11, v9" ::: "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v9", "memory");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v0, v10, v8" ::: "v0");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v10, v9" ::: "v4");
                                                asm volatile("vfslide1down.vf v10, v10, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v10");
                                                asm volatile("vfmacc.vv v1, v10, v8" ::: "v1");
                                                asm volatile("vfmacc.vv v5, v10, v9" ::: "v5");
                                                asm volatile("vfmacc.vv v2, v11, v8" ::: "v2");
                                                asm volatile("vfmacc.vv v6, v11, v9" ::: "v6");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v3, v11, v8" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v11, v9" ::: "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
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
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v4", "memory");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v0, v6, v4" ::: "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v2, v6, v5" ::: "v2");
                                                asm volatile("vfmacc.vv v1, v7, v4" ::: "v1");
                                                asm volatile("vfmacc.vv v3, v7, v5" ::: "v3");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v0, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v1, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 2) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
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
                                                             :: "r"(&dO[n][k + 2][t]) : "v26", "memory");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v0, v27, v24" ::: "v0");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v28", "memory");
                                                asm volatile("vfmacc.vv v8, v27, v25" ::: "v8");
                                                asm volatile("vfmacc.vv v16, v27, v26" ::: "v16");
                                                asm volatile("vfslide1down.vf v27, v27, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v27");
                                                asm volatile("vfmacc.vv v1, v27, v24" ::: "v1");
                                                asm volatile("vfmacc.vv v9, v27, v25" ::: "v9");
                                                asm volatile("vfmacc.vv v17, v27, v26" ::: "v17");
                                                asm volatile("vfmacc.vv v2, v28, v24" ::: "v2");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vv v10, v28, v25" ::: "v10");
                                                asm volatile("vfmacc.vv v18, v28, v26" ::: "v18");
                                                asm volatile("vfslide1down.vf v28, v28, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v28");
                                                asm volatile("vfmacc.vv v3, v28, v24" ::: "v3");
                                                asm volatile("vfmacc.vv v11, v28, v25" ::: "v11");
                                                asm volatile("vfmacc.vv v19, v28, v26" ::: "v19");
                                                asm volatile("vfmacc.vv v4, v27, v24" ::: "v4");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v28", "memory");
                                                asm volatile("vfmacc.vv v12, v27, v25" ::: "v12");
                                                asm volatile("vfmacc.vv v20, v27, v26" ::: "v20");
                                                asm volatile("vfslide1down.vf v27, v27, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v27");
                                                asm volatile("vfmacc.vv v5, v27, v24" ::: "v5");
                                                asm volatile("vfmacc.vv v13, v27, v25" ::: "v13");
                                                asm volatile("vfmacc.vv v21, v27, v26" ::: "v21");
                                                asm volatile("vfmacc.vv v6, v28, v24" ::: "v6");
                                                asm volatile("vfmacc.vv v14, v28, v25" ::: "v14");
                                                asm volatile("vfmacc.vv v22, v28, v26" ::: "v22");
                                                asm volatile("vfslide1down.vf v28, v28, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v28");
                                                asm volatile("vfmacc.vv v7, v28, v24" ::: "v7");
                                                asm volatile("vfmacc.vv v15, v28, v25" ::: "v15");
                                                asm volatile("vfmacc.vv v23, v28, v26" ::: "v23");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v2, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v3, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v4, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v5, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v6, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v7, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v8, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v9, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v10, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v11, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v12, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v13, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v14, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v15, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v16, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v17, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v18, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v19, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v20, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v21, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v22, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v25, v23, v24\n\t"
                                                     "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "memory");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v13", "memory");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v12" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v13" ::: "v4");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vfmacc.vv v1, v16, v12" ::: "v1");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v13" ::: "v5");
                                                asm volatile("vfmacc.vv v9, v16, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v15, v12" ::: "v2");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v6, v15, v13" ::: "v6");
                                                asm volatile("vfmacc.vv v10, v15, v14" ::: "v10");
                                                asm volatile("vfmacc.vv v3, v16, v12" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v16, v13" ::: "v7");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v12", "memory");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v13", "memory");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v12" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v13" ::: "v4");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v1, v15, v12" ::: "v1");
                                                asm volatile("vfmacc.vv v5, v15, v13" ::: "v5");
                                                asm volatile("vfmacc.vv v9, v15, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v16, v12" ::: "v2");
                                                asm volatile("vfmacc.vv v6, v16, v13" ::: "v6");
                                                asm volatile("vfmacc.vv v10, v16, v14" ::: "v10");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v3, v16, v12" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v16, v13" ::: "v7");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v12, zero" ::: "v12");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v6", "memory");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v7", "memory");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k + 2][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v0, v9, v6" ::: "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v2, v9, v7" ::: "v2");
                                                asm volatile("vfmacc.vv v4, v9, v8" ::: "v4");
                                                asm volatile("vfmacc.vv v1, v10, v6" ::: "v1");
                                                asm volatile("vfmacc.vv v3, v10, v7" ::: "v3");
                                                asm volatile("vfmacc.vv v5, v10, v8" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v6, zero" ::: "v6");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v0, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v1, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v2, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 2][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k + 2][c + 1][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int k = 32 * k_tile + 30;
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 2) {
                            for (int r = 0; r < 2; r += 2) {
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v16", "memory");
                                                asm volatile("vle32.v v17, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v17", "memory");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vv v0, v18, v16" ::: "v0");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v8, v18, v17" ::: "v8");
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vv v1, v18, v16" ::: "v1");
                                                asm volatile("vfmacc.vv v9, v18, v17" ::: "v9");
                                                asm volatile("vfmacc.vv v2, v19, v16" ::: "v2");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vv v10, v19, v17" ::: "v10");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v3, v19, v16" ::: "v3");
                                                asm volatile("vfmacc.vv v11, v19, v17" ::: "v11");
                                                asm volatile("vfmacc.vv v4, v18, v16" ::: "v4");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v12, v18, v17" ::: "v12");
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vv v5, v18, v16" ::: "v5");
                                                asm volatile("vfmacc.vv v13, v18, v17" ::: "v13");
                                                asm volatile("vfmacc.vv v6, v19, v16" ::: "v6");
                                                asm volatile("vfmacc.vv v14, v19, v17" ::: "v14");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v7, v19, v16" ::: "v7");
                                                asm volatile("vfmacc.vv v15, v19, v17" ::: "v15");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v16, zero" ::: "v16");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v0, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v1, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v2, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v3, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v4, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                     "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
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
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v9", "memory");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v0, v10, v8" ::: "v0");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v10, v9" ::: "v4");
                                                asm volatile("vfmacc.vv v1, v11, v8" ::: "v1");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v5, v11, v9" ::: "v5");
                                                asm volatile("vfmacc.vv v2, v10, v8" ::: "v2");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v6, v10, v9" ::: "v6");
                                                asm volatile("vfmacc.vv v3, v11, v8" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v11, v9" ::: "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r + 1][s] += sum;
                                    }
                                }
                            }
                            {
                                const int r = 2;
                                for (int s = 0; s < 2; s += 2) {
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
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v8", "memory");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v9", "memory");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v10", "memory");
                                                asm volatile("vfmacc.vv v0, v10, v8" ::: "v0");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v10, v9" ::: "v4");
                                                asm volatile("vfslide1down.vf v10, v10, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v10");
                                                asm volatile("vfmacc.vv v1, v10, v8" ::: "v1");
                                                asm volatile("vfmacc.vv v5, v10, v9" ::: "v5");
                                                asm volatile("vfmacc.vv v2, v11, v8" ::: "v2");
                                                asm volatile("vfmacc.vv v6, v11, v9" ::: "v6");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v3, v11, v8" ::: "v3");
                                                asm volatile("vfmacc.vv v7, v11, v9" ::: "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v8, zero" ::: "v8");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v0, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v1, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v2, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                     "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s + 1] += sum;
                                    }
                                }
                                {
                                    const int s = 2;
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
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
                                            {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v4", "memory");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k + 1][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v0, v6, v4" ::: "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v2, v6, v5" ::: "v2");
                                                asm volatile("vfmacc.vv v1, v7, v4" ::: "v1");
                                                asm volatile("vfmacc.vv v3, v7, v5" ::: "v3");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v4, zero" ::: "v4");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v0, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v1, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k + 1][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                     "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                        sum = partial;
                                        dW[k + 1][c + 1][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
