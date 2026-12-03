/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(3, 3, 1, 3), peak vector registers=29.
 */
/* Handwritten RVV reduction of Pluto's t14 (w) loop. */
#include <stddef.h>

#include "../../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][18][18];
float dO[32][64][16][16];
float dW[64][64][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 16u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 3; ++c_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 15 * t5; t6 <= min(20, 15 * t5 + 15); ++t6)
                    for (int t7 = max(240 * t5, 16 * t6 - 1);
                         t7 <= min(min(320, 240 * t5 + 240), 16 * t6 + 15); ++t7) {
                        const int n_lo = max(ceild(t7 - 10, 10), 24 * t5);
                        const int n_hi = min(min(31, floord(t7, 10)), 24 * t5 + 23);
                        for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 3) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                for (int r = 0; r < 3; r += 1) {
                                    for (int s = 0; s < 3; s += 3) {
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
                                                    asm volatile("vle32.v v27, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v27", "memory");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v0, v27, v28" ::: "v0");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v1, v27, v28" ::: "v1");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v2, v27, v28" ::: "v2");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v3, v27, v28" ::: "v3");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v4, v27, v28" ::: "v4");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v5, v27, v28" ::: "v5");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v6, v27, v28" ::: "v6");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v7, v27, v28" ::: "v7");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v8, v27, v28" ::: "v8");
                                                    asm volatile("vle32.v v27, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v27", "memory");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v9, v27, v28" ::: "v9");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v10, v27, v28" ::: "v10");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v11, v27, v28" ::: "v11");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v12, v27, v28" ::: "v12");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v13, v27, v28" ::: "v13");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v14, v27, v28" ::: "v14");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v15, v27, v28" ::: "v15");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v16, v27, v28" ::: "v16");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v17, v27, v28" ::: "v17");
                                                    asm volatile("vle32.v v27, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v27", "memory");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v18, v27, v28" ::: "v18");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v19, v27, v28" ::: "v19");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v20, v27, v28" ::: "v20");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v21, v27, v28" ::: "v21");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v22, v27, v28" ::: "v22");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v23, v27, v28" ::: "v23");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v24, v27, v28" ::: "v24");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 1]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v25, v27, v28" ::: "v25");
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 2]) : "v28", "memory");
                                                    asm volatile("vfmacc.vv v26, v27, v28" ::: "v26");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v27, zero" ::: "v27");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v0, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v1, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v2, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v3, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v4, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 1][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v5, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 1][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v6, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v7, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 2][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v8, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k][c + 2][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v9, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v10, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v11, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v12, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v13, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 1][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v14, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 1][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v15, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v16, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 2][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v17, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 1][c + 2][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v18, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v19, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v20, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v21, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v22, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 1][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v23, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 1][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v24, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v25, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 2][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v26, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            dW[k + 2][c + 2][r][s + 2] += partial;
                                        }
                                    }
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                for (int r = 0; r < 3; r += 1) {
                                    for (int s = 0; s < 3; s += 3) {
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
                                                    asm volatile("vle32.v v9, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v9", "memory");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v0, v9, v10" ::: "v0");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v1, v9, v10" ::: "v1");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v2, v9, v10" ::: "v2");
                                                    asm volatile("vle32.v v9, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v9", "memory");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v3, v9, v10" ::: "v3");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v4, v9, v10" ::: "v4");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v5, v9, v10" ::: "v5");
                                                    asm volatile("vle32.v v9, (%0)"
                                                                 :: "r"(&dO[n][k + 2][h][w]) : "v9", "memory");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v6, v9, v10" ::: "v6");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v7, v9, v10" ::: "v7");
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v10", "memory");
                                                    asm volatile("vfmacc.vv v8, v9, v10" ::: "v8");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v9, zero" ::: "v9");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v0, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v1, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v2, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v3, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v4, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 1][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v5, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 1][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v6, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 2][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v7, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 2][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v10, v8, v9\n\t"
                                                         "vfmv.f.s %0, v10" : "=f"(partial) :: "v10");
                                            dW[k + 2][c][r][s + 2] += partial;
                                        }
                                    }
                                }
                            }
                        }
                        {
                            const int k = 32 * k_tile + 30;
                            for (int c = 16 * c_tile; c < 16 * c_tile + 15; c += 3) {
                                for (int r = 0; r < 3; r += 1) {
                                    for (int s = 0; s < 3; s += 3) {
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
                                                    asm volatile("vle32.v v18, (%0)"
                                                                 :: "r"(&dO[n][k][h][w]) : "v18", "memory");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v0, v18, v19" ::: "v0");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v1, v18, v19" ::: "v1");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v2, v18, v19" ::: "v2");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v3, v18, v19" ::: "v3");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v4, v18, v19" ::: "v4");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v5, v18, v19" ::: "v5");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v6, v18, v19" ::: "v6");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v7, v18, v19" ::: "v7");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v8, v18, v19" ::: "v8");
                                                    asm volatile("vle32.v v18, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v18", "memory");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v9, v18, v19" ::: "v9");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v10, v18, v19" ::: "v10");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v11, v18, v19" ::: "v11");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v12, v18, v19" ::: "v12");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v13, v18, v19" ::: "v13");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v14, v18, v19" ::: "v14");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v15, v18, v19" ::: "v15");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 1]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v16, v18, v19" ::: "v16");
                                                    asm volatile("vle32.v v19, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s + 2]) : "v19", "memory");
                                                    asm volatile("vfmacc.vv v17, v18, v19" ::: "v17");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(reduce_vl));
                                        asm volatile("vmv.s.x v18, zero" ::: "v18");
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v0, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v1, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v2, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v3, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v4, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 1][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v5, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 1][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v6, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v7, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 2][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v8, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k][c + 2][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v9, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v10, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v11, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v12, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 1][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v13, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 1][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v14, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 1][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v15, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 2][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v16, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 2][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v19, v17, v18\n\t"
                                                         "vfmv.f.s %0, v19" : "=f"(partial) :: "v19");
                                            dW[k + 1][c + 2][r][s + 2] += partial;
                                        }
                                    }
                                }
                            }
                            {
                                const int c = 16 * c_tile + 15;
                                for (int r = 0; r < 3; r += 1) {
                                    for (int s = 0; s < 3; s += 3) {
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
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v1, v6, v7" ::: "v1");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v2, v6, v7" ::: "v2");
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][k + 1][h][w]) : "v6", "memory");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v3, v6, v7" ::: "v3");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 1]) : "v7", "memory");
                                                    asm volatile("vfmacc.vv v4, v6, v7" ::: "v4");
                                                    asm volatile("vle32.v v7, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s + 2]) : "v7", "memory");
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
                                            dW[k][c][r][s + 2] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v3, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 1][c][r][s] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v4, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 1][c][r][s + 1] += partial;
                                        }
                                        {
                                            float partial;
                                            asm volatile("vfredusum.vs v7, v5, v6\n\t"
                                                         "vfmv.f.s %0, v7" : "=f"(partial) :: "v7");
                                            dW[k + 1][c][r][s + 2] += partial;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
