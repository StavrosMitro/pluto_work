/* Generated from simple.c by generate_unrolls.py.
 * LMUL=1, un=3, uk=3, uh=3, peak vector registers=28.
 * Input schedule: alternating loads and in-place slides.
 * Each strip keeps the output block live across a Pluto reduction tile.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][34][34];
float W[32][32][3][3];
float bias[32];
float O[32][32][32][32];

void fwd_NCHW(void)
{
    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int n = 0; n < 32; ++n)
            for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k)
                for (int h = 0; h < 32; ++h) {
                    size_t avl = 32;
                    while (avl > 0) {
                        const size_t w = 32 - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [bias] "f"(bias[k]), [output] "r"(&O[n][k][h][w])
                            : "v0", "memory");
                        avl -= vl;
                    }
                }

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int h_tile = 0; h_tile < 2; ++h_tile)
            for (int t7 = 0; t7 <= 2; ++t7)
                for (int t8 = max(2 * t7, 3 * t7 - 1); t8 <= min(6, 3 * t7 + 2); ++t8) {
                    const int c_lo = max(max(0, ceild(16 * t8 - 3, 3)), 16 * t7 - 1);
                    const int c_hi = min(31, floord(16 * t8 + 15, 3));
                    for (int n = 0; n < 30; n += 3) {
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k][h + 1][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][h + 2][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n][k + 1][h + 1][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n][k + 1][h + 2][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n][k + 2][h + 1][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n][k + 2][h + 2][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 1][w]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 2][w]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h + 1][w]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h + 2][w]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h + 1][w]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h + 2][w]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&O[n + 2][k][h + 1][w]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&O[n + 2][k][h + 2][w]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h][w]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h + 1][w]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h + 2][w]) : "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h][w]) : "v24", "memory");
                                    asm volatile("vle32.v v25, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h + 1][w]) : "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h + 2][w]) : "v26", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v3, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v6, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v6");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v6");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v4, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v7, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v7");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v7");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                asm volatile("vfmacc.vf v5, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v5");
                                                asm volatile("vfmacc.vf v8, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v8");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v9, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v9");
                                                asm volatile("vfmacc.vf v12, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v12");
                                                asm volatile("vfmacc.vf v15, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v15");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v9, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v15");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v10, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v10");
                                                asm volatile("vfmacc.vf v13, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v13");
                                                asm volatile("vfmacc.vf v16, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v16");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v10, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v16");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v11, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v11");
                                                asm volatile("vfmacc.vf v14, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v14");
                                                asm volatile("vfmacc.vf v17, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v17");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v11, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v17");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v18, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v18");
                                                asm volatile("vfmacc.vf v21, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v21");
                                                asm volatile("vfmacc.vf v24, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v24");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v18");
                                                    asm volatile("vfmacc.vf v21, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v21");
                                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v24");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 1 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v19, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v19");
                                                asm volatile("vfmacc.vf v22, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v22");
                                                asm volatile("vfmacc.vf v25, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v25");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v19");
                                                    asm volatile("vfmacc.vf v22, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v22");
                                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v25");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 2 + r][w + s]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v20, %0, v27"
                                                             :: "f"(W[k][c][r][s]) : "v20");
                                                asm volatile("vfmacc.vf v23, %0, v27"
                                                             :: "f"(W[k + 1][c][r][s]) : "v23");
                                                asm volatile("vfmacc.vf v26, %0, v27"
                                                             :: "f"(W[k + 2][c][r][s]) : "v26");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s + vl]) : "v27");
                                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v20");
                                                    asm volatile("vfmacc.vf v23, %0, v27"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v23");
                                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v26");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 1][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 1][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 2][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 2][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 1][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 1][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 2][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 2][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 2][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 1][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][k + 1][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k + 2][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 2][h + 2][w]) : "memory");
                                    avl -= vl;
                                }
                            }

                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h][w]) : "v8", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(W[k + 1][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(W[k + 2][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v9"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v9"
                                                             :: "f"(W[k + 2][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(W[k + 1][c][r][s]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(W[k + 2][c][r][s]) : "v8");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 2][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k + 2][h][w]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }

                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k][h + 1][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][h + 2][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 1][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 2][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 2][k][h + 1][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 2][k][h + 2][w]) : "v8", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v4");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v5, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v5, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v6");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 1 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v7");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 2 + r][w + s]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(W[k][c][r][s]) : "v8");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s + vl]) : "v9");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v8");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 2][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][h + 2][w]) : "memory");
                                    avl -= vl;
                                }
                            }

                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v2", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v3"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v3"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v3"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s + vl]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                    }

                    {
                        const int n = 30;
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k][h + 1][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][h + 2][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n][k + 1][h + 1][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n][k + 1][h + 2][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n][k + 2][h + 1][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n][k + 2][h + 2][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 1][w]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 2][w]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h + 1][w]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h + 2][w]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h + 1][w]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h + 2][w]) : "v17", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v6, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v6");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v6");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v7, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v7");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v7");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v5");
                                                asm volatile("vfmacc.vf v8, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v8");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v9, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v9");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v12");
                                                asm volatile("vfmacc.vf v15, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v15");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v9, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v15");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v10, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v10");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v13");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v16");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v10, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v16");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v11, %0, v18"
                                                             :: "f"(W[k][c][r][s]) : "v11");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(W[k + 1][c][r][s]) : "v14");
                                                asm volatile("vfmacc.vf v17, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s]) : "v17");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s + vl]) : "v18");
                                                    asm volatile("vfmacc.vf v11, %0, v18"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v17");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 1][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 1][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 2][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 2][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 1][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 1][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 2][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 2][h + 2][w]) : "memory");
                                    avl -= vl;
                                }
                            }

                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v5", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(W[k + 1][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(W[k + 2][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v6"
                                                             :: "f"(W[k + 2][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }

                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k][h + 1][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][h + 2][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 1][w]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k][h + 2][w]) : "v5", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v4");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v5, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h + 2][w]) : "memory");
                                    avl -= vl;
                                }
                            }

                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t w = 32 - avl;
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                                                 : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v1", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(I[n][c][h + r][w + s + vl]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v2"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s + vl]) : "v2");
                                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                        }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                    }
                }
}
