/* conv1_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, plain, m1, block (31, 1, 1). */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][1158];
float W[32][32][3][3];
float bias[32];
float O[32][32][1088];

void fwd_FLAT(void)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t full_vl = min(vlmax, 512u);

    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int n = 0; n < 32; ++n)
                for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k) {
                    size_t avl = min(512, 1088 - 512 * t_tile);
                    while (avl > 0) {
                        const size_t t = (size_t)min(1088, 512 * t_tile + 512) - avl;
                        const size_t vl = min(full_vl, avl);
                        if (active_vl != vl) {
                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                            active_vl = vl;
                        }
                        asm volatile(
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            :
                            : [bias] "f"(bias[k]), [output] "r"(&O[n][k][t])
                            : "v0", "memory");
                        avl -= vl;
                    }
                }
    for (int t_tile = 0; t_tile < 3; ++t_tile) {
        const size_t tile_span = min(512, 1088 - 512 * t_tile);
        for (int n = 0; n < 31; n += 31) {
            for (int k = 0; k < 32; k += 1) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 5][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 6][k][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 7][k][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 8][k][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 9][k][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 10][k][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 11][k][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 12][k][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 13][k][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 14][k][t]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 15][k][t]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 16][k][t]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 17][k][t]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 18][k][t]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n + 19][k][t]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 20][k][t]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n + 21][k][t]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 22][k][t]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n + 23][k][t]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 24][k][t]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n + 25][k][t]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 26][k][t]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n + 27][k][t]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 28][k][t]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n + 29][k][t]) : "v29", "memory");
                    asm volatile("vle32.v v30, (%0)"
                                 :: "r"(&O[n + 30][k][t]) : "v30", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v1, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v2, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v3, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v4, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v4");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 5][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v5, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v5");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 5][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 6][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v6, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v6");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 6][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 7][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v7, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v7");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 7][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 8][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v8, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v8");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 8][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v8");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 9][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v9, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v9");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 9][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 10][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v10, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v10");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 10][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 11][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v11, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v11");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 11][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 12][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v12, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v12");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 12][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v12");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 13][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v13, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v13");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 13][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v13");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 14][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v14, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v14");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 14][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v14");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 15][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v15, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v15");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 15][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v15");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 16][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v16, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v16");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 16][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v16");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 17][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v17, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v17");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 17][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v17");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 18][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v18, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v18");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 18][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v18");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 19][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v19, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v19");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 19][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v19");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 20][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v20, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v20");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 20][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v20");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 21][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v21, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v21");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 21][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v21");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 22][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v22, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v22");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 22][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v22");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 23][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v23, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v23");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 23][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v23");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 24][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v24, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v24");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 24][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v24");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 25][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v25, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v25");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 25][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v25");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 26][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v26, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v26");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 26][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v26");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 27][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v27, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v27");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 27][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v27");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 28][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v28, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v28");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 28][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v28");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 29][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v29, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v29");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 29][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v29");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 30][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v30, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v30");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 30][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v30");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 5][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 6][k][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 7][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 8][k][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 9][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 10][k][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 11][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 12][k][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 13][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 14][k][t]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 15][k][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 16][k][t]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 17][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 18][k][t]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 19][k][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 20][k][t]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 21][k][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 22][k][t]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 23][k][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 24][k][t]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 25][k][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 26][k][t]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 27][k][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 28][k][t]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 29][k][t]) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(&O[n + 30][k][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 5][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 6][k][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 7][k][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 8][k][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 9][k][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 10][k][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 11][k][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 12][k][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 13][k][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 14][k][t]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 15][k][t]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 16][k][t]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 17][k][t]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 18][k][t]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n + 19][k][t]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 20][k][t]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n + 21][k][t]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 22][k][t]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n + 23][k][t]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 24][k][t]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n + 25][k][t]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 26][k][t]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n + 27][k][t]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 28][k][t]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n + 29][k][t]) : "v29", "memory");
                    asm volatile("vle32.v v30, (%0)"
                                 :: "r"(&O[n + 30][k][t]) : "v30", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v1, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v2, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v3, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v4, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v4");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 5][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v5, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v5");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 5][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 6][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v6, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v6");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 6][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 7][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v7, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v7");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 7][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 8][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v8, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v8");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 8][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v8");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 9][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v9, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v9");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 9][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 10][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v10, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v10");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 10][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 11][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v11, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v11");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 11][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 12][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v12, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v12");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 12][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v12");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 13][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v13, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v13");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 13][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v13");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 14][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v14, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v14");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 14][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v14");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 15][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v15, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v15");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 15][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v15");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 16][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v16, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v16");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 16][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v16");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 17][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v17, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v17");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 17][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v17");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 18][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v18, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v18");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 18][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v18");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 19][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v19, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v19");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 19][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v19");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 20][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v20, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v20");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 20][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v20");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 21][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v21, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v21");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 21][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v21");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 22][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v22, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v22");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 22][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v22");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 23][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v23, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v23");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 23][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v23");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 24][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v24, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v24");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 24][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v24");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 25][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v25, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v25");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 25][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v25");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 26][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v26, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v26");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 26][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v26");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 27][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v27, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v27");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 27][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v27");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 28][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v28, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v28");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 28][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v28");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 29][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v29, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v29");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 29][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v29");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n + 30][c][t + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v30, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v30");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n + 30][c][t + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v30");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 5][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 6][k][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 7][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 8][k][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 9][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 10][k][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 11][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 12][k][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 13][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 14][k][t]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 15][k][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 16][k][t]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 17][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 18][k][t]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 19][k][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 20][k][t]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 21][k][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 22][k][t]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 23][k][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 24][k][t]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 25][k][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 26][k][t]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 27][k][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 28][k][t]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 29][k][t]) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(&O[n + 30][k][t]) : "memory");
                }
            }
        }
        {
            const int n = 31;
            for (int k = 0; k < 32; k += 1) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v1", "memory");
                                asm volatile("vfmacc.vf v0, %0, v1"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v1, v1, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v1");
                                    asm volatile("vfmacc.vf v0, %0, v1"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v1", "memory");
                                asm volatile("vfmacc.vf v0, %0, v1"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v1, v1, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v1");
                                    asm volatile("vfmacc.vf v0, %0, v1"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                }
            }
        }
    }
}
