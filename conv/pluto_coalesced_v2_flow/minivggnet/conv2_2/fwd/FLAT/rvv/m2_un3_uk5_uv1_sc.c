/* conv2_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, sc, m2, block (3, 5, 1). */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][326];
float W[64][64][3][3];
float bias[64];
float O[32][64][288];

void fwd_FLAT(void)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m2, ta, ma" : "=r"(vlmax));
    size_t active_vl = vlmax;
    const size_t full_vl = min(vlmax, 288u);

    for (int k_tile = 0; k_tile < 8; ++k_tile)
        for (int n = 0; n < 32; ++n)
            for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k) {
                size_t avl = 288;
                while (avl > 0) {
                    const size_t t = 288 - avl;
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
    for (int t_tile = 0; t_tile < 1; ++t_tile) {
        const size_t tile_span = min(512, 288 - 512 * t_tile);
        for (int n = 0; n < 30; n += 3) {
            for (int k = 0; k < 60; k += 5) {
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v22", "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v26", "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t]) : "v28", "v29", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v30"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v30"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v30"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v8", "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v8", "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v8", "v9");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v10, %0, v30"
                                             :: "f"(scalar_0) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v30"
                                             :: "f"(scalar_3) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v30"
                                             :: "f"(scalar_6) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_1) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_4) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_7) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_2) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_5) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v18", "v19");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v20, %0, v30"
                                             :: "f"(scalar_0) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v30"
                                             :: "f"(scalar_3) : "v22", "v23");
                                asm volatile("vfmacc.vf v24, %0, v30"
                                             :: "f"(scalar_6) : "v24", "v25");
                                asm volatile("vfmacc.vf v26, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v26", "v27");
                                asm volatile("vfmacc.vf v28, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v28", "v29");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_1) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_4) : "v22", "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_7) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v28", "v29");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_2) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_5) : "v22", "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v28", "v29");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v22", "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v26", "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t]) : "v28", "v29", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v30"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v30"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v30"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v8", "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v8", "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v8", "v9");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v10, %0, v30"
                                             :: "f"(scalar_0) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v30"
                                             :: "f"(scalar_3) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v30"
                                             :: "f"(scalar_6) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_1) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_4) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(scalar_7) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_2) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_5) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v18", "v19");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v30", "v31", "memory");
                                asm volatile("vfmacc.vf v20, %0, v30"
                                             :: "f"(scalar_0) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v30"
                                             :: "f"(scalar_3) : "v22", "v23");
                                asm volatile("vfmacc.vf v24, %0, v30"
                                             :: "f"(scalar_6) : "v24", "v25");
                                asm volatile("vfmacc.vf v26, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v26", "v27");
                                asm volatile("vfmacc.vf v28, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v28", "v29");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_1) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_4) : "v22", "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(scalar_7) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v28", "v29");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30", "v31");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_2) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_5) : "v22", "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v26", "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v28", "v29");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                }
            }
            {
                const int k = 60;
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v22", "v23", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v0, %0, v24"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v24"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v24"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v8, %0, v24"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v24"
                                             :: "f"(scalar_3) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v24"
                                             :: "f"(scalar_6) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(scalar_7) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v14", "v15");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v16, %0, v24"
                                             :: "f"(scalar_0) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v24"
                                             :: "f"(scalar_3) : "v18", "v19");
                                asm volatile("vfmacc.vf v20, %0, v24"
                                             :: "f"(scalar_6) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v22", "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_1) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(scalar_4) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(scalar_7) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v22", "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_2) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(scalar_5) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v22", "v23");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v18", "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v20", "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v22", "v23", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v0, %0, v24"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v24"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v24"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v8, %0, v24"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v24"
                                             :: "f"(scalar_3) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v24"
                                             :: "f"(scalar_6) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(scalar_7) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v14", "v15");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v24", "v25", "memory");
                                asm volatile("vfmacc.vf v16, %0, v24"
                                             :: "f"(scalar_0) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v24"
                                             :: "f"(scalar_3) : "v18", "v19");
                                asm volatile("vfmacc.vf v20, %0, v24"
                                             :: "f"(scalar_6) : "v20", "v21");
                                asm volatile("vfmacc.vf v22, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v22", "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_1) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(scalar_4) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(scalar_7) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v22", "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24", "v25");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_2) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(scalar_5) : "v18", "v19");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v22", "v23");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                }
            }
        }
        {
            const int n = 30;
            for (int k = 0; k < 60; k += 5) {
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v18", "v19", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v0, %0, v20"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v20"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v20"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v8", "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v8", "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v8", "v9");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v10, %0, v20"
                                             :: "f"(scalar_0) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v20"
                                             :: "f"(scalar_3) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v20"
                                             :: "f"(scalar_6) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_1) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_4) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_7) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_2) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_5) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v18", "v19");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v14", "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v16", "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v18", "v19", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v0, %0, v20"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v20"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v20"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                asm volatile("vfmacc.vf v8, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v8", "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v8", "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v8", "v9");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v20", "v21", "memory");
                                asm volatile("vfmacc.vf v10, %0, v20"
                                             :: "f"(scalar_0) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v20"
                                             :: "f"(scalar_3) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v20"
                                             :: "f"(scalar_6) : "v14", "v15");
                                asm volatile("vfmacc.vf v16, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v16", "v17");
                                asm volatile("vfmacc.vf v18, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v18", "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_1) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_4) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(scalar_7) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v18", "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20", "v21");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_2) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_5) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14", "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v18", "v19");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                }
            }
            {
                const int k = 60;
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v14", "v15", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v16", "v17", "memory");
                                asm volatile("vfmacc.vf v0, %0, v16"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v16"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v16"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                }
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v16", "v17", "memory");
                                asm volatile("vfmacc.vf v8, %0, v16"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v16"
                                             :: "f"(scalar_3) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v16"
                                             :: "f"(scalar_6) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(scalar_7) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v14", "v15");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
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
                                 :: "r"(&O[n][k + 3][t]) : "v6", "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v8", "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v10", "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v12", "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v14", "v15", "memory");
                    for (int c = 0; c < 64; ++c) {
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
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v16", "v17", "memory");
                                asm volatile("vfmacc.vf v0, %0, v16"
                                             :: "f"(scalar_0) : "v0", "v1");
                                asm volatile("vfmacc.vf v2, %0, v16"
                                             :: "f"(scalar_3) : "v2", "v3");
                                asm volatile("vfmacc.vf v4, %0, v16"
                                             :: "f"(scalar_6) : "v4", "v5");
                                asm volatile("vfmacc.vf v6, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v6", "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_1) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_4) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(scalar_7) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v6", "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_2) : "v0", "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_5) : "v2", "v3");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v4", "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v6", "v7");
                                }
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v16", "v17", "memory");
                                asm volatile("vfmacc.vf v8, %0, v16"
                                             :: "f"(scalar_0) : "v8", "v9");
                                asm volatile("vfmacc.vf v10, %0, v16"
                                             :: "f"(scalar_3) : "v10", "v11");
                                asm volatile("vfmacc.vf v12, %0, v16"
                                             :: "f"(scalar_6) : "v12", "v13");
                                asm volatile("vfmacc.vf v14, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v14", "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_1) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_4) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(scalar_7) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v14", "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16", "v17");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_2) : "v8", "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_5) : "v10", "v11");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12", "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v14", "v15");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                }
            }
        }
    }
}
