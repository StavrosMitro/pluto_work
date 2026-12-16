/* conv1_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, plain, m1, block (1, 1, 31). */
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
        for (int n = 0; n < 32; n += 1) {
            for (int k = 0; k < 32; k += 1) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 31 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k][t + 3 * vl]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k][t + 4 * vl]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n][k][t + 5 * vl]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n][k][t + 6 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n][k][t + 7 * vl]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k][t + 8 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n][k][t + 9 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k][t + 10 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k][t + 11 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k][t + 12 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k][t + 13 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k][t + 14 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k][t + 15 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n][k][t + 16 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n][k][t + 17 * vl]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n][k][t + 18 * vl]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n][k][t + 19 * vl]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n][k][t + 20 * vl]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n][k][t + 21 * vl]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n][k][t + 22 * vl]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n][k][t + 23 * vl]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n][k][t + 24 * vl]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n][k][t + 25 * vl]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n][k][t + 26 * vl]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n][k][t + 27 * vl]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n][k][t + 28 * vl]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n][k][t + 29 * vl]) : "v29", "memory");
                    asm volatile("vle32.v v30, (%0)"
                                 :: "r"(&O[n][k][t + 30 * vl]) : "v30", "memory");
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
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v1, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v2, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 3 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v3, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 3 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 4 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v4, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v4");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 4 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 5 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v5, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v5");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 5 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 6 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v6, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v6");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 6 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 7 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v7, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v7");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 7 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 8 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v8, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v8");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 8 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v8");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 9 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v9, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v9");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 9 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 10 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v10, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v10");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 10 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 11 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v11, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v11");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 11 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 12 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v12, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v12");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 12 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v12");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 13 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v13, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v13");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 13 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v13");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 14 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v14, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v14");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 14 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v14");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 15 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v15, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v15");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 15 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v15");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 16 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v16, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v16");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 16 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v16");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 17 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v17, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v17");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 17 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v17");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 18 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v18, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v18");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 18 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v18");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 19 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v19, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v19");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 19 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v19");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 20 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v20, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v20");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 20 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v20");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 21 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v21, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v21");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 21 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v21");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 22 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v22, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v22");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 22 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v22");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 23 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v23, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v23");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 23 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v23");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 24 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v24, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v24");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 24 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v24");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 25 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v25, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v25");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 25 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v25");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 26 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v26, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v26");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 26 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v26");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 27 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v27, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v27");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 27 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v27");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 28 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v28, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v28");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 28 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v28");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 29 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v29, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v29");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 29 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v29");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 30 * vl + 34 * r + s]) : "v31", "memory");
                                asm volatile("vfmacc.vf v30, %0, v31"
                                             :: "f"(W[k][c][r][s]) : "v30");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 30 * vl + 34 * r + s + vl]) : "v31");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k][c][r][s + 1]) : "v30");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k][t + 3 * vl]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k][t + 4 * vl]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k][t + 5 * vl]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 6 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k][t + 7 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k][t + 8 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k][t + 9 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k][t + 10 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k][t + 11 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k][t + 12 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k][t + 13 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k][t + 14 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k][t + 15 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k][t + 16 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k][t + 17 * vl]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k][t + 18 * vl]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k][t + 19 * vl]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n][k][t + 20 * vl]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n][k][t + 21 * vl]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n][k][t + 22 * vl]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n][k][t + 23 * vl]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n][k][t + 24 * vl]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n][k][t + 25 * vl]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n][k][t + 26 * vl]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n][k][t + 27 * vl]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n][k][t + 28 * vl]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n][k][t + 29 * vl]) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(&O[n][k][t + 30 * vl]) : "memory");
                    avl -= 31 * vl;
                }
                if (avl >= 16 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k][t + 3 * vl]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k][t + 4 * vl]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n][k][t + 5 * vl]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n][k][t + 6 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n][k][t + 7 * vl]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k][t + 8 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n][k][t + 9 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k][t + 10 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k][t + 11 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k][t + 12 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k][t + 13 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k][t + 14 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k][t + 15 * vl]) : "v15", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v0, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v1, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v1, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v2, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 3 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v3, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 3 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v3, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 4 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v4, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v4");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 4 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 5 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v5, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v5");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 5 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 6 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v6, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v6");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 6 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 7 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v7, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v7");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 7 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 8 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v8, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v8");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 8 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v8");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 9 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v9, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v9");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 9 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 10 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v10, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v10");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 10 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v10");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 11 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v11, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v11");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 11 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v11, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v11");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 12 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v12, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v12");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 12 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v12");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 13 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v13, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v13");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 13 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v13, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v13");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 14 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v14, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v14");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 14 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v14");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 15 * vl + 34 * r + s]) : "v16", "memory");
                                asm volatile("vfmacc.vf v15, %0, v16"
                                             :: "f"(W[k][c][r][s]) : "v15");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 15 * vl + 34 * r + s + vl]) : "v16");
                                    asm volatile("vfmacc.vf v15, %0, v16"
                                                 :: "f"(W[k][c][r][s + 1]) : "v15");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k][t + 3 * vl]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k][t + 4 * vl]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k][t + 5 * vl]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 6 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k][t + 7 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k][t + 8 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k][t + 9 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k][t + 10 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k][t + 11 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k][t + 12 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k][t + 13 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k][t + 14 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k][t + 15 * vl]) : "memory");
                    avl -= 16 * vl;
                }
                if (avl >= 8 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k][t + 3 * vl]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k][t + 4 * vl]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n][k][t + 5 * vl]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n][k][t + 6 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n][k][t + 7 * vl]) : "v7", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v1, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v2, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 3 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v3, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 3 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 4 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v4");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 4 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 5 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v5, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v5");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 5 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v5");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 6 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v6, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v6");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 6 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 7 * vl + 34 * r + s]) : "v8", "memory");
                                asm volatile("vfmacc.vf v7, %0, v8"
                                             :: "f"(W[k][c][r][s]) : "v7");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 7 * vl + 34 * r + s + vl]) : "v8");
                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                 :: "f"(W[k][c][r][s + 1]) : "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k][t + 3 * vl]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k][t + 4 * vl]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k][t + 5 * vl]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 6 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k][t + 7 * vl]) : "memory");
                    avl -= 8 * vl;
                }
                if (avl >= 4 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k][t + 3 * vl]) : "v3", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v4", "memory");
                                asm volatile("vfmacc.vf v0, %0, v4"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v4");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v4", "memory");
                                asm volatile("vfmacc.vf v1, %0, v4"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v4");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s]) : "v4", "memory");
                                asm volatile("vfmacc.vf v2, %0, v4"
                                             :: "f"(W[k][c][r][s]) : "v2");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s + vl]) : "v4");
                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 3 * vl + 34 * r + s]) : "v4", "memory");
                                asm volatile("vfmacc.vf v3, %0, v4"
                                             :: "f"(W[k][c][r][s]) : "v3");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 3 * vl + 34 * r + s + vl]) : "v4");
                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k][t + 3 * vl]) : "memory");
                    avl -= 4 * vl;
                }
                if (avl >= 2 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v1", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v2", "memory");
                                asm volatile("vfmacc.vf v0, %0, v2"
                                             :: "f"(W[k][c][r][s]) : "v0");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v2");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                }
                            }
                            for (int s = s_lo; s <= s_hi; s += 2) {
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v2", "memory");
                                asm volatile("vfmacc.vf v1, %0, v2"
                                             :: "f"(W[k][c][r][s]) : "v1");
                                if (s < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v2");
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    avl -= 2 * vl;
                }
                if (avl >= 1 * vl) {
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
