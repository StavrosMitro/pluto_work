/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=4, factors=(2, 1, 3, 1).
 * Peak physical vector registers=32.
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
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(full_vl) : "r"((size_t)64));

    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c) {
                    size_t avl = 64;
                    while (avl > 0) {
                        const size_t k = 64 - avl;
                        const size_t vl = full_vl;
                        asm volatile(
                            "vmv.v.i v0, 0\n\t"
                            "vse32.v v0, (%[output])"
                            :
                            : [output] "r"(&dW[r][s][c][k])
                            : "v0", "v1", "v2", "v3", "memory");
                        avl -= vl;
                    }
                }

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
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 64 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v4", "v5", "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dW[r][s][c + 2][k]) : "v8", "v9", "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dW[r + 1][s][c][k]) : "v12", "v13", "v14", "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 1][k]) : "v16", "v17", "v18", "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 2][k]) : "v20", "v21", "v22", "v23", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                 t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                const int h = t13 - 15 * n;
                                                const int w = t14 - 15 * n - 15 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 15 * n + 15 * t13 + 15);
                                                asm volatile("vle32.v v24, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v24", "v25", "v26", "v27", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v24"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1", "v2", "v3");
                                                if (paired) {
                                                    asm volatile("vle32.v v28, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v28", "v29", "v30", "v31", "memory");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v24"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v24"
                                                             :: "f"(I[n][h + r][w + s][c + 2]) : "v8", "v9", "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v24"
                                                             :: "f"(I[n][h + r + 1][w + s][c]) : "v12", "v13", "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v24"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16", "v17", "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v24"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v20", "v21", "v22", "v23");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v28"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1", "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v28"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 2]) : "v8", "v9", "v10", "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v28"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c]) : "v12", "v13", "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 1]) : "v16", "v17", "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v28"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 2]) : "v20", "v21", "v22", "v23");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 64;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 64 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v4", "v5", "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dW[r + 1][s][c][k]) : "v8", "v9", "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 1][k]) : "v12", "v13", "v14", "v15", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                 t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                const int h = t13 - 15 * n;
                                                const int w = t14 - 15 * n - 15 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 15 * n + 15 * t13 + 15);
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v16", "v17", "v18", "v19", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v16"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1", "v2", "v3");
                                                if (paired) {
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v20", "v21", "v22", "v23", "memory");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v16"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v16"
                                                             :: "f"(I[n][h + r + 1][w + s][c]) : "v8", "v9", "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v16"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v12", "v13", "v14", "v15");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1", "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c]) : "v8", "v9", "v10", "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 1]) : "v12", "v13", "v14", "v15");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                    {
                        const int r = 2;
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 64;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 64 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v4", "v5", "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dW[r][s][c + 2][k]) : "v8", "v9", "v10", "v11", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                 t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                const int h = t13 - 15 * n;
                                                const int w = t14 - 15 * n - 15 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 15 * n + 15 * t13 + 15);
                                                asm volatile("vle32.v v12, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v12", "v13", "v14", "v15", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1", "v2", "v3");
                                                if (paired) {
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v16", "v17", "v18", "v19", "memory");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v12"
                                                             :: "f"(I[n][h + r][w + s][c + 2]) : "v8", "v9", "v10", "v11");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1", "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 2]) : "v8", "v9", "v10", "v11");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 64;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 64 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v4", "v5", "v6", "v7", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                 t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                const int h = t13 - 15 * n;
                                                const int w = t14 - 15 * n - 15 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 15 * n + 15 * t13 + 15);
                                                asm volatile("vle32.v v8, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v8", "v9", "v10", "v11", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v8"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1", "v2", "v3");
                                                if (paired) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v12", "v13", "v14", "v15", "memory");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v8"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1", "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v4", "v5", "v6", "v7");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                }
}
