/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(1, 16, 1, 1, 1).
 * Peak physical vector registers=19.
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
    asm volatile("vsetvli %0, zero, e32, m1, tu, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t reduce_vl = min(vlmax, 16u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 15 * t5; t6 <= min(20, 15 * t5 + 15); ++t6)
                    for (int t7 = max(240 * t5, 16 * t6 - 1);
                         t7 <= min(min(320, 240 * t5 + 240), 16 * t6 + 15); ++t7) {
                        const int n_lo = max(ceild(t7 - 10, 10), 24 * t5);
                        const int n_hi = min(min(31, floord(t7, 10)), 24 * t5 + 23);
                        for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 16; c += 16) {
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
                                                    {
                                                        const size_t vl = min(reduce_vl, avl);
                                                        if (active_vl != vl) {
                                                            asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                            active_vl = vl;
                                                        }
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v16", "memory");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v0, v17, v16" ::: "v0");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v1, v18, v16" ::: "v1");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v2, v17, v16" ::: "v2");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v3, v18, v16" ::: "v3");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v4, v17, v16" ::: "v4");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v5, v18, v16" ::: "v5");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v6, v17, v16" ::: "v6");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 7][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v7, v18, v16" ::: "v7");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 8][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v8, v17, v16" ::: "v8");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 9][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v9, v18, v16" ::: "v9");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 10][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v10, v17, v16" ::: "v10");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 11][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v11, v18, v16" ::: "v11");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 12][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v12, v17, v16" ::: "v12");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 13][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v13, v18, v16" ::: "v13");
                                                        asm volatile("vle32.v v17, (%0)"
                                                                     :: "r"(&I[n][c + 14][h + r][w + s]) : "v17", "memory");
                                                        asm volatile("vfmacc.vv v14, v17, v16" ::: "v14");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&I[n][c + 15][h + r][w + s]) : "v18", "memory");
                                                        asm volatile("vfmacc.vv v15, v18, v16" ::: "v15");
                                                        w += (int)vl;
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
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v2, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 2][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v3, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 3][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v4, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 4][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v5, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 5][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v6, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 6][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v7, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 7][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v8, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 8][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v9, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 9][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v10, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 10][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v11, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 11][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v12, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 12][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v13, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 13][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v14, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 14][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v17, v15, v16\n\t"
                                                         "vfmv.f.s %0, v17" : "=f"(partial) :: "v17");
                                            sum = partial;
                                            dW[k][c + 15][r][s] += sum;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
