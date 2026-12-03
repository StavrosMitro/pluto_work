/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=2, factors=(2, 1, 3, 2), peak vector registers=26.
 */
/* Handwritten RVV lowering of tiled.c, with output lanes along k. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][18][18][64];
float dW[3][3][64][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c) {
                    size_t avl = 64;
                    while (avl > 0) {
                        const size_t k = 64 - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m2, ta, ma\n\t"
                            "vmv.v.i v0, 0\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [output] "r"(&dW[r][s][c][k])
                            : "v0", "v1", "memory");
                        avl -= vl;
                    }
                }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(vlmax));

    for (int c_tile = 0; c_tile < 8; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 15 * t6; t7 <= 15 * t6 + 15; ++t7)
                for (int t8 = max(240 * t6, 16 * t7 - 1); t8 <= min(240 * t6 + 240, 16 * t7 + 15); ++t8) {
                    const int n_lo = max(max(ceild(16 * t7 - 15, 15), ceild(t8 - 15, 15)), 16 * t6);
                    const int n_hi = min(floord(t8, 15), 16 * t6 + 15);
                    for (int r = 0; r < 2; r += 2) {
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v6", "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v10", "v11", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v12", "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v14", "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v16", "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v18", "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v20", "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "v22", "v23", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v24", "v25", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v10", "v11");
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v24", "v25", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12", "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v14", "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v16", "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v18", "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v22", "v23");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v24", "v25", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12", "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v14", "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v16", "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v18", "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v20", "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v22", "v23");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v24", "v25", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v10", "v11");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v6", "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v10", "v11", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v12", "v13", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v10", "v11");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v6", "v7", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v10", "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v12", "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v14", "v15", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v16", "v17", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6", "v7");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v16", "v17", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v10", "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v12", "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v14", "v15");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v16", "v17", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v10", "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v12", "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v14", "v15");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v16", "v17", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6", "v7");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v6", "v7", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v8", "v9", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6", "v7");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int r = 2;
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v6", "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v8", "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v10", "v11", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "v13", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "v13", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v10", "v11");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "v13", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6", "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v8", "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v10", "v11");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "v13", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v6", "v7", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v4", "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v6", "v7", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "v9", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "v9", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v6", "v7");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "v9", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4", "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v6", "v7");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "v9", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v4", "v5", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                }
}
