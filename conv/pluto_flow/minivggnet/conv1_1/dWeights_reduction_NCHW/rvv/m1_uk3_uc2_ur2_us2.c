/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(3, 2, 2, 2), peak vector registers=26.
 */
/* Handwritten RVV reduction of Pluto's t14 (w) loop. */
#include <stddef.h>

#include "../../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][3][34][34];
float dO[32][32][32][32];
float dW[32][3][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 24u);

    for (int t5 = 0; t5 <= 1; ++t5)
        for (int t6 = 31 * t5; t6 <= min(42 - t5, 31 * t5 + 31); ++t6)
            for (int t7 = max(31 * t5 + 31 * t6, 32 * t6 - 2);
                 t7 <= min(min(min(1322, 992 * t5 + 992), 32 * t6 + 31), 31 * t5 + 31 * t6 + 60); ++t7) {
                const int n_lo = max(max(max(ceild(24 * t6 - 31, 31), ceild(-744 * t6 + 24 * t7 - 744, 31)),
                                          ceild(3 * t7 - 124, 124)), 24 * t5);
                const int n_hi = min(min(min(31, floord(-744 * t6 + 24 * t7 + 23, 31)),
                                          floord(3 * t7 + 2, 124)), 24 * t5 + 23);
                for (int k = 0; k < 30; k += 3) {
                    for (int c = 0; c < 2; c += 2) {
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v24", "memory");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v0, v24, v25" ::: "v0");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v1, v24, v25" ::: "v1");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v2, v24, v25" ::: "v2");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v3, v24, v25" ::: "v3");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v4, v24, v25" ::: "v4");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v5, v24, v25" ::: "v5");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v6, v24, v25" ::: "v6");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v7, v24, v25" ::: "v7");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v24", "memory");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v8, v24, v25" ::: "v8");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v9, v24, v25" ::: "v9");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v10, v24, v25" ::: "v10");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v11, v24, v25" ::: "v11");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v12, v24, v25" ::: "v12");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v13, v24, v25" ::: "v13");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v14, v24, v25" ::: "v14");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v15, v24, v25" ::: "v15");
                                            asm volatile("vle32.v v24, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v24", "memory");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v16, v24, v25" ::: "v16");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v17, v24, v25" ::: "v17");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v18, v24, v25" ::: "v18");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v19, v24, v25" ::: "v19");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v20, v24, v25" ::: "v20");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v21, v24, v25" ::: "v21");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v22, v24, v25" ::: "v22");
                                            asm volatile("vle32.v v25, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s + 1]) : "v25", "memory");
                                            asm volatile("vfmacc.vv v23, v24, v25" ::: "v23");
                                            w += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.s.x v24, zero" ::: "v24");
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v0, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v1, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v2, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v3, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v4, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v5, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v6, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v7, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k][c + 1][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v8, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v9, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v10, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v11, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v12, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v13, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v14, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v15, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 1][c + 1][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v16, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v17, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v18, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v19, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v20, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v21, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v22, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v25, v23, v24\n\t"
                                                 "vfmv.f.s %0, v25" : "=f"(partial) :: "v25");
                                    dW[k + 2][c + 1][r + 1][s + 1] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v13" ::: "v0");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v1, v12, v13" ::: "v1");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v13" ::: "v2");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v3, v12, v13" ::: "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v13" ::: "v4");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v5, v12, v13" ::: "v5");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v13" ::: "v6");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v7, v12, v13" ::: "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v13" ::: "v8");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v9, v12, v13" ::: "v9");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v13" ::: "v10");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v11, v12, v13" ::: "v11");
                                            w += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.s.x v12, zero" ::: "v12");
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c + 1][r + 1][s] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v13" ::: "v0");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v1, v12, v13" ::: "v1");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v13" ::: "v2");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v3, v12, v13" ::: "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v13" ::: "v4");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v5, v12, v13" ::: "v5");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v13" ::: "v6");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v7, v12, v13" ::: "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v13" ::: "v8");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v9, v12, v13" ::: "v9");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v13" ::: "v10");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v11, v12, v13" ::: "v11");
                                            w += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.s.x v12, zero" ::: "v12");
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c + 1][r][s + 1] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v1, v6, v7" ::: "v1");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v2, v6, v7" ::: "v2");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v3, v6, v7" ::: "v3");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v4, v6, v7" ::: "v4");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v7", "memory");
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
                                    dW[k][c + 1][r][s] += partial;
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
                                    dW[k + 1][c + 1][r][s] += partial;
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
                                    dW[k + 2][c + 1][r][s] += partial;
                                }
                            }
                        }
                    }
                    {
                        const int c = 2;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v0, v12, v13" ::: "v0");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v1, v12, v13" ::: "v1");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v2, v12, v13" ::: "v2");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v3, v12, v13" ::: "v3");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v4, v12, v13" ::: "v4");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v5, v12, v13" ::: "v5");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v6, v12, v13" ::: "v6");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v7, v12, v13" ::: "v7");
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v12", "memory");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v8, v12, v13" ::: "v8");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v9, v12, v13" ::: "v9");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v10, v12, v13" ::: "v10");
                                            asm volatile("vle32.v v13, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v13", "memory");
                                            asm volatile("vfmacc.vv v11, v12, v13" ::: "v11");
                                            w += (int)vl;
                                            avl -= vl;
                                        }
                                    }
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.s.x v12, zero" ::: "v12");
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v0, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v1, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v2, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v3, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v4, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v5, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v6, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v7, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 1][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v8, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v9, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v10, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v13, v11, v12\n\t"
                                                 "vfmv.f.s %0, v13" : "=f"(partial) :: "v13");
                                    dW[k + 2][c][r + 1][s + 1] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                            for (int s = 0; s < 2; s += 2) {
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                asm volatile("vmv.v.i v2, 0" ::: "v2");
                                asm volatile("vmv.v.i v3, 0" ::: "v3");
                                asm volatile("vmv.v.i v4, 0" ::: "v4");
                                asm volatile("vmv.v.i v5, 0" ::: "v5");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v1, v6, v7" ::: "v1");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v2, v6, v7" ::: "v2");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v3, v6, v7" ::: "v3");
                                            asm volatile("vle32.v v6, (%0)"
                                                         :: "r"(&dO[n][k + 2][h][w]) : "v6", "memory");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                            asm volatile("vfmacc.vv v4, v6, v7" ::: "v4");
                                            asm volatile("vle32.v v7, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v7", "memory");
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
                                    dW[k][c][r][s + 1] += partial;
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
                                    dW[k + 1][c][r][s + 1] += partial;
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
                                    dW[k + 2][c][r][s + 1] += partial;
                                }
                            }
                            {
                                const int s = 2;
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                asm volatile("vmv.v.i v2, 0" ::: "v2");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                    const int k = 30;
                    for (int c = 0; c < 2; c += 2) {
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v0, v16, v17" ::: "v0");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v1, v16, v17" ::: "v1");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v2, v16, v17" ::: "v2");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v3, v16, v17" ::: "v3");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v4, v16, v17" ::: "v4");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v5, v16, v17" ::: "v5");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v6, v16, v17" ::: "v6");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v7, v16, v17" ::: "v7");
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v16", "memory");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v8, v16, v17" ::: "v8");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v9, v16, v17" ::: "v9");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v10, v16, v17" ::: "v10");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v11, v16, v17" ::: "v11");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v12, v16, v17" ::: "v12");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v13, v16, v17" ::: "v13");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v14, v16, v17" ::: "v14");
                                            asm volatile("vle32.v v17, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s + 1]) : "v17", "memory");
                                            asm volatile("vfmacc.vv v15, v16, v17" ::: "v15");
                                            w += (int)vl;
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
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k][c + 1][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                 "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                    dW[k + 1][c + 1][r + 1][s + 1] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            w += (int)vl;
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
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k][c + 1][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c + 1][r + 1][s] += partial;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            w += (int)vl;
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
                                    dW[k][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k][c + 1][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c + 1][r][s + 1] += partial;
                                }
                            }
                            {
                                const int s = 2;
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                asm volatile("vmv.v.i v2, 0" ::: "v2");
                                asm volatile("vmv.v.i v3, 0" ::: "v3");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v1, v4, v5" ::: "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v5" ::: "v2");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c + 1][h + r][w + s]) : "v5", "memory");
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
                                    dW[k][c + 1][r][s] += partial;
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
                                    dW[k + 1][c + 1][r][s] += partial;
                                }
                            }
                        }
                    }
                    {
                        const int c = 2;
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
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
                                        size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                        int w = w_lo;
                                        while (avl > 0) {
                                            size_t vl;
                                            asm volatile("vsetvli %0, %1, e32, m1, tu, ma" : "=r"(vl) : "r"(avl));
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v0, v8, v9" ::: "v0");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v1, v8, v9" ::: "v1");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v2, v8, v9" ::: "v2");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v3, v8, v9" ::: "v3");
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v8", "memory");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v4, v8, v9" ::: "v4");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v5, v8, v9" ::: "v5");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v6, v8, v9" ::: "v6");
                                            asm volatile("vle32.v v9, (%0)"
                                                         :: "r"(&I[n][c][h + r + 1][w + s + 1]) : "v9", "memory");
                                            asm volatile("vfmacc.vv v7, v8, v9" ::: "v7");
                                            w += (int)vl;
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
                                    dW[k][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k][c][r + 1][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r + 1][s] += partial;
                                }
                                {
                                    float partial;
                                    asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                 "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                    dW[k + 1][c][r + 1][s + 1] += partial;
                                }
                            }
                            {
                                const int s = 2;
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                asm volatile("vmv.v.i v2, 0" ::: "v2");
                                asm volatile("vmv.v.i v3, 0" ::: "v3");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                            for (int s = 0; s < 2; s += 2) {
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                asm volatile("vmv.v.i v2, 0" ::: "v2");
                                asm volatile("vmv.v.i v3, 0" ::: "v3");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v1, v4, v5" ::: "v1");
                                            asm volatile("vle32.v v4, (%0)"
                                                         :: "r"(&dO[n][k + 1][h][w]) : "v4", "memory");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                            asm volatile("vfmacc.vv v2, v4, v5" ::: "v2");
                                            asm volatile("vle32.v v5, (%0)"
                                                         :: "r"(&I[n][c][h + r][w + s + 1]) : "v5", "memory");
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
                                    dW[k][c][r][s + 1] += partial;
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
                                    dW[k + 1][c][r][s + 1] += partial;
                                }
                            }
                            {
                                const int s = 2;
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                asm volatile("vmv.v.i v0, 0" ::: "v0");
                                asm volatile("vmv.v.i v1, 0" ::: "v1");
                                for (int n = n_lo; n <= n_hi; ++n)
                                    for (int t13 = max(max(ceild(24 * t7 - 31 * n - 31, 31), 31 * n), 24 * t6);
                                         t13 <= min(min(floord(24 * t7 - 31 * n + 23, 31), 31 * n + 31), 24 * t6 + 23);
                                         ++t13) {
                                        const int h = t13 - 31 * n;
                                        const int w_base = 31 * n + 31 * t13;
                                        const int w_lo = max(24 * t7, w_base) - w_base;
                                        const int w_hi = min(24 * t7 + 23, w_base + 31) - w_base;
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
