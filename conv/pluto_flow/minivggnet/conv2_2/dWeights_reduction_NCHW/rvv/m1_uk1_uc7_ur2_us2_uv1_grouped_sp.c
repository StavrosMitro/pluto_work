/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(1, 7, 2, 2, 1).
 * Peak physical vector registers=31.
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
    asm volatile("vsetvli %0, zero, e32, m1, tu, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t reduce_vl = min(vlmax, 16u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 3; ++c_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 15 * t5; t6 <= min(20, 15 * t5 + 15); ++t6)
                    for (int t7 = max(240 * t5, 16 * t6 - 1);
                         t7 <= min(min(320, 240 * t5 + 240), 16 * t6 + 15); ++t7) {
                        const int n_lo = max(ceild(t7 - 10, 10), 24 * t5);
                        const int n_hi = min(min(31, floord(t7, 10)), 24 * t5 + 23);
                        for (int k = 32 * k_tile; k < 32 * k_tile + 32; k += 1) {
                            for (int c = 16 * c_tile; c < 16 * c_tile + 14; c += 7) {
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
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v28", "memory");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfmacc.vv v0, v29, v28" ::: "v0");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v1, v29, v28" ::: "v1");
                                                        asm volatile("vfmacc.vv v2, v30, v28" ::: "v2");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v3, v30, v28" ::: "v3");
                                                        asm volatile("vfmacc.vv v4, v29, v28" ::: "v4");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v5, v29, v28" ::: "v5");
                                                        asm volatile("vfmacc.vv v6, v30, v28" ::: "v6");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v7, v30, v28" ::: "v7");
                                                        asm volatile("vfmacc.vv v8, v29, v28" ::: "v8");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v9, v29, v28" ::: "v9");
                                                        asm volatile("vfmacc.vv v10, v30, v28" ::: "v10");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 2][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v11, v30, v28" ::: "v11");
                                                        asm volatile("vfmacc.vv v12, v29, v28" ::: "v12");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v13, v29, v28" ::: "v13");
                                                        asm volatile("vfmacc.vv v14, v30, v28" ::: "v14");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 3][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v15, v30, v28" ::: "v15");
                                                        asm volatile("vfmacc.vv v16, v29, v28" ::: "v16");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v17, v29, v28" ::: "v17");
                                                        asm volatile("vfmacc.vv v18, v30, v28" ::: "v18");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 4][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v19, v30, v28" ::: "v19");
                                                        asm volatile("vfmacc.vv v20, v29, v28" ::: "v20");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v21, v29, v28" ::: "v21");
                                                        asm volatile("vfmacc.vv v22, v30, v28" ::: "v22");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 5][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v23, v30, v28" ::: "v23");
                                                        asm volatile("vfmacc.vv v24, v29, v28" ::: "v24");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r + 1][w + s]) : "v30", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v25, v29, v28" ::: "v25");
                                                        asm volatile("vfmacc.vv v26, v30, v28" ::: "v26");
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c + 6][h + r + 1][w + s + 1 + vl - 1]) : "v30");
                                                        asm volatile("vfmacc.vv v27, v30, v28" ::: "v27");
                                                        w += (int)vl;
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
                                                        asm volatile("vle32.v v14, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v14", "memory");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v1, v16, v14" ::: "v1");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v2, v15, v14" ::: "v2");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v5, v16, v14" ::: "v5");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v6, v15, v14" ::: "v6");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v9, v16, v14" ::: "v9");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v10, v15, v14" ::: "v10");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r + 1][w + s]) : "v16", "memory");
                                                        asm volatile("vfmacc.vv v13, v16, v14" ::: "v13");
                                                        w += (int)vl;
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
                                                        asm volatile("vle32.v v14, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v14", "memory");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfmacc.vv v0, v15, v14" ::: "v0");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v16", "memory");
                                                        asm volatile("vfslide1down.vf v15, v15, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v15");
                                                        asm volatile("vfmacc.vv v1, v15, v14" ::: "v1");
                                                        asm volatile("vfmacc.vv v2, v16, v14" ::: "v2");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfslide1down.vf v16, v16, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v16");
                                                        asm volatile("vfmacc.vv v3, v16, v14" ::: "v3");
                                                        asm volatile("vfmacc.vv v4, v15, v14" ::: "v4");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v16", "memory");
                                                        asm volatile("vfslide1down.vf v15, v15, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 1 + vl - 1]) : "v15");
                                                        asm volatile("vfmacc.vv v5, v15, v14" ::: "v5");
                                                        asm volatile("vfmacc.vv v6, v16, v14" ::: "v6");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfslide1down.vf v16, v16, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 1 + vl - 1]) : "v16");
                                                        asm volatile("vfmacc.vv v7, v16, v14" ::: "v7");
                                                        asm volatile("vfmacc.vv v8, v15, v14" ::: "v8");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v16", "memory");
                                                        asm volatile("vfslide1down.vf v15, v15, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 1 + vl - 1]) : "v15");
                                                        asm volatile("vfmacc.vv v9, v15, v14" ::: "v9");
                                                        asm volatile("vfmacc.vv v10, v16, v14" ::: "v10");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v15", "memory");
                                                        asm volatile("vfslide1down.vf v16, v16, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 1 + vl - 1]) : "v16");
                                                        asm volatile("vfmacc.vv v11, v16, v14" ::: "v11");
                                                        asm volatile("vfmacc.vv v12, v15, v14" ::: "v12");
                                                        asm volatile("vfslide1down.vf v15, v15, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 1 + vl - 1]) : "v15");
                                                        asm volatile("vfmacc.vv v13, v15, v14" ::: "v13");
                                                        w += (int)vl;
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
                                                        asm volatile("vle32.v v7, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v7", "memory");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v8", "memory");
                                                        asm volatile("vfmacc.vv v0, v8, v7" ::: "v0");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                                        asm volatile("vfmacc.vv v1, v9, v7" ::: "v1");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v8", "memory");
                                                        asm volatile("vfmacc.vv v2, v8, v7" ::: "v2");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v9", "memory");
                                                        asm volatile("vfmacc.vv v3, v9, v7" ::: "v3");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v8", "memory");
                                                        asm volatile("vfmacc.vv v4, v8, v7" ::: "v4");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v9", "memory");
                                                        asm volatile("vfmacc.vv v5, v9, v7" ::: "v5");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v8", "memory");
                                                        asm volatile("vfmacc.vv v6, v8, v7" ::: "v6");
                                                        w += (int)vl;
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
                                const int c = 16 * c_tile + 14;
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
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v8", "memory");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                                        asm volatile("vfmacc.vv v0, v9, v8" ::: "v0");
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&I[n][c][h + r + 1][w + s]) : "v10", "memory");
                                                        asm volatile("vfslide1down.vf v9, v9, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v9");
                                                        asm volatile("vfmacc.vv v1, v9, v8" ::: "v1");
                                                        asm volatile("vfmacc.vv v2, v10, v8" ::: "v2");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v9", "memory");
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + s + 1 + vl - 1]) : "v10");
                                                        asm volatile("vfmacc.vv v3, v10, v8" ::: "v3");
                                                        asm volatile("vfmacc.vv v4, v9, v8" ::: "v4");
                                                        asm volatile("vle32.v v10, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v10", "memory");
                                                        asm volatile("vfslide1down.vf v9, v9, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v9");
                                                        asm volatile("vfmacc.vv v5, v9, v8" ::: "v5");
                                                        asm volatile("vfmacc.vv v6, v10, v8" ::: "v6");
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + s + 1 + vl - 1]) : "v10");
                                                        asm volatile("vfmacc.vv v7, v10, v8" ::: "v7");
                                                        w += (int)vl;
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
                                            dW[k][c][r + 1][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v9, v3, v8\n\t"
                                                         "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                            sum = partial;
                                            dW[k][c][r + 1][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v9, v4, v8\n\t"
                                                         "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v9, v5, v8\n\t"
                                                         "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v9, v6, v8\n\t"
                                                         "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                            sum = partial;
                                            dW[k][c + 1][r + 1][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v9, v7, v8\n\t"
                                                         "vfmv.f.s %0, v9" : "=f"(partial) :: "v9");
                                            sum = partial;
                                            dW[k][c + 1][r + 1][s + 1] += sum;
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
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v4", "memory");
                                                        asm volatile("vle32.v v5, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                                        asm volatile("vfmacc.vv v0, v5, v4" ::: "v0");
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&I[n][c][h + r + 1][w + s]) : "v6", "memory");
                                                        asm volatile("vfmacc.vv v1, v6, v4" ::: "v1");
                                                        asm volatile("vle32.v v5, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v5", "memory");
                                                        asm volatile("vfmacc.vv v2, v5, v4" ::: "v2");
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v6", "memory");
                                                        asm volatile("vfmacc.vv v3, v6, v4" ::: "v3");
                                                        w += (int)vl;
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
                                            dW[k][c][r + 1][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            sum = partial;
                                            dW[k][c + 1][r + 1][s] += sum;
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
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v4", "memory");
                                                        asm volatile("vle32.v v5, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v5", "memory");
                                                        asm volatile("vfmacc.vv v0, v5, v4" ::: "v0");
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v6", "memory");
                                                        asm volatile("vfslide1down.vf v5, v5, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v5");
                                                        asm volatile("vfmacc.vv v1, v5, v4" ::: "v1");
                                                        asm volatile("vfmacc.vv v2, v6, v4" ::: "v2");
                                                        asm volatile("vfslide1down.vf v6, v6, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v6");
                                                        asm volatile("vfmacc.vv v3, v6, v4" ::: "v3");
                                                        w += (int)vl;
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
                                            dW[k][c][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v2, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v5, v3, v4\n\t"
                                                         "vfmv.f.s %0, v5" : "=f"(partial) :: "v5");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 1] += sum;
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
                                                        asm volatile("vle32.v v2, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v2", "memory");
                                                        asm volatile("vle32.v v3, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v3", "memory");
                                                        asm volatile("vfmacc.vv v0, v3, v2" ::: "v0");
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v4", "memory");
                                                        asm volatile("vfmacc.vv v1, v4, v2" ::: "v1");
                                                        w += (int)vl;
                                                        avl -= vl;
                                                    }
                                                }
                                            }
                                        if (active_vl != reduce_vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                            active_vl = reduce_vl;
                                        }
                                        asm volatile("vmv.s.x v2, zero" ::: "v2");
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v3, v0, v2\n\t"
                                                         "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                            sum = partial;
                                            dW[k][c][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v3, v1, v2\n\t"
                                                         "vfmv.f.s %0, v3" : "=f"(partial) :: "v3");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
