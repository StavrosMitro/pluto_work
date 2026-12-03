/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped, LMUL=1, factors=(1, 3, 1, 2, 5).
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
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 39; c += 3) {
                            for (int r = 0; r < 3; r += 1) {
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
                                    asm volatile("vmv.v.i v28, 0" ::: "v28");
                                    asm volatile("vmv.v.i v29, 0" ::: "v29");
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
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v0, v31, v30" ::: "v0");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v1, v31, v30" ::: "v1");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v2, v31, v30" ::: "v2");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v3, v31, v30" ::: "v3");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v4, v31, v30" ::: "v4");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v5, v31, v30" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v6, v31, v30" ::: "v6");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v7, v31, v30" ::: "v7");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v8, v31, v30" ::: "v8");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v9, v31, v30" ::: "v9");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v10, v31, v30" ::: "v10");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v11, v31, v30" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v12, v31, v30" ::: "v12");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v13, v31, v30" ::: "v13");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v14, v31, v30" ::: "v14");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v15, v31, v30" ::: "v15");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v31, v30" ::: "v16");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v17, v31, v30" ::: "v17");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v18, v31, v30" ::: "v18");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v19, v31, v30" ::: "v19");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v31, v30" ::: "v20");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v21, v31, v30" ::: "v21");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v22, v31, v30" ::: "v22");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v23, v31, v30" ::: "v23");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v24, v31, v30" ::: "v24");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v25, v31, v30" ::: "v25");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v26, v31, v30" ::: "v26");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v27, v31, v30" ::: "v27");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v28, v31, v30" ::: "v28");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v29, v31, v30" ::: "v29");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v30, zero" ::: "v30");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v0, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v6, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v12, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v18, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v24, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v1, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v7, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v13, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v19, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v25, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v2, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v8, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v14, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v20, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v26, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v3, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v9, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v15, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v21, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v27, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v4, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v10, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v16, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v22, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v28, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v5, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v11, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v17, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v23, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v29, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v0, v16, v15" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v1, v16, v15" ::: "v1");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v2, v16, v15" ::: "v2");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v3, v16, v15" ::: "v3");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v16, v15" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v15" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v6, v16, v15" ::: "v6");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v7, v16, v15" ::: "v7");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v8, v16, v15" ::: "v8");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v9, v16, v15" ::: "v9");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v10, v16, v15" ::: "v10");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v11, v16, v15" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v12, v16, v15" ::: "v12");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v13, v16, v15" ::: "v13");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v14, v16, v15" ::: "v14");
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
                                        asm volatile("vfredusum.vs v16, v3, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v6, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v9, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v12, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v1, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v16, v4, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v7, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v10, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v13, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v2, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v16, v5, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v8, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v11, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v14, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                }
                            }
                        }
                        {
                            const int c = 40 * c_tile + 39;
                            for (int r = 0; r < 3; r += 1) {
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
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v1, v11, v10" ::: "v1");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v2, v11, v10" ::: "v2");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v3, v11, v10" ::: "v3");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v4, v11, v10" ::: "v4");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v5, v11, v10" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v6, v11, v10" ::: "v6");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
                                                asm volatile("vfmacc.vv v7, v11, v10" ::: "v7");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v10", "memory");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v11", "memory");
                                                asm volatile("vfmacc.vv v8, v11, v10" ::: "v8");
                                                asm volatile("vfslide1down.vf v11, v11, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v11");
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
                                        asm volatile("vfredusum.vs v11, v2, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v4, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v6, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v8, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v11, v1, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v11, v3, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v5, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v7, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v11, v9, v10\n\t"
                                                     "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                        sum += partial;
                                        dW[k][c][r][s + 1] += sum;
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
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v1, v6, v5" ::: "v1");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v2, v6, v5" ::: "v2");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vv v3, v6, v5" ::: "v3");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v5", "memory");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v6", "memory");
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
                                        asm volatile("vfredusum.vs v6, v1, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v6, v2, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v6, v3, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v6, v4, v5\n\t"
                                                     "vfmv.f.s %0, v6" : "=f"(partial) :: "v6");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                } else {
                    for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                        for (int c = 40 * c_tile; c < 40 * c_tile + 24; c += 3) {
                            for (int r = 0; r < 3; r += 1) {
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
                                    asm volatile("vmv.v.i v28, 0" ::: "v28");
                                    asm volatile("vmv.v.i v29, 0" ::: "v29");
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
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v0, v31, v30" ::: "v0");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v1, v31, v30" ::: "v1");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v2, v31, v30" ::: "v2");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v3, v31, v30" ::: "v3");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v4, v31, v30" ::: "v4");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v5, v31, v30" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v6, v31, v30" ::: "v6");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v7, v31, v30" ::: "v7");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v8, v31, v30" ::: "v8");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v9, v31, v30" ::: "v9");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v10, v31, v30" ::: "v10");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v11, v31, v30" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v12, v31, v30" ::: "v12");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v13, v31, v30" ::: "v13");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v14, v31, v30" ::: "v14");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v15, v31, v30" ::: "v15");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v16, v31, v30" ::: "v16");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v17, v31, v30" ::: "v17");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v18, v31, v30" ::: "v18");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v19, v31, v30" ::: "v19");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v20, v31, v30" ::: "v20");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v21, v31, v30" ::: "v21");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v22, v31, v30" ::: "v22");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v23, v31, v30" ::: "v23");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v30", "memory");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v24, v31, v30" ::: "v24");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v25, v31, v30" ::: "v25");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v26, v31, v30" ::: "v26");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 1][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v27, v31, v30" ::: "v27");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v31", "memory");
                                                asm volatile("vfmacc.vv v28, v31, v30" ::: "v28");
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n][c + 2][t + 18 * (r) + s + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vv v29, v31, v30" ::: "v29");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                        }
                                    }
                                    if (active_vl != reduce_vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                        active_vl = reduce_vl;
                                    }
                                    asm volatile("vmv.s.x v30, zero" ::: "v30");
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v0, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v6, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v12, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v18, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v24, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v1, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v7, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v13, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v19, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v25, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v2, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v8, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v14, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v20, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v26, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v3, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v9, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v15, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v21, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v27, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 1][r][s + 1] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v4, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v10, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v16, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v22, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v28, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v31, v5, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v31, v11, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v17, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v23, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v31, v29, v30\n\t"
                                                     "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                        sum += partial;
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
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v0, v16, v15" ::: "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v1, v16, v15" ::: "v1");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v2, v16, v15" ::: "v2");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v3, v16, v15" ::: "v3");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v4, v16, v15" ::: "v4");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v5, v16, v15" ::: "v5");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v6, v16, v15" ::: "v6");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v7, v16, v15" ::: "v7");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v8, v16, v15" ::: "v8");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v9, v16, v15" ::: "v9");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v10, v16, v15" ::: "v10");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v11, v16, v15" ::: "v11");
                                                t += (int)vl;
                                                avl -= vl;
                                            }
                                            if (avl > 0) {
                                                const size_t vl = min(reduce_vl, avl);
                                                if (active_vl != vl) {
                                                    asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                    active_vl = vl;
                                                }
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&dO[n][k][t]) : "v15", "memory");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v12, v16, v15" ::: "v12");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 1][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v13, v16, v15" ::: "v13");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c + 2][t + 18 * (r) + s]) : "v16", "memory");
                                                asm volatile("vfmacc.vv v14, v16, v15" ::: "v14");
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
                                        asm volatile("vfredusum.vs v16, v3, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v6, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v9, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v12, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v1, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v16, v4, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v7, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v10, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v13, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c + 1][r][s] += sum;
                                    }
                                    {
                                        float sum;
                                        float partial;
                                        asm volatile("vfredusum.vs v16, v2, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum = partial;
                                        asm volatile("vfredusum.vs v16, v5, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v8, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v11, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        asm volatile("vfredusum.vs v16, v14, v15\n\t"
                                                     "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                        sum += partial;
                                        dW[k][c + 2][r][s] += sum;
                                    }
                                }
                            }
                        }
                    }
                }
            }
}
