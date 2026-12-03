/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(3, 5, 2, 1), peak vector registers=32.
 */
/* Handwritten RVV reduction of Pluto's t14 (w) loop. */
#include <stddef.h>

#include "../../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 16u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 15 * t5; t6 <= min(20, 15 * t5 + 15); ++t6)
                    for (int t7 = max(240 * t5, 16 * t6 - 1);
                         t7 <= min(min(320, 240 * t5 + 240), 16 * t6 + 15); ++t7) {
                        const int n_lo = max(ceild(t7 - 10, 10), 24 * t5);
                        const int n_hi = min(min(31, floord(t7, 10)), 24 * t5 + 23);
                        for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 5) {
                                for (int r = 0; r < 2; r += 2) {
                                    for (int s = 0; s < 3; s += 1) {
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
                                        asm volatile("vmv.v.i v28, 0" ::: "v28");
                                        asm volatile("vmv.v.i v29, 0" ::: "v29");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v30", "memory");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v0, v30, v31" ::: "v0");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v1, v30, v31" ::: "v1");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v2, v30, v31" ::: "v2");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v3, v30, v31" ::: "v3");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v4, v30, v31" ::: "v4");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v5, v30, v31" ::: "v5");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v6, v30, v31" ::: "v6");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v7, v30, v31" ::: "v7");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v8, v30, v31" ::: "v8");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v9, v30, v31" ::: "v9");
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v30", "memory");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v10, v30, v31" ::: "v10");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v11, v30, v31" ::: "v11");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v12, v30, v31" ::: "v12");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v13, v30, v31" ::: "v13");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v14, v30, v31" ::: "v14");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v15, v30, v31" ::: "v15");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v16, v30, v31" ::: "v16");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v17, v30, v31" ::: "v17");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v18, v30, v31" ::: "v18");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v19, v30, v31" ::: "v19");
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v30", "memory");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v20, v30, v31" ::: "v20");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v21, v30, v31" ::: "v21");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v22, v30, v31" ::: "v22");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v23, v30, v31" ::: "v23");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v24, v30, v31" ::: "v24");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v25, v30, v31" ::: "v25");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v26, v30, v31" ::: "v26");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v27, v30, v31" ::: "v27");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v28, v30, v31" ::: "v28");
                                                    asm volatile("vle32.v v31, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v31", "memory");
                                                    asm volatile("vfmacc.vv v29, v30, v31" ::: "v29");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v30, zero" ::: "v30");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v0, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v1, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v2, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v3, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 1][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v4, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v5, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 2][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v6, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v7, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 3][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v8, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v9, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k][c + 4][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v10, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v11, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v12, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v13, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 1][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v14, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v15, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 2][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v16, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v17, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 3][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v18, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v19, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 1][c + 4][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v20, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v21, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v22, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v23, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 1][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v24, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v25, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 2][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v26, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v27, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 3][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v28, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v31, v29, v30\n\t"
                                                         "vfmv.f.s %0, v31" : "=f"(partial) :: "v31");
                                            dW[k + 2][c + 4][r + 1][s] += partial;
                                        }
                                    }
                                }
                                {
                                    const int r = 2;
                                    for (int s = 0; s < 3; s += 1) {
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
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v15", "memory");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v0, v15, v16" ::: "v0");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v1, v15, v16" ::: "v1");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v2, v15, v16" ::: "v2");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v3, v15, v16" ::: "v3");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v4, v15, v16" ::: "v4");
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v15", "memory");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v5, v15, v16" ::: "v5");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v6, v15, v16" ::: "v6");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v7, v15, v16" ::: "v7");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v8, v15, v16" ::: "v8");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v9, v15, v16" ::: "v9");
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v15", "memory");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v10, v15, v16" ::: "v10");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v11, v15, v16" ::: "v11");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v12, v15, v16" ::: "v12");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v13, v15, v16" ::: "v13");
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v16", "memory");
                                                    asm volatile("vfmacc.vv v14, v15, v16" ::: "v14");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v15, zero" ::: "v15");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v0, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v1, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v2, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v3, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v4, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v5, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v6, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v7, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v8, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 1][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v9, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 1][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v10, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v11, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 2][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v12, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 2][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v13, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 2][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v16, v14, v15\n\t"
                                                         "vfmv.f.s %0, v16" : "=f"(partial) :: "v16");
                                            dW[k + 2][c + 4][r][s] += partial;
                                        }
                                    }
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                for (int r = 0; r < 2; r += 2) {
                                    for (int s = 0; s < 3; s += 1) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.v.i v0, 0" ::: "v0");
                                        asm volatile("vmv.v.i v1, 0" ::: "v1");
                                        asm volatile("vmv.v.i v2, 0" ::: "v2");
                                        asm volatile("vmv.v.i v3, 0" ::: "v3");
                                        asm volatile("vmv.v.i v4, 0" ::: "v4");
                                        asm volatile("vmv.v.i v5, 0" ::: "v5");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v6", "memory");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v0, v6, v7" ::: "v0");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v1, v6, v7" ::: "v1");
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v6", "memory");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v2, v6, v7" ::: "v2");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v3, v6, v7" ::: "v3");
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v6", "memory");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v4, v6, v7" ::: "v4");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v5, v6, v7" ::: "v5");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v6, zero" ::: "v6");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v0, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v1, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v2, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 1][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 2][c][r + 1][s] += partial;
                                        }
                                    }
                                }
                                {
                                    const int r = 2;
                                    for (int s = 0; s < 3; s += 1) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.v.i v0, 0" ::: "v0");
                                        asm volatile("vmv.v.i v1, 0" ::: "v1");
                                        asm volatile("vmv.v.i v2, 0" ::: "v2");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v3", "memory");
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vv v0, v3, v4" ::: "v0");
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v3", "memory");
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vv v1, v3, v4" ::: "v1");
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v3", "memory");
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vv v2, v3, v4" ::: "v2");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v3, zero" ::: "v3");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v4, v0, v3\n\t"
                                                         "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v4, v1, v3\n\t"
                                                         "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v4, v2, v3\n\t"
                                                         "vfmv.f.s %0, v4" : "=f"(partial) :: "v4");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                    }
                                }
                            }
                        }
                        {
                            const int k = 32 * k_tile + 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 5) {
                                for (int r = 0; r < 2; r += 2) {
                                    for (int s = 0; s < 3; s += 1) {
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
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v20", "memory");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v0, v20, v21" ::: "v0");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v1, v20, v21" ::: "v1");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v2, v20, v21" ::: "v2");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v3, v20, v21" ::: "v3");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v4, v20, v21" ::: "v4");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v5, v20, v21" ::: "v5");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v6, v20, v21" ::: "v6");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v7, v20, v21" ::: "v7");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v8, v20, v21" ::: "v8");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v9, v20, v21" ::: "v9");
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v20", "memory");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v10, v20, v21" ::: "v10");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v11, v20, v21" ::: "v11");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v12, v20, v21" ::: "v12");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v13, v20, v21" ::: "v13");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v14, v20, v21" ::: "v14");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v15, v20, v21" ::: "v15");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v16, v20, v21" ::: "v16");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v17, v20, v21" ::: "v17");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v18, v20, v21" ::: "v18");
                                                    asm volatile("vle32.v v21, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v21", "memory");
                                                    asm volatile("vfmacc.vv v19, v20, v21" ::: "v19");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v20, zero" ::: "v20");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v0, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v1, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v2, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v3, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 1][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v4, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v5, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 2][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v6, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v7, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 3][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v8, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v9, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k][c + 4][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v10, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v11, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v12, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v13, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 1][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v14, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v15, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 2][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v16, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v17, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 3][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v18, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v21, v19, v20\n\t"
                                                         "vfmv.f.s %0, v21" : "=f"(partial) :: "v21");
                                            dW[k + 1][c + 4][r + 1][s] += partial;
                                        }
                                    }
                                }
                                {
                                    const int r = 2;
                                    for (int s = 0; s < 3; s += 1) {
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
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v10", "memory");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v0, v10, v11" ::: "v0");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v1, v10, v11" ::: "v1");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v2, v10, v11" ::: "v2");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v3, v10, v11" ::: "v3");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v4, v10, v11" ::: "v4");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v10", "memory");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v5, v10, v11" ::: "v5");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v6, v10, v11" ::: "v6");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v7, v10, v11" ::: "v7");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 3][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v8, v10, v11" ::: "v8");
                                                    asm volatile("vle32.v v11, (%0)"
                                                                 :: "r"(&I[n][c + 4][h + r][w + s]) : "v11", "memory");
                                                    asm volatile("vfmacc.vv v9, v10, v11" ::: "v9");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v10, zero" ::: "v10");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v0, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v1, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v2, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v3, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v4, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k][c + 4][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v5, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v6, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v7, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v8, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k + 1][c + 3][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v11, v9, v10\n\t"
                                                         "vfmv.f.s %0, v11" : "=f"(partial) :: "v11");
                                            dW[k + 1][c + 4][r][s] += partial;
                                        }
                                    }
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                for (int r = 0; r < 2; r += 2) {
                                    for (int s = 0; s < 3; s += 1) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.v.i v0, 0" ::: "v0");
                                        asm volatile("vmv.v.i v1, 0" ::: "v1");
                                        asm volatile("vmv.v.i v2, 0" ::: "v2");
                                        asm volatile("vmv.v.i v3, 0" ::: "v3");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v4", "memory");
                                                    asm volatile("vle32.v v5, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                                    asm volatile("vfmacc.vv v0, v4, v5" ::: "v0");
                                                    asm volatile("vle32.v v5, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v5", "memory");
                                                    asm volatile("vfmacc.vv v1, v4, v5" ::: "v1");
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v4", "memory");
                                                    asm volatile("vle32.v v5, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                                    asm volatile("vfmacc.vv v2, v4, v5" ::: "v2");
                                                    asm volatile("vle32.v v5, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v5", "memory");
                                                    asm volatile("vfmacc.vv v3, v4, v5" ::: "v3");
                                                    w += (int)vl;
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
                                            dW[k][c][r + 1][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            dW[k + 1][c][r + 1][s] += partial;
                                        }
                                    }
                                }
                                {
                                    const int r = 2;
                                    for (int s = 0; s < 3; s += 1) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.v.i v0, 0" ::: "v0");
                                        asm volatile("vmv.v.i v1, 0" ::: "v1");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;
                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                                    asm volatile("vle32.v v2, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v2", "memory");
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v3", "memory");
                                                    asm volatile("vfmacc.vv v0, v2, v3" ::: "v0");
                                                    asm volatile("vle32.v v2, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v2", "memory");
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v3", "memory");
                                                    asm volatile("vfmacc.vv v1, v2, v3" ::: "v1");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v2, zero" ::: "v2");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v3, v0, v2\n\t"
                                                         "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v3, v1, v2\n\t"
                                                         "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
