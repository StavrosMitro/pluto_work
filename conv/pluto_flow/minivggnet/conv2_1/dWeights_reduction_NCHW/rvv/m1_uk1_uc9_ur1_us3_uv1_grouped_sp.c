/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=grouped_sp, LMUL=1, factors=(1, 9, 1, 3, 1).
 * Peak physical vector registers=30.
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
                            for (int c = 16 * c_tile; c < 16 * c_tile + 9; c += 9) {
                                for (int r = 0; r < 3; r += 1) {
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
                                                    {
                                                        const size_t vl = min(reduce_vl, avl);
                                                        if (active_vl != vl) {
                                                            asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(vl));
                                                            active_vl = vl;
                                                        }
                                                        asm volatile("vle32.v v27, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v27", "memory");
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v28", "memory");
                                                        asm volatile("vfmacc.vv v0, v28, v27" ::: "v0");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v1, v28, v27" ::: "v1");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 2 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v2, v28, v27" ::: "v2");
                                                        asm volatile("vfmacc.vv v3, v29, v27" ::: "v3");
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v28", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v4, v29, v27" ::: "v4");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 2 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v5, v29, v27" ::: "v5");
                                                        asm volatile("vfmacc.vv v6, v28, v27" ::: "v6");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 1 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v7, v28, v27" ::: "v7");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 2 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v8, v28, v27" ::: "v8");
                                                        asm volatile("vfmacc.vv v9, v29, v27" ::: "v9");
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v28", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v10, v29, v27" ::: "v10");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 2 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v11, v29, v27" ::: "v11");
                                                        asm volatile("vfmacc.vv v12, v28, v27" ::: "v12");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 1 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v13, v28, v27" ::: "v13");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 2 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v14, v28, v27" ::: "v14");
                                                        asm volatile("vfmacc.vv v15, v29, v27" ::: "v15");
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v28", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v16, v29, v27" ::: "v16");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 2 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v17, v29, v27" ::: "v17");
                                                        asm volatile("vfmacc.vv v18, v28, v27" ::: "v18");
                                                        asm volatile("vle32.v v29, (%0)"
                                                                     :: "r"(&I[n][c + 7][h + r][w + s]) : "v29", "memory");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 1 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v19, v28, v27" ::: "v19");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 2 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v20, v28, v27" ::: "v20");
                                                        asm volatile("vfmacc.vv v21, v29, v27" ::: "v21");
                                                        asm volatile("vle32.v v28, (%0)"
                                                                     :: "r"(&I[n][c + 8][h + r][w + s]) : "v28", "memory");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 7][h + r][w + s + 1 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v22, v29, v27" ::: "v22");
                                                        asm volatile("vfslide1down.vf v29, v29, %0"
                                                                     :: "f"(I[n][c + 7][h + r][w + s + 2 + vl - 1]) : "v29");
                                                        asm volatile("vfmacc.vv v23, v29, v27" ::: "v23");
                                                        asm volatile("vfmacc.vv v24, v28, v27" ::: "v24");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 8][h + r][w + s + 1 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v25, v28, v27" ::: "v25");
                                                        asm volatile("vfslide1down.vf v28, v28, %0"
                                                                     :: "f"(I[n][c + 8][h + r][w + s + 2 + vl - 1]) : "v28");
                                                        asm volatile("vfmacc.vv v26, v28, v27" ::: "v26");
                                                        w += (int)vl;
                                                        avl -= vl;
                                                    }
                                                }
                                            }
                                        if (active_vl != reduce_vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                            active_vl = reduce_vl;
                                        }
                                        asm volatile("vmv.s.x v27, zero" ::: "v27");
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v0, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v1, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v2, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v3, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v4, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v5, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v6, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 2][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v7, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 2][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v8, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 2][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v9, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 3][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v10, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 3][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v11, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 3][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v12, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 4][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v13, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 4][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v14, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 4][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v15, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 5][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v16, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 5][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v17, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 5][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v18, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 6][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v19, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 6][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v20, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 6][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v21, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 7][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v22, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 7][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v23, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 7][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v24, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 8][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v25, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 8][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v28, v26, v27\n\t"
                                                         "vfmv.f.s %0, v28" : "=f"(partial) :: "v28");
                                            sum = partial;
                                            dW[k][c + 8][r][s + 2] += sum;
                                        }
                                    }
                                }
                            }
                            {
                                const int c = 16 * c_tile + 9;
                                for (int r = 0; r < 3; r += 1) {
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
                                        asm volatile("vmv.v.i v18, 0" ::: "v18");
                                        asm volatile("vmv.v.i v19, 0" ::: "v19");
                                        asm volatile("vmv.v.i v20, 0" ::: "v20");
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
                                                        asm volatile("vle32.v v21, (%0)"
                                                                     :: "r"(&dO[n][k][h][w]) : "v21", "memory");
                                                        asm volatile("vle32.v v22, (%0)"
                                                                     :: "r"(&I[n][c][h + r][w + s]) : "v22", "memory");
                                                        asm volatile("vfmacc.vv v0, v22, v21" ::: "v0");
                                                        asm volatile("vle32.v v23, (%0)"
                                                                     :: "r"(&I[n][c + 1][h + r][w + s]) : "v23", "memory");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 1 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v1, v22, v21" ::: "v1");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c][h + r][w + s + 2 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v2, v22, v21" ::: "v2");
                                                        asm volatile("vfmacc.vv v3, v23, v21" ::: "v3");
                                                        asm volatile("vle32.v v22, (%0)"
                                                                     :: "r"(&I[n][c + 2][h + r][w + s]) : "v22", "memory");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 1 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v4, v23, v21" ::: "v4");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + s + 2 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v5, v23, v21" ::: "v5");
                                                        asm volatile("vfmacc.vv v6, v22, v21" ::: "v6");
                                                        asm volatile("vle32.v v23, (%0)"
                                                                     :: "r"(&I[n][c + 3][h + r][w + s]) : "v23", "memory");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 1 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v7, v22, v21" ::: "v7");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + s + 2 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v8, v22, v21" ::: "v8");
                                                        asm volatile("vfmacc.vv v9, v23, v21" ::: "v9");
                                                        asm volatile("vle32.v v22, (%0)"
                                                                     :: "r"(&I[n][c + 4][h + r][w + s]) : "v22", "memory");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 1 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v10, v23, v21" ::: "v10");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 3][h + r][w + s + 2 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v11, v23, v21" ::: "v11");
                                                        asm volatile("vfmacc.vv v12, v22, v21" ::: "v12");
                                                        asm volatile("vle32.v v23, (%0)"
                                                                     :: "r"(&I[n][c + 5][h + r][w + s]) : "v23", "memory");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 1 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v13, v22, v21" ::: "v13");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 4][h + r][w + s + 2 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v14, v22, v21" ::: "v14");
                                                        asm volatile("vfmacc.vv v15, v23, v21" ::: "v15");
                                                        asm volatile("vle32.v v22, (%0)"
                                                                     :: "r"(&I[n][c + 6][h + r][w + s]) : "v22", "memory");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 1 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v16, v23, v21" ::: "v16");
                                                        asm volatile("vfslide1down.vf v23, v23, %0"
                                                                     :: "f"(I[n][c + 5][h + r][w + s + 2 + vl - 1]) : "v23");
                                                        asm volatile("vfmacc.vv v17, v23, v21" ::: "v17");
                                                        asm volatile("vfmacc.vv v18, v22, v21" ::: "v18");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 1 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v19, v22, v21" ::: "v19");
                                                        asm volatile("vfslide1down.vf v22, v22, %0"
                                                                     :: "f"(I[n][c + 6][h + r][w + s + 2 + vl - 1]) : "v22");
                                                        asm volatile("vfmacc.vv v20, v22, v21" ::: "v20");
                                                        w += (int)vl;
                                                        avl -= vl;
                                                    }
                                                }
                                            }
                                        if (active_vl != reduce_vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, tu, ma" :: "r"(reduce_vl));
                                            active_vl = reduce_vl;
                                        }
                                        asm volatile("vmv.s.x v21, zero" ::: "v21");
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v0, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v1, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v2, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v3, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 1][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v4, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v5, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 1][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v6, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 2][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v7, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 2][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v8, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 2][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v9, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 3][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v10, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 3][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v11, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 3][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v12, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 4][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v13, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 4][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v14, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 4][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v15, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 5][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v16, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 5][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v17, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 5][r][s + 2] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v18, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 6][r][s] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v19, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 6][r][s + 1] += sum;
                                        }
                                        {
                                            float sum;
                                            float partial;
                                            asm volatile("vfredusum.vs v22, v20, v21\n\t"
                                                         "vfmv.f.s %0, v22" : "=f"(partial) :: "v22");
                                            sum = partial;
                                            dW[k][c + 6][r][s + 2] += sum;
                                        }
                                    }
                                }
                            }
                        }
                    }
}
