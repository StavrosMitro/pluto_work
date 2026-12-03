/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(1, 7, 2, 2, 1).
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
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 35; c += 7) {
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfmacc.vv v0, v29, v28" ::: "v0");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v1, v29, v28" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v30, v28" ::: "v2");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v3, v30, v28" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v29, v28" ::: "v4");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v5, v29, v28" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v30, v28" ::: "v6");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v7, v30, v28" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v29, v28" ::: "v8");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v9, v29, v28" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v30, v28" ::: "v10");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v11, v30, v28" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v29, v28" ::: "v12");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v13, v29, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v14, v30, v28" ::: "v14");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v15, v30, v28" ::: "v15");
                                                asm volatile("vfmacc.vv v16, v29, v28" ::: "v16");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v17, v29, v28" ::: "v17");
                                                asm volatile("vfmacc.vv v18, v30, v28" ::: "v18");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v19, v30, v28" ::: "v19");
                                                asm volatile("vfmacc.vv v20, v29, v28" ::: "v20");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v21, v29, v28" ::: "v21");
                                                asm volatile("vfmacc.vv v22, v30, v28" ::: "v22");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v23, v30, v28" ::: "v23");
                                                asm volatile("vfmacc.vv v24, v29, v28" ::: "v24");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v25, v29, v28" ::: "v25");
                                                asm volatile("vfmacc.vv v26, v30, v28" ::: "v26");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v27, v30, v28" ::: "v27");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s + 1] += sum;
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
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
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
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v1, v16, v14" ::: "v1");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v2, v15, v14" ::: "v2");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v14" ::: "v5");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v6, v15, v14" ::: "v6");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v9, v16, v14" ::: "v9");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v10, v15, v14" ::: "v10");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v13, v16, v14" ::: "v13");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s] += sum;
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
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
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
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v1, v15, v14" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v16, v14" ::: "v2");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v5, v15, v14" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v16, v14" ::: "v6");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v9, v15, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v16, v14" ::: "v10");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v13, v15, v14" ::: "v13");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s + 1] += sum;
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
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v7", "memory");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v0, v8, v7" ::: "v0");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v1, v9, v7" ::: "v1");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v2, v8, v7" ::: "v2");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v3, v9, v7" ::: "v3");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v4, v8, v7" ::: "v4");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v5, v9, v7" ::: "v5");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v6, v8, v7" ::: "v6");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v7, zero" ::: "v7");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v1, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v3, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v5, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v6, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 35;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v21", "memory");
                                                asm volatile("vfmacc.vv v0, v21, v20" ::: "v0");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v22", "memory");
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vv v1, v21, v20" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v22, v20" ::: "v2");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v21", "memory");
                                                asm volatile("vfslide1down.vf v22, v22, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v22");
                                                asm volatile("vfmacc.vv v3, v22, v20" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v21, v20" ::: "v4");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v22", "memory");
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vv v5, v21, v20" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v22, v20" ::: "v6");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v21", "memory");
                                                asm volatile("vfslide1down.vf v22, v22, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v22");
                                                asm volatile("vfmacc.vv v7, v22, v20" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v21, v20" ::: "v8");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v22", "memory");
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vv v9, v21, v20" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v22, v20" ::: "v10");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v21", "memory");
                                                asm volatile("vfslide1down.vf v22, v22, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v22");
                                                asm volatile("vfmacc.vv v11, v22, v20" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v21, v20" ::: "v12");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v22", "memory");
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vv v13, v21, v20" ::: "v13");
                                                asm volatile("vfmacc.vv v14, v22, v20" ::: "v14");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v21", "memory");
                                                asm volatile("vfslide1down.vf v22, v22, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v22");
                                                asm volatile("vfmacc.vv v15, v22, v20" ::: "v15");
                                                asm volatile("vfmacc.vv v16, v21, v20" ::: "v16");
                                                asm volatile("vle32.v v22, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v22", "memory");
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vv v17, v21, v20" ::: "v17");
                                                asm volatile("vfmacc.vv v18, v22, v20" ::: "v18");
                                                asm volatile("vfslide1down.vf v22, v22, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v22");
                                                asm volatile("vfmacc.vv v19, v22, v20" ::: "v19");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v2, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v3, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v4, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v5, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v6, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v7, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v8, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v9, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v10, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v11, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v12, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v13, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v14, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v15, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v16, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v17, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v18, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v21, v19, v20\n\t"
                                                     "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s + 1] += sum;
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
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v0, v11, v10" ::: "v0");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v12", "memory");
                                                asm volatile("vfmacc.vv v1, v12, v10" ::: "v1");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v2, v11, v10" ::: "v2");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v12", "memory");
                                                asm volatile("vfmacc.vv v3, v12, v10" ::: "v3");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v11, v10" ::: "v4");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v12", "memory");
                                                asm volatile("vfmacc.vv v5, v12, v10" ::: "v5");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v6, v11, v10" ::: "v6");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v12", "memory");
                                                asm volatile("vfmacc.vv v7, v12, v10" ::: "v7");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v8, v11, v10" ::: "v8");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v12", "memory");
                                                asm volatile("vfmacc.vv v9, v12, v10" ::: "v9");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v10, zero" ::: "v10");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v0, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v1, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v2, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v3, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v4, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v5, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v6, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v7, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v8, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v9, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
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
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v0, v11, v10" ::: "v0");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v12", "memory");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v1, v11, v10" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v12, v10" ::: "v2");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfslide1down.vf v12, v12, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v12");
                                                asm volatile("vfmacc.vv v3, v12, v10" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v11, v10" ::: "v4");
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v12", "memory");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v5, v11, v10" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v12, v10" ::: "v6");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfslide1down.vf v12, v12, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v12");
                                                asm volatile("vfmacc.vv v7, v12, v10" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v11, v10" ::: "v8");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v9, v11, v10" ::: "v9");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v10, zero" ::: "v10");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v0, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v1, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v2, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v3, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v4, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v5, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v6, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v7, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v8, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v9, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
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
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v0, v6, v5" ::: "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v1, v7, v5" ::: "v1");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v2, v6, v5" ::: "v2");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v3, v7, v5" ::: "v3");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v4, v6, v5" ::: "v4");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v5, zero" ::: "v5");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v0, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v1, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v2, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v3, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v6, v4, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 21; c += 7) {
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfmacc.vv v0, v29, v28" ::: "v0");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v1, v29, v28" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v30, v28" ::: "v2");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v3, v30, v28" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v29, v28" ::: "v4");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v5, v29, v28" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v30, v28" ::: "v6");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v7, v30, v28" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v29, v28" ::: "v8");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v9, v29, v28" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v30, v28" ::: "v10");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v11, v30, v28" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v29, v28" ::: "v12");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v13, v29, v28" ::: "v13");
                                                asm volatile("vfmacc.vv v14, v30, v28" ::: "v14");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v15, v30, v28" ::: "v15");
                                                asm volatile("vfmacc.vv v16, v29, v28" ::: "v16");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v17, v29, v28" ::: "v17");
                                                asm volatile("vfmacc.vv v18, v30, v28" ::: "v18");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v19, v30, v28" ::: "v19");
                                                asm volatile("vfmacc.vv v20, v29, v28" ::: "v20");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v21, v29, v28" ::: "v21");
                                                asm volatile("vfmacc.vv v22, v30, v28" ::: "v22");
                                                asm volatile("vle32.v v29, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v29", "memory");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v23, v30, v28" ::: "v23");
                                                asm volatile("vfmacc.vv v24, v29, v28" ::: "v24");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r + 1) + s]) : "v30", "memory");
                                                asm volatile("vfslide1down.vf v29, v29, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r) + s + 1 + vl - 1]) : "v29");
                                                asm volatile("vfmacc.vv v25, v29, v28" ::: "v25");
                                                asm volatile("vfmacc.vv v26, v30, v28" ::: "v26");
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v30");
                                                asm volatile("vfmacc.vv v27, v30, v28" ::: "v27");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v2, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v3, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v4, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v5, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v6, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v7, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v8, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v9, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v10, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v11, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v12, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v13, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v14, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v15, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v16, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v17, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v18, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v19, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v20, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v21, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v22, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v23, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v24, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v25, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v26, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v29, v27, v28\n\t"
                                                     "vfmv.f.s %0, v29" : "=f"(partial) :: "v29");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s + 1] += sum;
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
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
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
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v1, v16, v14" ::: "v1");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v2, v15, v14" ::: "v2");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v14" ::: "v5");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v6, v15, v14" ::: "v6");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v9, v16, v14" ::: "v9");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v10, v15, v14" ::: "v10");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r + 1) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v13, v16, v14" ::: "v13");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r + 1][s] += sum;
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
                                    asm volatile("vmv.v.i v12, 0" ::: "v12");
                                    asm volatile("vmv.v.i v13, 0" ::: "v13");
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
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v14", "memory");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v1, v15, v14" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v16, v14" ::: "v2");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v5, v15, v14" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v16, v14" ::: "v6");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 3][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 4][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v9, v15, v14" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v16, v14" ::: "v10");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v15", "memory");
                                                asm volatile("vfslide1down.vf v16, v16, %0"
                                                             :: "f"(I[n][c + 5][t + 18 * (r) + s + 1 + vl - 1]) : "v16");
                                                asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                asm volatile("vfslide1down.vf v15, v15, %0"
                                                             :: "f"(I[n][c + 6][t + 18 * (r) + s + 1 + vl - 1]) : "v15");
                                                asm volatile("vfmacc.vv v13, v15, v14" ::: "v13");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v14, zero" ::: "v14");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v0, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v1, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v2, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v3, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v4, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v5, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v6, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v7, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 3][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v8, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v9, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 4][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v10, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v11, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 5][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v12, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v15, v13, v14\n\t"
                                                     "vfmv.f.s %0, v15" : "=f"(partial) :: "v15");
                                        sum = partial;
                                        dW[k][c + 6][r][s + 1] += sum;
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
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v7", "memory");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v0, v8, v7" ::: "v0");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v1, v9, v7" ::: "v1");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v2, v8, v7" ::: "v2");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 3][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v3, v9, v7" ::: "v3");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 4][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v4, v8, v7" ::: "v4");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c + 5][t + 18 * (r) + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vv v5, v9, v7" ::: "v5");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 6][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v6, v8, v7" ::: "v6");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v7, zero" ::: "v7");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v0, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v1, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v2, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v3, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 3][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v4, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 4][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v5, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 5][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v8, v6, v7\n\t"
                                                     "vfmv.f.s %0, v8" : "=f"(partial) :: "v8");
                                        sum = partial;
                                        dW[k][c + 6][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 21;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v13", "memory");
                                                asm volatile("vfmacc.vv v0, v13, v12" ::: "v0");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v14", "memory");
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vv v1, v13, v12" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v14, v12" ::: "v2");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v13", "memory");
                                                asm volatile("vfslide1down.vf v14, v14, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v14");
                                                asm volatile("vfmacc.vv v3, v14, v12" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v13, v12" ::: "v4");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v14", "memory");
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vv v5, v13, v12" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v14, v12" ::: "v6");
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v13", "memory");
                                                asm volatile("vfslide1down.vf v14, v14, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v14");
                                                asm volatile("vfmacc.vv v7, v14, v12" ::: "v7");
                                                asm volatile("vfmacc.vv v8, v13, v12" ::: "v8");
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v14", "memory");
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vv v9, v13, v12" ::: "v9");
                                                asm volatile("vfmacc.vv v10, v14, v12" ::: "v10");
                                                asm volatile("vfslide1down.vf v14, v14, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v14");
                                                asm volatile("vfmacc.vv v11, v14, v12" ::: "v11");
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
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                     "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s + 1] += sum;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v0, v7, v6" ::: "v0");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v1, v8, v6" ::: "v1");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v2, v7, v6" ::: "v2");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r + 1) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v3, v8, v6" ::: "v3");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v4, v7, v6" ::: "v4");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r + 1) + s]) : "v8", "memory");
                                                asm volatile("vfmacc.vv v5, v8, v6" ::: "v5");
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
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v2, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 2][r + 1][s] += sum;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfmacc.vv v0, v7, v6" ::: "v0");
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v8", "memory");
                                                asm volatile("vfslide1down.vf v7, v7, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v7");
                                                asm volatile("vfmacc.vv v1, v7, v6" ::: "v1");
                                                asm volatile("vfmacc.vv v2, v8, v6" ::: "v2");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v7", "memory");
                                                asm volatile("vfslide1down.vf v8, v8, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v8");
                                                asm volatile("vfmacc.vv v3, v8, v6" ::: "v3");
                                                asm volatile("vfmacc.vv v4, v7, v6" ::: "v4");
                                                asm volatile("vfslide1down.vf v7, v7, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v7");
                                                asm volatile("vfmacc.vv v5, v7, v6" ::: "v5");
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
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v2, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                     "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                        sum = partial;
                                        dW[k][c + 2][r][s + 1] += sum;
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
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v3", "memory");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v4", "memory");
                                                asm volatile("vfmacc.vv v0, v4, v3" ::: "v0");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vv v1, v5, v3" ::: "v1");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v4", "memory");
                                                asm volatile("vfmacc.vv v2, v4, v3" ::: "v2");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v3, zero" ::: "v3");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v4, v0, v3\n\t"
                                                     "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
                                        sum = partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v4, v1, v3\n\t"
                                                     "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
                                        sum = partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v4, v2, v3\n\t"
                                                     "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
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
