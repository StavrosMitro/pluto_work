/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sc, LMUL=1, factors=(1, 16, 1, 1).
 * Peak physical vector registers=17.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];

void fwd_NCHW(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(full_vl) : "r"((size_t)16));

    for (int k_tile = 0; k_tile < 8; ++k_tile)
        for (int n = 0; n < 32; ++n)
            for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k)
                for (int h = 0; h < 16; ++h) {
                    size_t avl = 16;
                    while (avl > 0) {
                        const size_t w = 16 - avl;
                        const size_t vl = full_vl;
                        asm volatile(
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            :
                            : [bias] "f"(bias[k]), [output] "r"(&O[n][k][h][w])
                            : "v0", "memory");
                        avl -= vl;
                    }
                }

    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 2 * t6; t7 <= 2 * t6 + 2; ++t7)
                for (int t8 = max(6 * t6, 3 * t7 - 1); t8 <= min(6 * t6 + 6, 3 * t7 + 2); ++t8) {
                    const int c_lo = max(max(ceild(16 * t8 - 3, 3), 32 * t6), 16 * t7 - 1);
                    const int c_hi = min(floord(16 * t8 + 15, 3), 32 * t6 + 31);
                    for (int n = 0; n < 32; n += 1) {
                        for (int k = 16 * k_tile; k < 16 * k_tile + 16; k += 16) {
                            for (int h = 0; h < 16; h += 1) {
                                size_t avl = 16;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 16 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n][k + 3][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n][k + 4][h][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n][k + 5][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n][k + 6][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n][k + 7][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n][k + 8][h][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n][k + 9][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n][k + 10][h][w]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n][k + 11][h][w]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n][k + 12][h][w]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n][k + 13][h][w]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n][k + 14][h][w]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n][k + 15][h][w]) : "v15", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            if (s_lo <= s_hi) {
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v16", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v16"
                                                             :: "f"(W[k][c][r][s_lo]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v16"
                                                             :: "f"(W[k + 1][c][r][s_lo]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v16"
                                                             :: "f"(W[k + 2][c][r][s_lo]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v16"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v16"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v16"
                                                             :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v16"
                                                             :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v16"
                                                             :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v16"
                                                             :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v16"
                                                             :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v16"
                                                             :: "f"(W[k + 10][c][r][s_lo]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v16"
                                                             :: "f"(W[k + 11][c][r][s_lo]) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v16"
                                                             :: "f"(W[k + 12][c][r][s_lo]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v16"
                                                             :: "f"(W[k + 13][c][r][s_lo]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v16"
                                                             :: "f"(W[k + 14][c][r][s_lo]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v16"
                                                             :: "f"(W[k + 15][c][r][s_lo]) : "v15");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(W[k][c][r][s_lo + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v16"
                                                                 :: "f"(W[k + 1][c][r][s_lo + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 1]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v16"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                                 :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                                 :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                                 :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                                 :: "f"(W[k + 10][c][r][s_lo + 1]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v16"
                                                                 :: "f"(W[k + 11][c][r][s_lo + 1]) : "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                                 :: "f"(W[k + 12][c][r][s_lo + 1]) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v16"
                                                                 :: "f"(W[k + 13][c][r][s_lo + 1]) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                                 :: "f"(W[k + 14][c][r][s_lo + 1]) : "v14");
                                                    asm volatile("vfmacc.vf v15, %0, v16"
                                                                 :: "f"(W[k + 15][c][r][s_lo + 1]) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                                 :: "f"(W[k][c][r][s_lo + 2]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v16"
                                                                 :: "f"(W[k + 1][c][r][s_lo + 2]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v16"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                                 :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                                 :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                                 :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                                 :: "f"(W[k + 10][c][r][s_lo + 2]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v16"
                                                                 :: "f"(W[k + 11][c][r][s_lo + 2]) : "v11");
                                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                                 :: "f"(W[k + 12][c][r][s_lo + 2]) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v16"
                                                                 :: "f"(W[k + 13][c][r][s_lo + 2]) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                                 :: "f"(W[k + 14][c][r][s_lo + 2]) : "v14");
                                                    asm volatile("vfmacc.vf v15, %0, v16"
                                                                 :: "f"(W[k + 15][c][r][s_lo + 2]) : "v15");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 6][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 7][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 8][h][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 9][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 10][h][w]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 11][h][w]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k + 12][h][w]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 13][h][w]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 14][h][w]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k + 15][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                }
}
