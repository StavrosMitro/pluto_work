/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=2, factors=(7, 1, 1, 2).
 * Peak physical vector registers=32.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];

void fwd_NHWC(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(full_vl) : "r"((size_t)64));

    /* Pluto emits the bias initialization before the tiled MAC phase. */
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t k = 64 - avl;
                    const size_t vl = full_vl;
                    asm volatile(
                        "vle32.v v0, (%[bias])\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [bias] "r"(&bias[k]),
                          [output] "r"(&O[n][h][w][k])
                        : "v0", "v1", "memory");
                    avl -= vl;
                }
            }

    for (int h_tile = 0; h_tile < 2; ++h_tile)
        for (int w_tile = 0; w_tile < 2; ++w_tile)
            for (int t8 = 0; t8 <= 70; ++t8) {
                const int t12_lo = max(0, ceild(8 * t8 - 189, 189));
                const int t12_hi = min(2, floord(8 * t8 + 7, 189));
                for (int n = 0; n < 28; n += 7) {
                    for (int h = 8 * h_tile; h < 8 * h_tile + 8; h += 1) {
                        for (int w = 8 * w_tile; w < 8 * w_tile + 8; w += 1) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 2 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v2", "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v4", "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 3][h][w][k]) : "v6", "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 4][h][w][k]) : "v8", "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 5][h][w][k]) : "v10", "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 6][h][w][k]) : "v12", "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n][h][w][k + 1 * vl]) : "v14", "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][h][w][k + 1 * vl]) : "v16", "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 2][h][w][k + 1 * vl]) : "v18", "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&O[n + 3][h][w][k + 1 * vl]) : "v20", "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&O[n + 4][h][w][k + 1 * vl]) : "v22", "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&O[n + 5][h][w][k + 1 * vl]) : "v24", "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&O[n + 6][h][w][k + 1 * vl]) : "v26", "v27", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            const float scalar_0 = I[n][h + r][w + s][c];
                                            const float scalar_1 = paired ? I[n][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_2 = I[n + 1][h + r][w + s][c];
                                            const float scalar_3 = paired ? I[n + 1][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_4 = I[n + 2][h + r][w + s][c];
                                            const float scalar_5 = paired ? I[n + 2][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_6 = I[n + 3][h + r][w + s][c];
                                            const float scalar_7 = paired ? I[n + 3][h + r][w + s][c + 1] : 0.0f;
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v28", "v29", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v28"
                                                         :: "f"(scalar_0) : "v0", "v1");
                                            if (paired) {
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v30", "v31", "memory");
                                            }
                                            asm volatile("vfmacc.vf v2, %0, v28"
                                                         :: "f"(scalar_2) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v28"
                                                         :: "f"(scalar_4) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v28"
                                                         :: "f"(scalar_6) : "v6", "v7");
                                            asm volatile("vfmacc.vf v8, %0, v28"
                                                         :: "f"(I[n + 4][h + r][w + s][c]) : "v8", "v9");
                                            asm volatile("vfmacc.vf v10, %0, v28"
                                                         :: "f"(I[n + 5][h + r][w + s][c]) : "v10", "v11");
                                            asm volatile("vfmacc.vf v12, %0, v28"
                                                         :: "f"(I[n + 6][h + r][w + s][c]) : "v12", "v13");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(scalar_1) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v30"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v30"
                                                             :: "f"(scalar_5) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(scalar_7) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(I[n + 4][h + r][w + s][c + 1]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(I[n + 5][h + r][w + s][c + 1]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v30"
                                                             :: "f"(I[n + 6][h + r][w + s][c + 1]) : "v12", "v13");
                                            }
                                            asm volatile("vle32.v v28, (%0)"
                                                         :: "r"(&W[r][s][c][k + 1 * vl]) : "v28", "v29", "memory");
                                            asm volatile("vfmacc.vf v14, %0, v28"
                                                         :: "f"(scalar_0) : "v14", "v15");
                                            if (paired) {
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k + 1 * vl]) : "v30", "v31", "memory");
                                            }
                                            asm volatile("vfmacc.vf v16, %0, v28"
                                                         :: "f"(scalar_2) : "v16", "v17");
                                            asm volatile("vfmacc.vf v18, %0, v28"
                                                         :: "f"(scalar_4) : "v18", "v19");
                                            asm volatile("vfmacc.vf v20, %0, v28"
                                                         :: "f"(scalar_6) : "v20", "v21");
                                            asm volatile("vfmacc.vf v22, %0, v28"
                                                         :: "f"(I[n + 4][h + r][w + s][c]) : "v22", "v23");
                                            asm volatile("vfmacc.vf v24, %0, v28"
                                                         :: "f"(I[n + 5][h + r][w + s][c]) : "v24", "v25");
                                            asm volatile("vfmacc.vf v26, %0, v28"
                                                         :: "f"(I[n + 6][h + r][w + s][c]) : "v26", "v27");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v14, %0, v30"
                                                             :: "f"(scalar_1) : "v14", "v15");
                                                asm volatile("vfmacc.vf v16, %0, v30"
                                                             :: "f"(scalar_3) : "v16", "v17");
                                                asm volatile("vfmacc.vf v18, %0, v30"
                                                             :: "f"(scalar_5) : "v18", "v19");
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(scalar_7) : "v20", "v21");
                                                asm volatile("vfmacc.vf v22, %0, v30"
                                                             :: "f"(I[n + 4][h + r][w + s][c + 1]) : "v22", "v23");
                                                asm volatile("vfmacc.vf v24, %0, v30"
                                                             :: "f"(I[n + 5][h + r][w + s][c + 1]) : "v24", "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(I[n + 6][h + r][w + s][c + 1]) : "v26", "v27");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 3][h][w][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 4][h][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 5][h][w][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 6][h][w][k]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 2][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 3][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 4][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 5][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 6][h][w][k + 1 * vl]) : "memory");
                                avl -= 2 * vl;
                            }
                            if (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v2", "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v4", "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 3][h][w][k]) : "v6", "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 4][h][w][k]) : "v8", "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 5][h][w][k]) : "v10", "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 6][h][w][k]) : "v12", "v13", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v14, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v14", "v15", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v14"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                            if (paired) {
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v16", "v17", "memory");
                                            }
                                            asm volatile("vfmacc.vf v2, %0, v14"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v14"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v14"
                                                         :: "f"(I[n + 3][h + r][w + s][c]) : "v6", "v7");
                                            asm volatile("vfmacc.vf v8, %0, v14"
                                                         :: "f"(I[n + 4][h + r][w + s][c]) : "v8", "v9");
                                            asm volatile("vfmacc.vf v10, %0, v14"
                                                         :: "f"(I[n + 5][h + r][w + s][c]) : "v10", "v11");
                                            asm volatile("vfmacc.vf v12, %0, v14"
                                                         :: "f"(I[n + 6][h + r][w + s][c]) : "v12", "v13");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v16"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v16"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v16"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v16"
                                                             :: "f"(I[n + 3][h + r][w + s][c + 1]) : "v6", "v7");
                                                asm volatile("vfmacc.vf v8, %0, v16"
                                                             :: "f"(I[n + 4][h + r][w + s][c + 1]) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v16"
                                                             :: "f"(I[n + 5][h + r][w + s][c + 1]) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v16"
                                                             :: "f"(I[n + 6][h + r][w + s][c + 1]) : "v12", "v13");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 3][h][w][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 4][h][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 5][h][w][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 6][h][w][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                }
                {
                    const int n = 28;
                    for (int h = 8 * h_tile; h < 8 * h_tile + 8; h += 1) {
                        for (int w = 8 * w_tile; w < 8 * w_tile + 8; w += 1) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 2 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v2", "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v4", "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 3][h][w][k]) : "v6", "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][h][w][k + 1 * vl]) : "v8", "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h][w][k + 1 * vl]) : "v10", "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 2][h][w][k + 1 * vl]) : "v12", "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 3][h][w][k + 1 * vl]) : "v14", "v15", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            const float scalar_0 = I[n][h + r][w + s][c];
                                            const float scalar_1 = paired ? I[n][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_2 = I[n + 1][h + r][w + s][c];
                                            const float scalar_3 = paired ? I[n + 1][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_4 = I[n + 2][h + r][w + s][c];
                                            const float scalar_5 = paired ? I[n + 2][h + r][w + s][c + 1] : 0.0f;
                                            const float scalar_6 = I[n + 3][h + r][w + s][c];
                                            const float scalar_7 = paired ? I[n + 3][h + r][w + s][c + 1] : 0.0f;
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v16", "v17", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v16"
                                                         :: "f"(scalar_0) : "v0", "v1");
                                            if (paired) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v18", "v19", "memory");
                                            }
                                            asm volatile("vfmacc.vf v2, %0, v16"
                                                         :: "f"(scalar_2) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v16"
                                                         :: "f"(scalar_4) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v16"
                                                         :: "f"(scalar_6) : "v6", "v7");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_1) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_3) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(scalar_5) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v18"
                                                             :: "f"(scalar_7) : "v6", "v7");
                                            }
                                            asm volatile("vle32.v v16, (%0)"
                                                         :: "r"(&W[r][s][c][k + 1 * vl]) : "v16", "v17", "memory");
                                            asm volatile("vfmacc.vf v8, %0, v16"
                                                         :: "f"(scalar_0) : "v8", "v9");
                                            if (paired) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k + 1 * vl]) : "v18", "v19", "memory");
                                            }
                                            asm volatile("vfmacc.vf v10, %0, v16"
                                                         :: "f"(scalar_2) : "v10", "v11");
                                            asm volatile("vfmacc.vf v12, %0, v16"
                                                         :: "f"(scalar_4) : "v12", "v13");
                                            asm volatile("vfmacc.vf v14, %0, v16"
                                                         :: "f"(scalar_6) : "v14", "v15");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v8, %0, v18"
                                                             :: "f"(scalar_1) : "v8", "v9");
                                                asm volatile("vfmacc.vf v10, %0, v18"
                                                             :: "f"(scalar_3) : "v10", "v11");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_5) : "v12", "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(scalar_7) : "v14", "v15");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 3][h][w][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][h][w][k + 1 * vl]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 3][h][w][k + 1 * vl]) : "memory");
                                avl -= 2 * vl;
                            }
                            if (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v2", "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v4", "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 3][h][w][k]) : "v6", "v7", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v8", "v9", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v8"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0", "v1");
                                            if (paired) {
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v10", "v11", "memory");
                                            }
                                            asm volatile("vfmacc.vf v2, %0, v8"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v2", "v3");
                                            asm volatile("vfmacc.vf v4, %0, v8"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v4", "v5");
                                            asm volatile("vfmacc.vf v6, %0, v8"
                                                         :: "f"(I[n + 3][h + r][w + s][c]) : "v6", "v7");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v10"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0", "v1");
                                                asm volatile("vfmacc.vf v2, %0, v10"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v2", "v3");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v4", "v5");
                                                asm volatile("vfmacc.vf v6, %0, v10"
                                                             :: "f"(I[n + 3][h + r][w + s][c + 1]) : "v6", "v7");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 3][h][w][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                }
            }
}
