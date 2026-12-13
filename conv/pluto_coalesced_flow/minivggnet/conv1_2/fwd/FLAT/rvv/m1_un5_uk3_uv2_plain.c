/* Generated from simple.c by ../generate_unrolls.py.
 * LMUL=1, factors=(5, 3, 2), peak vector registers=31.
 * The last factor counts output strips with independent vector accumulators.
 */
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
    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int n = 0; n < 32; ++n)
                for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k) {
                    size_t avl = min(512, 1088 - 512 * t_tile);
                    while (avl > 0) {
                        const size_t t = (size_t)min(1088, 512 * t_tile + 512) - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [bias] "f"(bias[k]), [output] "r"(&O[n][k][t])
                            : "v0", "memory");
                        avl -= vl;
                    }
                }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int t6 = 0; t6 <= 2; ++t6)
                for (int t7 = max(2 * t6, 3 * t6 - 1); t7 <= min(6, 3 * t6 + 2); ++t7) {
                    const int c_lo = max(max(0, ceild(16 * t7 - 3, 3)), 16 * t6 - 1);
                    const int c_hi = min(31, floord(16 * t7 + 15, 3));
                    const size_t tile_span = min(512, 1088 - 512 * t_tile);
                    for (int n = 0; n < 30; n += 5) {
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            size_t avl = tile_span;
                            while (avl > 0) {
                                const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                if (avl > 1 * vlmax) {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                    const size_t tail_vl = min(vl, avl - 1 * vl);
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 2][k][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][t]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 3][k][t]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 3][k + 1][t]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 3][k + 2][t]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 4][k][t]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 4][k + 1][t]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 4][k + 2][t]) : "v14", "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n][k][t + 1 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&O[n + 3][k][t + 1 * vl]) : "v24", "memory");
                                    asm volatile("vle32.v v25, (%0)"
                                                 :: "r"(&O[n + 3][k + 1][t + 1 * vl]) : "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&O[n + 3][k + 2][t + 1 * vl]) : "v26", "memory");
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&O[n + 4][k][t + 1 * vl]) : "v27", "memory");
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&O[n + 4][k + 1][t + 1 * vl]) : "v28", "memory");
                                    asm volatile("vle32.v v29, (%0)"
                                                 :: "r"(&O[n + 4][k + 2][t + 1 * vl]) : "v29", "memory");
                                    if (tail_vl == vl) {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v11");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v11");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v14");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v14");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v17");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v17");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v20");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v20");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v22");
                                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v23");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v23");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v24");
                                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v26");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 3][c][t + 1 * vl + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v24");
                                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v25");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v26");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v28");
                                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v29");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 4][c][t + 1 * vl + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v27");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v28");
                                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v29");
                                                    }
                                                }
                                            }
                                    } else {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v17");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v30");
                                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v17");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v19");
                                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v20");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v30");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v20");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v21");
                                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v22");
                                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v23");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v30");
                                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v23");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v24");
                                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v26");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 3][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v30");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v24");
                                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v25");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v26");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 1 * vl + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v28");
                                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v29");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 4][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v30");
                                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v27");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v28");
                                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v29");
                                                    }
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v11");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v11");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v30, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v30", "memory");
                                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                                 :: "f"(W[k][c][r][s]) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v14");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v30, v30, %0"
                                                                     :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v30");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v14");
                                                    }
                                                }
                                            }
                                    }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 3][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 4][k + 2][t]) : "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 3][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 3][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 3][k + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 4][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 4][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 4][k + 2][t + 1 * vl]) : "memory");
                                    avl -= 1 * vl + tail_vl;
                                } else {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 2][k][t]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][t]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][t]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 3][k][t]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 3][k + 1][t]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 3][k + 2][t]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 4][k][t]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 4][k + 1][t]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 4][k + 2][t]) : "v14", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                             t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                            const int r = t11 - 2 * c;
                                            const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                            const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v15"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v15"
                                                             :: "f"(W[k + 1][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v15"
                                                             :: "f"(W[k + 2][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v15");
                                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v15"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v15"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v15"
                                                             :: "f"(W[k + 2][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v15");
                                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v15"
                                                             :: "f"(W[k][c][r][s]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v15"
                                                             :: "f"(W[k + 1][c][r][s]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v15"
                                                             :: "f"(W[k + 2][c][r][s]) : "v8");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                                 :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v15");
                                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v9, %0, v15"
                                                             :: "f"(W[k][c][r][s]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v15"
                                                             :: "f"(W[k + 1][c][r][s]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v15"
                                                             :: "f"(W[k + 2][c][r][s]) : "v11");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                                 :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v15");
                                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v11");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v12, %0, v15"
                                                             :: "f"(W[k][c][r][s]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v15"
                                                             :: "f"(W[k + 1][c][r][s]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v15"
                                                             :: "f"(W[k + 2][c][r][s]) : "v14");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                                 :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v15");
                                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v12");
                                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v13");
                                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v14");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 3][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 4][k + 2][t]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            size_t avl = tile_span;
                            while (avl > 0) {
                                const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                if (avl > 1 * vlmax) {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                    const size_t tail_vl = min(vl, avl - 1 * vl);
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
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n][k][t + 1 * vl]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 3][k][t + 1 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 4][k][t + 1 * vl]) : "v9", "memory");
                                    if (tail_vl == vl) {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v1");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v1, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v3, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v4");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v4");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v5, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v7");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v7, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v7");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 3][c][t + 1 * vl + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v8, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 4][c][t + 1 * vl + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v9, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                    }
                                                }
                                            }
                                    } else {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v10");
                                                        asm volatile("vfmacc.vf v5, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v10");
                                                        asm volatile("vfmacc.vf v6, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v7");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v10");
                                                        asm volatile("vfmacc.vf v7, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v7");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 3][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v10");
                                                        asm volatile("vfmacc.vf v8, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 1 * vl + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 4][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v10");
                                                        asm volatile("vfmacc.vf v9, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                    }
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v0, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v1");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v1, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v2, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v3, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(W[k][c][r][s]) : "v4");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v10, v10, %0"
                                                                     :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v10");
                                                        asm volatile("vfmacc.vf v4, %0, v10"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v4");
                                                    }
                                                }
                                            }
                                    }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 3][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 4][k][t + 1 * vl]) : "memory");
                                    avl -= 1 * vl + tail_vl;
                                } else {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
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
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                             t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                            const int r = t11 - 2 * c;
                                            const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                            const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v5"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v5");
                                                    asm volatile("vfmacc.vf v0, %0, v5"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v0");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v5"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v5");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 2][c][t + 34 * r + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vf v2, %0, v5"
                                                             :: "f"(W[k][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 2][c][t + 34 * r + s + vl]) : "v5");
                                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v2");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 3][c][t + 34 * r + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v5"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 3][c][t + 34 * r + s + vl]) : "v5");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                }
                                            }
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 4][c][t + 34 * r + s]) : "v5", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v5"
                                                             :: "f"(W[k][c][r][s]) : "v4");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 4][c][t + 34 * r + s + vl]) : "v5");
                                                    asm volatile("vfmacc.vf v4, %0, v5"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v4");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                    }
                    {
                        const int n = 30;
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            size_t avl = tile_span;
                            while (avl > 0) {
                                const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                if (avl > 1 * vlmax) {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                    const size_t tail_vl = min(vl, avl - 1 * vl);
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n][k][t + 1 * vl]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v11", "memory");
                                    if (tail_vl == vl) {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v11");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v11");
                                                    }
                                                }
                                            }
                                    } else {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v8");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v12");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v8");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v11");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v12");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v11");
                                                    }
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n][c][t + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n][c][t + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(W[k + 1][c][r][s]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                                 :: "f"(W[k + 2][c][r][s]) : "v5");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v12, v12, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v12");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                    }
                                                }
                                            }
                                    }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                                    avl -= 1 * vl + tail_vl;
                                } else {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                             t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                            const int r = t11 - 2 * c;
                                            const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                            const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                            for (int s = s_lo; s <= s_hi; s += 2) {
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][t + 34 * r + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(W[k + 1][c][r][s]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(W[k + 2][c][r][s]) : "v2");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][t + 34 * r + s + vl]) : "v6");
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
                                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v6"
                                                             :: "f"(W[k][c][r][s]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(W[k + 1][c][r][s]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v6"
                                                             :: "f"(W[k + 2][c][r][s]) : "v5");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v6");
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(W[k + 1][c][r][s + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(W[k + 2][c][r][s + 1]) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            size_t avl = tile_span;
                            while (avl > 0) {
                                const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                                if (avl > 1 * vlmax) {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                    const size_t tail_vl = min(vl, avl - 1 * vl);
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v1", "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][t + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v3", "memory");
                                    if (tail_vl == vl) {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v1");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v4");
                                                        asm volatile("vfmacc.vf v1, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + vl]) : "v4");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + vl]) : "v4");
                                                        asm volatile("vfmacc.vf v3, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    }
                                                }
                                            }
                                    } else {
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n][c][t + 1 * vl + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v2");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v4");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v2");
                                                    }
                                                }
                                                for (int s = s_lo; s <= s_hi; s += 2) {
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v3");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s + tail_vl]) : "v4");
                                                        asm volatile("vfmacc.vf v3, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v3");
                                                    }
                                                }
                                            }
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                        for (int c = c_lo; c <= c_hi; ++c)
                                            for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                                 t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                                const int r = t11 - 2 * c;
                                                const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                                const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                                 :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(W[k][c][r][s]) : "v1");
                                                    if (s < s_hi) {
                                                        asm volatile("vfslide1down.vf v4, v4, %0"
                                                                     :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v4");
                                                        asm volatile("vfmacc.vf v1, %0, v4"
                                                                     :: "f"(W[k][c][r][s + 1]) : "v1");
                                                    }
                                                }
                                            }
                                    }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    if (tail_vl != vl) {
                                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                    }
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                                    avl -= 1 * vl + tail_vl;
                                } else {
                                    size_t vl;
                                    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][t]) : "v1", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                             t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                            const int r = t11 - 2 * c;
                                            const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                            const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                             :: "r"(&I[n + 1][c][t + 34 * r + s]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v2"
                                                             :: "f"(W[k][c][r][s]) : "v1");
                                                if (s < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(I[n + 1][c][t + 34 * r + s + vl]) : "v2");
                                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                                 :: "f"(W[k][c][r][s + 1]) : "v1");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                    avl -= vl;
                                }
                            }
                        }
                    }
                }
}
