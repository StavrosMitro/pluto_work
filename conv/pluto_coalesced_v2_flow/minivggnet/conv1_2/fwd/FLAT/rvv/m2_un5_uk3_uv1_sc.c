/* conv1_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, sc, m2, block (5, 3, 1). */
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
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(vlmax));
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
                            asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                            active_vl = vl;
                        }
                        asm volatile(
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            :
                            : [bias] "f"(bias[k]), [output] "r"(&O[n][k][t])
                            : "v0", "v1", "memory");
                        avl -= vl;
                    }
                }
    for (int t_tile = 0; t_tile < 3; ++t_tile) {
        const size_t tile_span = min(512, 1088 - 512 * t_tile);
        for (int n = 0; n < 30; n += 5) {
            for (int k = 0; k < 30; k += 3) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 3][k + 1][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 3][k + 2][t]) : "v22", "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 4][k + 1][t]) : "v26", "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 4][k + 2][t]) : "v28", "v29", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                const float scalar_6 = W[k + 2][c][r][s_lo];
                                const float scalar_7 = s_lo < s_hi ? W[k + 2][c][r][s_lo + 1] : 0.0f;
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v30"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v30"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v30"
                                             :: "f"(scalar_6) : "v4", "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v6, %0, v30"
                                             :: "f"(scalar_0) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v30"
                                             :: "f"(scalar_3) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v30"
                                             :: "f"(scalar_6) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_1) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(scalar_4) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_7) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_2) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(scalar_5) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10", "v11");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v12, %0, v30"
                                             :: "f"(scalar_0) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v30"
                                             :: "f"(scalar_3) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v30"
                                             :: "f"(scalar_6) : "v16", "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_1) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_4) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(scalar_7) : "v16", "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_2) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_5) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v16", "v17");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v18, %0, v30"
                                             :: "f"(scalar_0) : "v18", "v19");
                                asm volatile("vfmacc.vf v20, %0, v30"
                                             :: "f"(scalar_3) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v30"
                                             :: "f"(scalar_6) : "v22", "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(scalar_1) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_4) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_7) : "v22", "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(scalar_2) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_5) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v22", "v23");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v24, %0, v30"
                                             :: "f"(scalar_0) : "v24", "v25");
                                asm volatile("vfmacc.vf v26, %0, v30"
                                             :: "f"(scalar_3) : "v26", "v27");
                                asm volatile("vfmacc.vf v28, %0, v30"
                                             :: "f"(scalar_6) : "v28", "v29");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_1) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_4) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(scalar_7) : "v28", "v29");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_2) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_5) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v28", "v29");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 3][k + 2][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 4][k + 2][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 3][k + 1][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 3][k + 2][t]) : "v22", "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 4][k + 1][t]) : "v26", "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 4][k + 2][t]) : "v28", "v29", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                const float scalar_6 = W[k + 2][c][r][s_lo];
                                const float scalar_7 = s_lo < s_hi ? W[k + 2][c][r][s_lo + 1] : 0.0f;
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v30"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v30"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v30"
                                             :: "f"(scalar_6) : "v4", "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v6, %0, v30"
                                             :: "f"(scalar_0) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v30"
                                             :: "f"(scalar_3) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v30"
                                             :: "f"(scalar_6) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_1) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(scalar_4) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_7) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_2) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(scalar_5) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10", "v11");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v12, %0, v30"
                                             :: "f"(scalar_0) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v30"
                                             :: "f"(scalar_3) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v30"
                                             :: "f"(scalar_6) : "v16", "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_1) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_4) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(scalar_7) : "v16", "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_2) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_5) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v16", "v17");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v18, %0, v30"
                                             :: "f"(scalar_0) : "v18", "v19");
                                asm volatile("vfmacc.vf v20, %0, v30"
                                             :: "f"(scalar_3) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v30"
                                             :: "f"(scalar_6) : "v22", "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(scalar_1) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_4) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_7) : "v22", "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(scalar_2) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_5) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v22", "v23");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v24, %0, v30"
                                             :: "f"(scalar_0) : "v24", "v25");
                                asm volatile("vfmacc.vf v26, %0, v30"
                                             :: "f"(scalar_3) : "v26", "v27");
                                asm volatile("vfmacc.vf v28, %0, v30"
                                             :: "f"(scalar_6) : "v28", "v29");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_1) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_4) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(scalar_7) : "v28", "v29");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_2) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_5) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v28", "v29");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 3][k + 2][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 4][k + 2][t]) : "memory");
                }
            }
            {
                const int k = 30;
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 3][k + 1][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 4][k + 1][t]) : "v18", "v19", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v0, %0, v20"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v20"
                                             :: "f"(scalar_3) : "v2", "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v4, %0, v20"
                                             :: "f"(scalar_0) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v20"
                                             :: "f"(scalar_3) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_1) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_4) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_2) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_5) : "v6", "v7");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v8, %0, v20"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v20"
                                             :: "f"(scalar_3) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v12, %0, v20"
                                             :: "f"(scalar_0) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v20"
                                             :: "f"(scalar_3) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_1) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_4) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_2) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_5) : "v14", "v15");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v16, %0, v20"
                                             :: "f"(scalar_0) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v20"
                                             :: "f"(scalar_3) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_1) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(scalar_4) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_2) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(scalar_5) : "v18", "v19");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 3][k][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 3][k + 1][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 4][k][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 4][k + 1][t]) : "v18", "v19", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v0, %0, v20"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v20"
                                             :: "f"(scalar_3) : "v2", "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v4, %0, v20"
                                             :: "f"(scalar_0) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v20"
                                             :: "f"(scalar_3) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_1) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_4) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_2) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_5) : "v6", "v7");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v8, %0, v20"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v20"
                                             :: "f"(scalar_3) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 3][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v12, %0, v20"
                                             :: "f"(scalar_0) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v20"
                                             :: "f"(scalar_3) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_1) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_4) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 3][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_2) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_5) : "v14", "v15");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 4][c][t + 34 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v16, %0, v20"
                                             :: "f"(scalar_0) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v20"
                                             :: "f"(scalar_3) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_1) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(scalar_4) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 4][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_2) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(scalar_5) : "v18", "v19");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 3][k][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 3][k + 1][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 4][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 4][k + 1][t]) : "memory");
                }
            }
        }
        {
            const int n = 30;
            for (int k = 0; k < 30; k += 3) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v10", "v11", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                const float scalar_6 = W[k + 2][c][r][s_lo];
                                const float scalar_7 = s_lo < s_hi ? W[k + 2][c][r][s_lo + 1] : 0.0f;
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v12"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_6) : "v4", "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                asm volatile("vfmacc.vf v6, %0, v12"
                                             :: "f"(scalar_0) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_3) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v12"
                                             :: "f"(scalar_6) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_1) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_4) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(scalar_7) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_2) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_5) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10", "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v10", "v11", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                const float scalar_6 = W[k + 2][c][r][s_lo];
                                const float scalar_7 = s_lo < s_hi ? W[k + 2][c][r][s_lo + 1] : 0.0f;
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v12"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_6) : "v4", "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v12", "v13", "memory");
                                asm volatile("vfmacc.vf v6, %0, v12"
                                             :: "f"(scalar_0) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_3) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v12"
                                             :: "f"(scalar_6) : "v10", "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_1) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_4) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(scalar_7) : "v10", "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_2) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_5) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10", "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                }
            }
            {
                const int k = 30;
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "v7", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v8", "v9", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v8"
                                             :: "f"(scalar_3) : "v2", "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                }
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v8", "v9", "memory");
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(scalar_0) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v8"
                                             :: "f"(scalar_3) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_1) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_4) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_2) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_5) : "v6", "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m2, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v2", "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "v7", "memory");
                    for (int c = 0; c < 32; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                const float scalar_0 = W[k][c][r][s_lo];
                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                const float scalar_3 = W[k + 1][c][r][s_lo];
                                const float scalar_4 = s_lo < s_hi ? W[k + 1][c][r][s_lo + 1] : 0.0f;
                                const float scalar_5 = s_lo + 1 < s_hi ? W[k + 1][c][r][s_lo + 2] : 0.0f;
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v8", "v9", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v8"
                                             :: "f"(scalar_3) : "v2", "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                }
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v8", "v9", "memory");
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(scalar_0) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v8"
                                             :: "f"(scalar_3) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_1) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_4) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v8", "v9");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_2) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_5) : "v6", "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                }
            }
        }
    }
}
