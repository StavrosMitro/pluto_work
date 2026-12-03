/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=1, factors=(5, 3, 2, 1).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, with output lanes along s. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][18][18];
float dW[64][64][3][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t full_vl = min(vlmax, 3u);

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int c_tile = 0; c_tile < 2; ++c_tile)
            for (int k = 32 * k_tile; k < 32 * k_tile + 32; ++k)
                for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c)
                    for (int r = 0; r < 3; ++r) {
                        size_t avl = 3;
                        while (avl > 0) {
                            const size_t s = 3 - avl;
                            const size_t vl = min(full_vl, avl);
                            if (active_vl != vl) {
                                asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                active_vl = vl;
                            }
                            asm volatile(
                                "vmv.v.i v0, 0\n\t"
                                "vse32.v v0, (%[output])"
                                :
                                : [output] "r"(&dW[k][c][r][s])
                                : "v0", "memory");
                            avl -= vl;
                        }
                    }

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int c_tile = 0; c_tile < 8; ++c_tile)
            for (int t6 = 0; t6 < 4; ++t6)
                for (int t7 = 15 * t6; t7 <= 15 * t6 + 15; ++t7)
                    for (int t8 = max(15 * t6 + 15 * t7, 16 * t7 - 2);
                         t8 <= min(min(240 * t6 + 240, 16 * t7 + 15), 15 * t6 + 15 * t7 + 28); ++t8) {
                        const int n_lo = max(max(max(ceild(8 * t7 - 15, 15), ceild(-120 * t7 + 8 * t8 - 120, 15)),
                                                 ceild(t8 - 30, 30)), 8 * t6);
                        const int n_hi = min(min(floord(-120 * t7 + 8 * t8 + 7, 15), floord(t8, 30)), 8 * t6 + 7);
                        /* Skip empty batch intervals before loading the accumulator. */
                        if (n_lo > n_hi)
                            continue;
                        for (int k = 32 * k_tile; k < 32 * k_tile + 30; k += 5) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                for (int r = 0; r < 2; r += 2) {
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k][c + 2][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 2][c][r + 1][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r][s]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r + 1][s]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[k + 3][c][r + 1][s]) : "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v20", "memory");
                                        asm volatile("vle32.v v21, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r][s]) : "v22", "memory");
                                        asm volatile("vle32.v v23, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r + 1][s]) : "v23", "memory");
                                        asm volatile("vle32.v v24, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v24", "memory");
                                        asm volatile("vle32.v v25, (%0)"
                                                     :: "r"(&dW[k + 4][c][r + 1][s]) : "v25", "memory");
                                        asm volatile("vle32.v v26, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v26", "memory");
                                        asm volatile("vle32.v v27, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "v27", "memory");
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r][s]) : "v28", "memory");
                                        asm volatile("vle32.v v29, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r + 1][s]) : "v29", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_4) : "v12");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_6) : "v18");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v24");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v31"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v6, %0, v31"
                                                                     :: "f"(scalar_3) : "v6");
                                                        asm volatile("vfmacc.vf v12, %0, v31"
                                                                     :: "f"(scalar_5) : "v12");
                                                        asm volatile("vfmacc.vf v18, %0, v31"
                                                                     :: "f"(scalar_7) : "v18");
                                                        asm volatile("vfmacc.vf v24, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v24");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                                 :: "f"(scalar_2) : "v7");
                                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                                 :: "f"(scalar_6) : "v19");
                                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v25");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v31"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v7, %0, v31"
                                                                     :: "f"(scalar_3) : "v7");
                                                        asm volatile("vfmacc.vf v13, %0, v31"
                                                                     :: "f"(scalar_5) : "v13");
                                                        asm volatile("vfmacc.vf v19, %0, v31"
                                                                     :: "f"(scalar_7) : "v19");
                                                        asm volatile("vfmacc.vf v25, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v25");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_2) : "v8");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_4) : "v14");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_6) : "v20");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v26");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v31"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v8, %0, v31"
                                                                     :: "f"(scalar_3) : "v8");
                                                        asm volatile("vfmacc.vf v14, %0, v31"
                                                                     :: "f"(scalar_5) : "v14");
                                                        asm volatile("vfmacc.vf v20, %0, v31"
                                                                     :: "f"(scalar_7) : "v20");
                                                        asm volatile("vfmacc.vf v26, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v26");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                                 :: "f"(scalar_4) : "v15");
                                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                                 :: "f"(scalar_6) : "v21");
                                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v27");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v31"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v9, %0, v31"
                                                                     :: "f"(scalar_3) : "v9");
                                                        asm volatile("vfmacc.vf v15, %0, v31"
                                                                     :: "f"(scalar_5) : "v15");
                                                        asm volatile("vfmacc.vf v21, %0, v31"
                                                                     :: "f"(scalar_7) : "v21");
                                                        asm volatile("vfmacc.vf v27, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v27");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_0) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_2) : "v10");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_6) : "v22");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v28");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v4, %0, v31"
                                                                     :: "f"(scalar_1) : "v4");
                                                        asm volatile("vfmacc.vf v10, %0, v31"
                                                                     :: "f"(scalar_3) : "v10");
                                                        asm volatile("vfmacc.vf v16, %0, v31"
                                                                     :: "f"(scalar_5) : "v16");
                                                        asm volatile("vfmacc.vf v22, %0, v31"
                                                                     :: "f"(scalar_7) : "v22");
                                                        asm volatile("vfmacc.vf v28, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v28");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                                 :: "f"(scalar_0) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 2][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                                 :: "f"(scalar_2) : "v11");
                                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                                 :: "f"(scalar_4) : "v17");
                                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                                 :: "f"(scalar_6) : "v23");
                                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v29");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v5, %0, v31"
                                                                     :: "f"(scalar_1) : "v5");
                                                        asm volatile("vfmacc.vf v11, %0, v31"
                                                                     :: "f"(scalar_3) : "v11");
                                                        asm volatile("vfmacc.vf v17, %0, v31"
                                                                     :: "f"(scalar_5) : "v17");
                                                        asm volatile("vfmacc.vf v23, %0, v31"
                                                                     :: "f"(scalar_7) : "v23");
                                                        asm volatile("vfmacc.vf v29, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v29");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 2][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[k + 2][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[k + 2][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[k + 3][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v21, (%0)" :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dW[k + 3][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v23, (%0)" :: "r"(&dW[k + 3][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v24, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v25, (%0)" :: "r"(&dW[k + 4][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v26, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v27, (%0)" :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v28, (%0)" :: "r"(&dW[k + 4][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v29, (%0)" :: "r"(&dW[k + 4][c + 2][r + 1][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k][c + 2][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 2][c][r + 1][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r][s]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r + 1][s]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[k + 3][c][r + 1][s]) : "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v20", "memory");
                                        asm volatile("vle32.v v21, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r][s]) : "v22", "memory");
                                        asm volatile("vle32.v v23, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r + 1][s]) : "v23", "memory");
                                        asm volatile("vle32.v v24, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v24", "memory");
                                        asm volatile("vle32.v v25, (%0)"
                                                     :: "r"(&dW[k + 4][c][r + 1][s]) : "v25", "memory");
                                        asm volatile("vle32.v v26, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v26", "memory");
                                        asm volatile("vle32.v v27, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "v27", "memory");
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r][s]) : "v28", "memory");
                                        asm volatile("vle32.v v29, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r + 1][s]) : "v29", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(scalar_4) : "v12");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(scalar_6) : "v18");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v24");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v31"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v6, %0, v31"
                                                                     :: "f"(scalar_3) : "v6");
                                                        asm volatile("vfmacc.vf v12, %0, v31"
                                                                     :: "f"(scalar_5) : "v12");
                                                        asm volatile("vfmacc.vf v18, %0, v31"
                                                                     :: "f"(scalar_7) : "v18");
                                                        asm volatile("vfmacc.vf v24, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v24");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                                 :: "f"(scalar_2) : "v7");
                                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                                 :: "f"(scalar_6) : "v19");
                                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v25");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v31"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v7, %0, v31"
                                                                     :: "f"(scalar_3) : "v7");
                                                        asm volatile("vfmacc.vf v13, %0, v31"
                                                                     :: "f"(scalar_5) : "v13");
                                                        asm volatile("vfmacc.vf v19, %0, v31"
                                                                     :: "f"(scalar_7) : "v19");
                                                        asm volatile("vfmacc.vf v25, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v25");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(scalar_2) : "v8");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(scalar_4) : "v14");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(scalar_6) : "v20");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v26");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v31"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v8, %0, v31"
                                                                     :: "f"(scalar_3) : "v8");
                                                        asm volatile("vfmacc.vf v14, %0, v31"
                                                                     :: "f"(scalar_5) : "v14");
                                                        asm volatile("vfmacc.vf v20, %0, v31"
                                                                     :: "f"(scalar_7) : "v20");
                                                        asm volatile("vfmacc.vf v26, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v26");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                                 :: "f"(scalar_4) : "v15");
                                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                                 :: "f"(scalar_6) : "v21");
                                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v27");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v31"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v9, %0, v31"
                                                                     :: "f"(scalar_3) : "v9");
                                                        asm volatile("vfmacc.vf v15, %0, v31"
                                                                     :: "f"(scalar_5) : "v15");
                                                        asm volatile("vfmacc.vf v21, %0, v31"
                                                                     :: "f"(scalar_7) : "v21");
                                                        asm volatile("vfmacc.vf v27, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v27");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(scalar_0) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(scalar_2) : "v10");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(scalar_6) : "v22");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v28");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v4, %0, v31"
                                                                     :: "f"(scalar_1) : "v4");
                                                        asm volatile("vfmacc.vf v10, %0, v31"
                                                                     :: "f"(scalar_3) : "v10");
                                                        asm volatile("vfmacc.vf v16, %0, v31"
                                                                     :: "f"(scalar_5) : "v16");
                                                        asm volatile("vfmacc.vf v22, %0, v31"
                                                                     :: "f"(scalar_7) : "v22");
                                                        asm volatile("vfmacc.vf v28, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v28");
                                                    }
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                                 :: "f"(scalar_0) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v31, v30, %0"
                                                                     :: "f"(I[n][c + 2][h + r + 1][w + vl + s]) : "v31");
                                                    }
                                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                                 :: "f"(scalar_2) : "v11");
                                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                                 :: "f"(scalar_4) : "v17");
                                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                                 :: "f"(scalar_6) : "v23");
                                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v29");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v5, %0, v31"
                                                                     :: "f"(scalar_1) : "v5");
                                                        asm volatile("vfmacc.vf v11, %0, v31"
                                                                     :: "f"(scalar_3) : "v11");
                                                        asm volatile("vfmacc.vf v17, %0, v31"
                                                                     :: "f"(scalar_5) : "v17");
                                                        asm volatile("vfmacc.vf v23, %0, v31"
                                                                     :: "f"(scalar_7) : "v23");
                                                        asm volatile("vfmacc.vf v29, %0, v31"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v29");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 2][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[k + 2][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[k + 2][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[k + 3][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v21, (%0)" :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dW[k + 3][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v23, (%0)" :: "r"(&dW[k + 3][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v24, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v25, (%0)" :: "r"(&dW[k + 4][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v26, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v27, (%0)" :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v28, (%0)" :: "r"(&dW[k + 4][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v29, (%0)" :: "r"(&dW[k + 4][c + 2][r + 1][s]) : "memory");
                                    }
                                }
                                {
                                    const int r = 2;
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r][s]) : "v14", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                                 :: "f"(scalar_6) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v12");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v3, %0, v16"
                                                                     :: "f"(scalar_3) : "v3");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(scalar_5) : "v6");
                                                        asm volatile("vfmacc.vf v9, %0, v16"
                                                                     :: "f"(scalar_7) : "v9");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v12");
                                                    }
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                                 :: "f"(scalar_2) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                                 :: "f"(scalar_6) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v13");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v16"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(scalar_3) : "v4");
                                                        asm volatile("vfmacc.vf v7, %0, v16"
                                                                     :: "f"(scalar_5) : "v7");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(scalar_7) : "v10");
                                                        asm volatile("vfmacc.vf v13, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v13");
                                                    }
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                                 :: "f"(scalar_4) : "v8");
                                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                                 :: "f"(scalar_6) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v14");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v5, %0, v16"
                                                                     :: "f"(scalar_3) : "v5");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(scalar_5) : "v8");
                                                        asm volatile("vfmacc.vf v11, %0, v16"
                                                                     :: "f"(scalar_7) : "v11");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v14");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 2][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 3][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 4][c + 2][r][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 2][c + 2][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 3][c + 2][r][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 4][c + 2][r][s]) : "v14", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                                 :: "f"(scalar_6) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v12");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v3, %0, v16"
                                                                     :: "f"(scalar_3) : "v3");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(scalar_5) : "v6");
                                                        asm volatile("vfmacc.vf v9, %0, v16"
                                                                     :: "f"(scalar_7) : "v9");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v12");
                                                    }
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                                 :: "f"(scalar_2) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                                 :: "f"(scalar_6) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v13");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v16"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(scalar_3) : "v4");
                                                        asm volatile("vfmacc.vf v7, %0, v16"
                                                                     :: "f"(scalar_5) : "v7");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(scalar_7) : "v10");
                                                        asm volatile("vfmacc.vf v13, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v13");
                                                    }
                                                    asm volatile("vle32.v v15, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v15", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v16, v15, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v16");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                                 :: "f"(scalar_4) : "v8");
                                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                                 :: "f"(scalar_6) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v14");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v5, %0, v16"
                                                                     :: "f"(scalar_3) : "v5");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(scalar_5) : "v8");
                                                        asm volatile("vfmacc.vf v11, %0, v16"
                                                                     :: "f"(scalar_7) : "v11");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v14");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 2][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 3][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 4][c + 2][r][s]) : "memory");
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                for (int r = 0; r < 2; r += 2) {
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 2][c][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 3][c][r + 1][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[k + 4][c][r + 1][s]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "v19", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(scalar_2) : "v4");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(scalar_4) : "v8");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(scalar_6) : "v12");
                                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v16");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v21"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v4, %0, v21"
                                                                     :: "f"(scalar_3) : "v4");
                                                        asm volatile("vfmacc.vf v8, %0, v21"
                                                                     :: "f"(scalar_5) : "v8");
                                                        asm volatile("vfmacc.vf v12, %0, v21"
                                                                     :: "f"(scalar_7) : "v12");
                                                        asm volatile("vfmacc.vf v16, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v16");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v20"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v20"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v9, %0, v20"
                                                                 :: "f"(scalar_4) : "v9");
                                                    asm volatile("vfmacc.vf v13, %0, v20"
                                                                 :: "f"(scalar_6) : "v13");
                                                    asm volatile("vfmacc.vf v17, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v17");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v21"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v5, %0, v21"
                                                                     :: "f"(scalar_3) : "v5");
                                                        asm volatile("vfmacc.vf v9, %0, v21"
                                                                     :: "f"(scalar_5) : "v9");
                                                        asm volatile("vfmacc.vf v13, %0, v21"
                                                                     :: "f"(scalar_7) : "v13");
                                                        asm volatile("vfmacc.vf v17, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v17");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                                 :: "f"(scalar_6) : "v14");
                                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v18");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v21"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v6, %0, v21"
                                                                     :: "f"(scalar_3) : "v6");
                                                        asm volatile("vfmacc.vf v10, %0, v21"
                                                                     :: "f"(scalar_5) : "v10");
                                                        asm volatile("vfmacc.vf v14, %0, v21"
                                                                     :: "f"(scalar_7) : "v14");
                                                        asm volatile("vfmacc.vf v18, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v18");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v20"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v20"
                                                                 :: "f"(scalar_2) : "v7");
                                                    asm volatile("vfmacc.vf v11, %0, v20"
                                                                 :: "f"(scalar_4) : "v11");
                                                    asm volatile("vfmacc.vf v15, %0, v20"
                                                                 :: "f"(scalar_6) : "v15");
                                                    asm volatile("vfmacc.vf v19, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v19");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v21"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v7, %0, v21"
                                                                     :: "f"(scalar_3) : "v7");
                                                        asm volatile("vfmacc.vf v11, %0, v21"
                                                                     :: "f"(scalar_5) : "v11");
                                                        asm volatile("vfmacc.vf v15, %0, v21"
                                                                     :: "f"(scalar_7) : "v15");
                                                        asm volatile("vfmacc.vf v19, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v19");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 2][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 3][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[k + 4][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 2][c][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[k + 3][c][r + 1][s]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[k + 4][c][r + 1][s]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "v19", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                                 :: "f"(scalar_2) : "v4");
                                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                                 :: "f"(scalar_4) : "v8");
                                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                                 :: "f"(scalar_6) : "v12");
                                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v16");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v21"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v4, %0, v21"
                                                                     :: "f"(scalar_3) : "v4");
                                                        asm volatile("vfmacc.vf v8, %0, v21"
                                                                     :: "f"(scalar_5) : "v8");
                                                        asm volatile("vfmacc.vf v12, %0, v21"
                                                                     :: "f"(scalar_7) : "v12");
                                                        asm volatile("vfmacc.vf v16, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v16");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v20"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v20"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v9, %0, v20"
                                                                 :: "f"(scalar_4) : "v9");
                                                    asm volatile("vfmacc.vf v13, %0, v20"
                                                                 :: "f"(scalar_6) : "v13");
                                                    asm volatile("vfmacc.vf v17, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v17");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v21"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v5, %0, v21"
                                                                     :: "f"(scalar_3) : "v5");
                                                        asm volatile("vfmacc.vf v9, %0, v21"
                                                                     :: "f"(scalar_5) : "v9");
                                                        asm volatile("vfmacc.vf v13, %0, v21"
                                                                     :: "f"(scalar_7) : "v13");
                                                        asm volatile("vfmacc.vf v17, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v17");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                                 :: "f"(scalar_4) : "v10");
                                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                                 :: "f"(scalar_6) : "v14");
                                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v18");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v21"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v6, %0, v21"
                                                                     :: "f"(scalar_3) : "v6");
                                                        asm volatile("vfmacc.vf v10, %0, v21"
                                                                     :: "f"(scalar_5) : "v10");
                                                        asm volatile("vfmacc.vf v14, %0, v21"
                                                                     :: "f"(scalar_7) : "v14");
                                                        asm volatile("vfmacc.vf v18, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v18");
                                                    }
                                                    asm volatile("vle32.v v20, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v20", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v20"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v21, v20, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v21");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v20"
                                                                 :: "f"(scalar_2) : "v7");
                                                    asm volatile("vfmacc.vf v11, %0, v20"
                                                                 :: "f"(scalar_4) : "v11");
                                                    asm volatile("vfmacc.vf v15, %0, v20"
                                                                 :: "f"(scalar_6) : "v15");
                                                    asm volatile("vfmacc.vf v19, %0, v20"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v19");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v21"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v7, %0, v21"
                                                                     :: "f"(scalar_3) : "v7");
                                                        asm volatile("vfmacc.vf v11, %0, v21"
                                                                     :: "f"(scalar_5) : "v11");
                                                        asm volatile("vfmacc.vf v15, %0, v21"
                                                                     :: "f"(scalar_7) : "v15");
                                                        asm volatile("vfmacc.vf v19, %0, v21"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v19");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 2][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 2][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[k + 3][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[k + 3][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[k + 4][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[k + 4][c + 1][r + 1][s]) : "memory");
                                    }
                                }
                                {
                                    const int r = 2;
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v9", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v11, v10, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v11");
                                                    }
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_2) : "v2");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_6) : "v6");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v8");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v11"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v2, %0, v11"
                                                                     :: "f"(scalar_3) : "v2");
                                                        asm volatile("vfmacc.vf v4, %0, v11"
                                                                     :: "f"(scalar_5) : "v4");
                                                        asm volatile("vfmacc.vf v6, %0, v11"
                                                                     :: "f"(scalar_7) : "v6");
                                                        asm volatile("vfmacc.vf v8, %0, v11"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v8");
                                                    }
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v11, v10, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v11");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_4) : "v5");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_6) : "v7");
                                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v9");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v11"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v3, %0, v11"
                                                                     :: "f"(scalar_3) : "v3");
                                                        asm volatile("vfmacc.vf v5, %0, v11"
                                                                     :: "f"(scalar_5) : "v5");
                                                        asm volatile("vfmacc.vf v7, %0, v11"
                                                                     :: "f"(scalar_7) : "v7");
                                                        asm volatile("vfmacc.vf v9, %0, v11"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v9");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 2][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 2][c + 1][r][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 3][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 3][c + 1][r][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 4][c][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 4][c + 1][r][s]) : "v9", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    const float scalar_4 = dO[n][k + 2][h][w];
                                                    const float scalar_5 = paired ? dO[n][k + 2][h][w + 1] : 0.0f;
                                                    const float scalar_6 = dO[n][k + 3][h][w];
                                                    const float scalar_7 = paired ? dO[n][k + 3][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v11, v10, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v11");
                                                    }
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(scalar_2) : "v2");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(scalar_6) : "v6");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v8");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v11"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v2, %0, v11"
                                                                     :: "f"(scalar_3) : "v2");
                                                        asm volatile("vfmacc.vf v4, %0, v11"
                                                                     :: "f"(scalar_5) : "v4");
                                                        asm volatile("vfmacc.vf v6, %0, v11"
                                                                     :: "f"(scalar_7) : "v6");
                                                        asm volatile("vfmacc.vf v8, %0, v11"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v8");
                                                    }
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v11, v10, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v11");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_4) : "v5");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_6) : "v7");
                                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                                 :: "f"(dO[n][k + 4][h][w]) : "v9");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v11"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v3, %0, v11"
                                                                     :: "f"(scalar_3) : "v3");
                                                        asm volatile("vfmacc.vf v5, %0, v11"
                                                                     :: "f"(scalar_5) : "v5");
                                                        asm volatile("vfmacc.vf v7, %0, v11"
                                                                     :: "f"(scalar_7) : "v7");
                                                        asm volatile("vfmacc.vf v9, %0, v11"
                                                                     :: "f"(dO[n][k + 4][h][w + 1]) : "v9");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 2][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 2][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 3][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 3][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 4][c][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 4][c + 1][r][s]) : "memory");
                                    }
                                }
                            }
                        }
                        {
                            const int k = 32 * k_tile + 30;
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                for (int r = 0; r < 2; r += 2) {
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k][c + 2][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "v11", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v13"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v6, %0, v13"
                                                                     :: "f"(scalar_3) : "v6");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(scalar_2) : "v7");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v13"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v7, %0, v13"
                                                                     :: "f"(scalar_3) : "v7");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_2) : "v8");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v13"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v8, %0, v13"
                                                                     :: "f"(scalar_3) : "v8");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                                 :: "f"(scalar_2) : "v9");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v13"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v9, %0, v13"
                                                                     :: "f"(scalar_3) : "v9");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_0) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_2) : "v10");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v4, %0, v13"
                                                                     :: "f"(scalar_1) : "v4");
                                                        asm volatile("vfmacc.vf v10, %0, v13"
                                                                     :: "f"(scalar_3) : "v10");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                                 :: "f"(scalar_0) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 2][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                                 :: "f"(scalar_2) : "v11");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v5, %0, v13"
                                                                     :: "f"(scalar_1) : "v5");
                                                        asm volatile("vfmacc.vf v11, %0, v13"
                                                                     :: "f"(scalar_3) : "v11");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k][c + 2][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "v11", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(scalar_2) : "v6");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v13"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v6, %0, v13"
                                                                     :: "f"(scalar_3) : "v6");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(scalar_2) : "v7");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v13"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v7, %0, v13"
                                                                     :: "f"(scalar_3) : "v7");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(scalar_2) : "v8");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v13"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v8, %0, v13"
                                                                     :: "f"(scalar_3) : "v8");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                                 :: "f"(scalar_2) : "v9");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v13"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v9, %0, v13"
                                                                     :: "f"(scalar_3) : "v9");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(scalar_0) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(scalar_2) : "v10");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v4, %0, v13"
                                                                     :: "f"(scalar_1) : "v4");
                                                        asm volatile("vfmacc.vf v10, %0, v13"
                                                                     :: "f"(scalar_3) : "v10");
                                                    }
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r + 1][w + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                                 :: "f"(scalar_0) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v13, v12, %0"
                                                                     :: "f"(I[n][c + 2][h + r + 1][w + vl + s]) : "v13");
                                                    }
                                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                                 :: "f"(scalar_2) : "v11");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v5, %0, v13"
                                                                     :: "f"(scalar_1) : "v5");
                                                        asm volatile("vfmacc.vf v11, %0, v13"
                                                                     :: "f"(scalar_3) : "v11");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k][c + 2][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[k + 1][c + 2][r + 1][s]) : "memory");
                                    }
                                }
                                {
                                    const int r = 2;
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v5", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(scalar_2) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v7"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v3, %0, v7"
                                                                     :: "f"(scalar_3) : "v3");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v7"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v4, %0, v7"
                                                                     :: "f"(scalar_3) : "v4");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(scalar_2) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v7"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v5, %0, v7"
                                                                     :: "f"(scalar_3) : "v5");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 2][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c + 2][r][s]) : "v5", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(scalar_2) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v7"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v3, %0, v7"
                                                                     :: "f"(scalar_3) : "v3");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v7"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v4, %0, v7"
                                                                     :: "f"(scalar_3) : "v4");
                                                    }
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&I[n][c + 2][h + r][w + s]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v7, v6, %0"
                                                                     :: "f"(I[n][c + 2][h + r][w + vl + s]) : "v7");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(scalar_2) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v7"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v5, %0, v7"
                                                                     :: "f"(scalar_3) : "v5");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 2][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c + 2][r][s]) : "memory");
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                for (int r = 0; r < 2; r += 2) {
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v7", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(scalar_2) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v9"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v4, %0, v9"
                                                                     :: "f"(scalar_3) : "v4");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                                 :: "f"(scalar_2) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v9"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v5, %0, v9"
                                                                     :: "f"(scalar_3) : "v5");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(scalar_2) : "v6");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v9"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v6, %0, v9"
                                                                     :: "f"(scalar_3) : "v6");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                                 :: "f"(scalar_2) : "v7");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v9"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v7, %0, v9"
                                                                     :: "f"(scalar_3) : "v7");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c][r + 1][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k][c + 1][r + 1][s]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[k + 1][c][r + 1][s]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "v7", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(scalar_2) : "v4");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v9"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v4, %0, v9"
                                                                     :: "f"(scalar_3) : "v4");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c][h + r + 1][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c][h + r + 1][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                                 :: "f"(scalar_2) : "v5");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v9"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v5, %0, v9"
                                                                     :: "f"(scalar_3) : "v5");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(scalar_0) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(scalar_2) : "v6");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v2, %0, v9"
                                                                     :: "f"(scalar_1) : "v2");
                                                        asm volatile("vfmacc.vf v6, %0, v9"
                                                                     :: "f"(scalar_3) : "v6");
                                                    }
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r + 1][w + s]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                                 :: "f"(scalar_0) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v9, v8, %0"
                                                                     :: "f"(I[n][c + 1][h + r + 1][w + vl + s]) : "v9");
                                                    }
                                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                                 :: "f"(scalar_2) : "v7");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v3, %0, v9"
                                                                     :: "f"(scalar_1) : "v3");
                                                        asm volatile("vfmacc.vf v7, %0, v9"
                                                                     :: "f"(scalar_3) : "v7");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k][c + 1][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[k + 1][c][r + 1][s]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[k + 1][c + 1][r + 1][s]) : "memory");
                                    }
                                }
                                {
                                    const int r = 2;
                                    size_t avl = 3;
                                    const size_t vl = full_vl;
                                    while (avl >= 1 * vl) {
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v3", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v5, v4, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v5");
                                                    }
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v5"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v2, %0, v5"
                                                                     :: "f"(scalar_3) : "v2");
                                                    }
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v5, v4, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v5");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(scalar_2) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v5"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v3, %0, v5"
                                                                     :: "f"(scalar_3) : "v3");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                        avl -= 1 * vl;
                                    }
                                    if (avl > 0) {
                                        const size_t vl = avl;
                                        const size_t s = 3 - avl;
                                        if (active_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            active_vl = vl;
                                        }
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[k][c][r][s]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[k][c + 1][r][s]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[k + 1][c][r][s]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[k + 1][c + 1][r][s]) : "v3", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); t14 += 2) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    const int paired = t14 < min(8 * t8 + 7, 15 * n + 15 * t13 + 15);
                                                    const float scalar_0 = dO[n][k][h][w];
                                                    const float scalar_1 = paired ? dO[n][k][h][w + 1] : 0.0f;
                                                    const float scalar_2 = dO[n][k + 1][h][w];
                                                    const float scalar_3 = paired ? dO[n][k + 1][h][w + 1] : 0.0f;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_0) : "v0");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v5, v4, %0"
                                                                     :: "f"(I[n][c][h + r][w + vl + s]) : "v5");
                                                    }
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v0, %0, v5"
                                                                     :: "f"(scalar_1) : "v0");
                                                        asm volatile("vfmacc.vf v2, %0, v5"
                                                                     :: "f"(scalar_3) : "v2");
                                                    }
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c + 1][h + r][w + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_0) : "v1");
                                                    if (paired) {
                                                        asm volatile("vfslide1down.vf v5, v4, %0"
                                                                     :: "f"(I[n][c + 1][h + r][w + vl + s]) : "v5");
                                                    }
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(scalar_2) : "v3");
                                                    if (paired) {
                                                        asm volatile("vfmacc.vf v1, %0, v5"
                                                                     :: "f"(scalar_1) : "v1");
                                                        asm volatile("vfmacc.vf v3, %0, v5"
                                                                     :: "f"(scalar_3) : "v3");
                                                    }
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[k][c][r][s]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[k][c + 1][r][s]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[k + 1][c][r][s]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[k + 1][c + 1][r][s]) : "memory");
                                    }
                                }
                            }
                        }
                    }
}
