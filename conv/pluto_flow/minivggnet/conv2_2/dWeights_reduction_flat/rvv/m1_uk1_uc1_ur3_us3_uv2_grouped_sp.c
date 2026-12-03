/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(1, 1, 3, 3, 2).
 * Peak physical vector registers=21.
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
                        for (int c = 40 * c_tile; c < 40 * c_tile + 40; c += 1) {
                            for (int r = 0; r < 3; r += 3) {
                                for (int s = 0; s < 3; s += 3) {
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
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v0, v19, v18" ::: "v0");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v20", "memory");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v1, v19, v18" ::: "v1");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v2, v19, v18" ::: "v2");
                                                asm volatile("vfmacc.vv v3, v20, v18" ::: "v3");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 2) + s]) : "v19", "memory");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v4, v20, v18" ::: "v4");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 2 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v5, v20, v18" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v19, v18" ::: "v6");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v7, v19, v18" ::: "v7");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v8, v19, v18" ::: "v8");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v9, v19, v18" ::: "v9");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v20", "memory");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v10, v19, v18" ::: "v10");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v11, v19, v18" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v20, v18" ::: "v12");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 2) + s]) : "v19", "memory");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v13, v20, v18" ::: "v13");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 2 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v14, v20, v18" ::: "v14");
                                                asm volatile("vfmacc.vv v15, v19, v18" ::: "v15");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v16, v19, v18" ::: "v16");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v17, v19, v18" ::: "v17");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v18, zero" ::: "v18");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v0, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v9, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v1, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v10, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v2, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v11, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s + 2] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v3, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v12, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v4, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v13, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v5, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v14, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s + 2] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v6, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v15, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v7, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v16, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v8, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v17, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s + 2] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 1) {
                            for (int r = 0; r < 3; r += 3) {
                                for (int s = 0; s < 3; s += 3) {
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
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v0, v19, v18" ::: "v0");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v20", "memory");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v1, v19, v18" ::: "v1");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v2, v19, v18" ::: "v2");
                                                asm volatile("vfmacc.vv v3, v20, v18" ::: "v3");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 2) + s]) : "v19", "memory");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v4, v20, v18" ::: "v4");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 2 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v5, v20, v18" ::: "v5");
                                                asm volatile("vfmacc.vv v6, v19, v18" ::: "v6");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v7, v19, v18" ::: "v7");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v8, v19, v18" ::: "v8");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v18", "memory");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v19", "memory");
                                                asm volatile("vfmacc.vv v9, v19, v18" ::: "v9");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 1) + s]) : "v20", "memory");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v10, v19, v18" ::: "v10");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v11, v19, v18" ::: "v11");
                                                asm volatile("vfmacc.vv v12, v20, v18" ::: "v12");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r + 2) + s]) : "v19", "memory");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 1 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v13, v20, v18" ::: "v13");
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 1) + s + 2 + vl - 1]) : "v20");
                                                asm volatile("vfmacc.vv v14, v20, v18" ::: "v14");
                                                asm volatile("vfmacc.vv v15, v19, v18" ::: "v15");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v16, v19, v18" ::: "v16");
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n][c][t + 18 * (r + 2) + s + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vv v17, v19, v18" ::: "v17");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v18, zero" ::: "v18");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v0, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v9, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v1, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v10, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v2, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v11, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r][s + 2] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v3, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v12, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v4, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v13, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v5, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v14, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 1][s + 2] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v6, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v15, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v7, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v16, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v19, v8, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v19, v17, v18\n\t"
                                                     "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                        sum += partial;
                                        dW[k][c][r + 2][s + 2] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
