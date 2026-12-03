/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=2, factors=(2, 1, 7, 1).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, with output lanes along k. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][34][34][32];
float dW[3][3][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(full_vl) : "r"((size_t)32));

    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t k = 32 - avl;
                    const size_t vl = full_vl;
                    asm volatile(
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [output] "r"(&dW[r][s][c][k])
                        : "v0", "v1", "memory");
                    avl -= vl;
                }
            }

    for (int c_tile = 0; c_tile < 4; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 31 * t6; t7 <= 31 * t6 + 31; ++t7)
                for (int t8 = max(31 * t6 + 31 * t7, 32 * t7 - 2); t8 <= min(min(992 * t6 + 992, 32 * t7 + 31), 31 * t6 + 31 * t7 + 60); ++t8) {
                    const int n_lo = max(max(max(ceild(16 * t7 - 31, 31), ceild(-496 * t7 + 16 * t8 - 496, 31)),
                                             ceild(t8 - 62, 62)), 16 * t6);
                    const int n_hi = min(min(floord(-496 * t7 + 16 * t8 + 15, 31), floord(t8, 62)), 16 * t6 + 15);
                    for (int r = 0; r < 2; r += 2) {
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 7; c += 7) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dW[r][s][c + 3][k]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dW[r][s][c + 4][k]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dW[r][s][c + 5][k]) : "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dW[r][s][c + 6][k]) : "v12", "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&dW[r + 1][s][c][k]) : "v14", "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 1][k]) : "v16", "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 2][k]) : "v18", "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 3][k]) : "v20", "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 4][k]) : "v22", "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 5][k]) : "v24", "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&dW[r + 1][s][c + 6][k]) : "v26", "v27", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                 t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); t14 += 2) {
                                                const int h = t13 - 31 * n;
                                                const int w = t14 - 31 * n - 31 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 31 * n + 31 * t13 + 31);
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v28", "v29", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                if (paired) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v30", "v31", "memory");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 6]) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c]) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 5]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v28"
                                                             :: "f"(I[n][h + r + 1][w + s][c + 6]) : "v26", "v27");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 2]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 3]) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 4]) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 5]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 6]) : "v12", "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c]) : "v14", "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 1]) : "v16", "v17");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 2]) : "v18", "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 3]) : "v20", "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 4]) : "v22", "v23");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 5]) : "v24", "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c + 6]) : "v26", "v27");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c + 5][k]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c + 6][k]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&dW[r + 1][s][c + 3][k]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&dW[r + 1][s][c + 4][k]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&dW[r + 1][s][c + 5][k]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&dW[r + 1][s][c + 6][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int c = 8 * c_tile + 7;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dW[r + 1][s][c][k]) : "v2", "v3", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                 t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); t14 += 2) {
                                                const int h = t13 - 31 * n;
                                                const int w = t14 - 31 * n - 31 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 31 * n + 31 * t13 + 31);
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v4", "v5", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                if (paired) {
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v6", "v7", "memory");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                             :: "f"(I[n][h + r + 1][w + s][c]) : "v2", "v3");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(I[n][h + r + 1][w + 1 + s][c]) : "v2", "v3");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                    {
                        const int r = 2;
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 7; c += 7) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&dW[r][s][c + 1][k]) : "v2", "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&dW[r][s][c + 2][k]) : "v4", "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&dW[r][s][c + 3][k]) : "v6", "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&dW[r][s][c + 4][k]) : "v8", "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&dW[r][s][c + 5][k]) : "v10", "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&dW[r][s][c + 6][k]) : "v12", "v13", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                 t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); t14 += 2) {
                                                const int h = t13 - 31 * n;
                                                const int w = t14 - 31 * n - 31 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 31 * n + 31 * t13 + 31);
                                                asm volatile("vle32.v v14, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v14", "v15", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                if (paired) {
                                                    asm volatile("vle32.v v16, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v16", "v17", "memory");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 2]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 3]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 4]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 5]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v14"
                                                             :: "f"(I[n][h + r][w + s][c + 6]) : "v12", "v13");
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v2", "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 2]) : "v4", "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 3]) : "v6", "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 4]) : "v8", "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 5]) : "v10", "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c + 6]) : "v12", "v13");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c + 5][k]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c + 6][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int c = 8 * c_tile + 7;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t k = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&dW[r][s][c][k]) : "v0", "v1", "memory");
                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                 t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); t14 += 2) {
                                                const int h = t13 - 31 * n;
                                                const int w = t14 - 31 * n - 31 * t13;
                                                const int paired = t14 < min(16 * t8 + 15, 31 * n + 31 * t13 + 31);
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&dO[n][h][w][k]) : "v2", "v3", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                                if (paired) {
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][h][w + 1][k]) : "v4", "v5", "memory");
                                                }
                                                if (paired) {
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(I[n][h + r][w + 1 + s][c]) : "v0", "v1");
                                                }
                                            }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                }
}
