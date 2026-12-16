/* conv2_1 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, sc, m1, block (3, 5, 2). */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][326];
float W[64][32][3][3];
float bias[64];
float O[32][64][288];

void fwd_FLAT(void)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));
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
    for (int t_tile = 0; t_tile < 1; ++t_tile) {
        const size_t tile_span = min(512, 288 - 512 * t_tile);
        for (int n = 0; n < 30; n += 3) {
            for (int k = 0; k < 60; k += 5) {
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 2 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n][k + 3][t + 1 * vl]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n][k + 4][t + 1 * vl]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t + 1 * vl]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t + 1 * vl]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t + 1 * vl]) : "v29", "memory");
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
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v0, %0, v30"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v30"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v30"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v0, %0, v30"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v30"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v5, %0, v30"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v30"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v30"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v5, %0, v30"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v30"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v10, %0, v30"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v30"
                                             :: "f"(scalar_3) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v30"
                                             :: "f"(scalar_6) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(scalar_7) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v10, %0, v30"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v30"
                                                 :: "f"(scalar_5) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v15, %0, v30"
                                             :: "f"(scalar_0) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v30"
                                             :: "f"(scalar_3) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v30"
                                             :: "f"(scalar_6) : "v17");
                                asm volatile("vfmacc.vf v18, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v18");
                                asm volatile("vfmacc.vf v19, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                 :: "f"(scalar_1) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(scalar_4) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                 :: "f"(scalar_7) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v15, %0, v30"
                                                 :: "f"(scalar_2) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v30"
                                                 :: "f"(scalar_5) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v19");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v20, %0, v30"
                                             :: "f"(scalar_0) : "v20");
                                asm volatile("vfmacc.vf v21, %0, v30"
                                             :: "f"(scalar_3) : "v21");
                                asm volatile("vfmacc.vf v22, %0, v30"
                                             :: "f"(scalar_6) : "v22");
                                asm volatile("vfmacc.vf v23, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v23");
                                asm volatile("vfmacc.vf v24, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v24");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_1) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                 :: "f"(scalar_4) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(scalar_7) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v24");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v20, %0, v30"
                                                 :: "f"(scalar_2) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v30"
                                                 :: "f"(scalar_5) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v24");
                                }
                                asm volatile("vle32.v v30, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 18 * r + s_lo]) : "v30", "memory");
                                asm volatile("vfmacc.vf v25, %0, v30"
                                             :: "f"(scalar_0) : "v25");
                                asm volatile("vfmacc.vf v26, %0, v30"
                                             :: "f"(scalar_3) : "v26");
                                asm volatile("vfmacc.vf v27, %0, v30"
                                             :: "f"(scalar_6) : "v27");
                                asm volatile("vfmacc.vf v28, %0, v30"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v28");
                                asm volatile("vfmacc.vf v29, %0, v30"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v29");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                 :: "f"(scalar_1) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_4) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                 :: "f"(scalar_7) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v29");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v30, v30, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v30");
                                    asm volatile("vfmacc.vf v25, %0, v30"
                                                 :: "f"(scalar_2) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v30"
                                                 :: "f"(scalar_5) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v30"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v30"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v30"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v29");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k + 4][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 1][k + 4][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 2][k + 4][t + 1 * vl]) : "memory");
                    avl -= 2 * vl;
                }
                if (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t]) : "v14", "memory");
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
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v0, %0, v15"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v15"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v15"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v5, %0, v15"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v15"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v15"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v10, %0, v15"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v15"
                                             :: "f"(scalar_3) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v15"
                                             :: "f"(scalar_6) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                 :: "f"(scalar_7) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                 :: "f"(scalar_5) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 2][k + 4][t]) : "v14", "memory");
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
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v0, %0, v15"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v15"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v15"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v0, %0, v15"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v15"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v5, %0, v15"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v15"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v15"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v5, %0, v15"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v15"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v15", "memory");
                                asm volatile("vfmacc.vf v10, %0, v15"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v15"
                                             :: "f"(scalar_3) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v15"
                                             :: "f"(scalar_6) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v15"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v15"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                 :: "f"(scalar_7) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v15, v15, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v15");
                                    asm volatile("vfmacc.vf v10, %0, v15"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v15"
                                                 :: "f"(scalar_5) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v15"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v15"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v15"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                }
            }
            {
                const int k = 60;
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 2 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k + 3][t + 1 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t + 1 * vl]) : "v23", "memory");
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
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v0, %0, v24"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v24"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v24"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v24"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v0, %0, v24"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v24"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v4, %0, v24"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v24"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v24"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v24"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v4, %0, v24"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v24"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v8, %0, v24"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v24"
                                             :: "f"(scalar_3) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v24"
                                             :: "f"(scalar_6) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v24"
                                                 :: "f"(scalar_4) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(scalar_7) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v8, %0, v24"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v24"
                                                 :: "f"(scalar_5) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v11");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v12, %0, v24"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v24"
                                             :: "f"(scalar_3) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v24"
                                             :: "f"(scalar_6) : "v14");
                                asm volatile("vfmacc.vf v15, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v24"
                                                 :: "f"(scalar_4) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(scalar_7) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v12, %0, v24"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v24"
                                                 :: "f"(scalar_5) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v15");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v16, %0, v24"
                                             :: "f"(scalar_0) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v24"
                                             :: "f"(scalar_3) : "v17");
                                asm volatile("vfmacc.vf v18, %0, v24"
                                             :: "f"(scalar_6) : "v18");
                                asm volatile("vfmacc.vf v19, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_1) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v24"
                                                 :: "f"(scalar_4) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(scalar_7) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v16, %0, v24"
                                                 :: "f"(scalar_2) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v24"
                                                 :: "f"(scalar_5) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v19");
                                }
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 18 * r + s_lo]) : "v24", "memory");
                                asm volatile("vfmacc.vf v20, %0, v24"
                                             :: "f"(scalar_0) : "v20");
                                asm volatile("vfmacc.vf v21, %0, v24"
                                             :: "f"(scalar_3) : "v21");
                                asm volatile("vfmacc.vf v22, %0, v24"
                                             :: "f"(scalar_6) : "v22");
                                asm volatile("vfmacc.vf v23, %0, v24"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(scalar_1) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v24"
                                                 :: "f"(scalar_4) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(scalar_7) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v24, v24, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v24");
                                    asm volatile("vfmacc.vf v20, %0, v24"
                                                 :: "f"(scalar_2) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v24"
                                                 :: "f"(scalar_5) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v24"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v24"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v23");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][k + 3][t + 1 * vl]) : "memory");
                    avl -= 2 * vl;
                }
                if (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v11", "memory");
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
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v12"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v12"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v12"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v12"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v12"
                                             :: "f"(scalar_3) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v12"
                                             :: "f"(scalar_6) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_4) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(scalar_7) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_5) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 3][t]) : "v11", "memory");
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
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v12"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v12"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v12"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v12"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 2][c][t + 18 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v12"
                                             :: "f"(scalar_3) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v12"
                                             :: "f"(scalar_6) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v12"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_4) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(scalar_7) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_5) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                }
            }
        }
        {
            const int n = 30;
            for (int k = 0; k < 60; k += 5) {
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 2 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 3][t + 1 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k + 4][t + 1 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t + 1 * vl]) : "v19", "memory");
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
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v20", "memory");
                                asm volatile("vfmacc.vf v0, %0, v20"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v20"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v20"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v20"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v0, %0, v20"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v20"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v20", "memory");
                                asm volatile("vfmacc.vf v5, %0, v20"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v20"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v20"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v5, %0, v20"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v20"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v5, %0, v20"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v20"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 18 * r + s_lo]) : "v20", "memory");
                                asm volatile("vfmacc.vf v10, %0, v20"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v20"
                                             :: "f"(scalar_3) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v20"
                                             :: "f"(scalar_6) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v20"
                                                 :: "f"(scalar_4) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(scalar_7) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v10, %0, v20"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v20"
                                                 :: "f"(scalar_5) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                }
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 18 * r + s_lo]) : "v20", "memory");
                                asm volatile("vfmacc.vf v15, %0, v20"
                                             :: "f"(scalar_0) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v20"
                                             :: "f"(scalar_3) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v20"
                                             :: "f"(scalar_6) : "v17");
                                asm volatile("vfmacc.vf v18, %0, v20"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v18");
                                asm volatile("vfmacc.vf v19, %0, v20"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v19");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v15, %0, v20"
                                                 :: "f"(scalar_1) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_4) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v20"
                                                 :: "f"(scalar_7) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v19");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v20, v20, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v20");
                                    asm volatile("vfmacc.vf v15, %0, v20"
                                                 :: "f"(scalar_2) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v20"
                                                 :: "f"(scalar_5) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v20"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v20"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v20"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v19");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 4][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 4][t + 1 * vl]) : "memory");
                    avl -= 2 * vl;
                }
                if (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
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
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v0, %0, v10"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v10"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v10"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v10"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v10"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v5, %0, v10"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v10"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v10"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v10"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v10"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 4][t]) : "v9", "memory");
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
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v0, %0, v10"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v10"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v10"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v10"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v10"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                }
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v5, %0, v10"
                                             :: "f"(scalar_0) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v10"
                                             :: "f"(scalar_3) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v10"
                                             :: "f"(scalar_6) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v10"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v10"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_1) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                 :: "f"(scalar_4) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                 :: "f"(scalar_7) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_2) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                 :: "f"(scalar_5) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                }
            }
            {
                const int k = 60;
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 2 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 3][t + 1 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "v15", "memory");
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
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v16", "memory");
                                asm volatile("vfmacc.vf v0, %0, v16"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v16"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v16"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v16"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v0, %0, v16"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v16"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v16", "memory");
                                asm volatile("vfmacc.vf v4, %0, v16"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v16"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v16"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v4, %0, v16"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 18 * r + s_lo]) : "v16", "memory");
                                asm volatile("vfmacc.vf v8, %0, v16"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v16"
                                             :: "f"(scalar_3) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v16"
                                             :: "f"(scalar_6) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                 :: "f"(scalar_4) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(scalar_7) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                 :: "f"(scalar_5) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v11");
                                }
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 18 * r + s_lo]) : "v16", "memory");
                                asm volatile("vfmacc.vf v12, %0, v16"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v16"
                                             :: "f"(scalar_3) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v16"
                                             :: "f"(scalar_6) : "v14");
                                asm volatile("vfmacc.vf v15, %0, v16"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 1 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v16"
                                                 :: "f"(scalar_4) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(scalar_7) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 18 * r + s_lo + 2 + vl - 1]) : "v16");
                                    asm volatile("vfmacc.vf v12, %0, v16"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v16"
                                                 :: "f"(scalar_5) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v16"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v16"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v15");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 3][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 3][t + 1 * vl]) : "memory");
                    avl -= 2 * vl;
                }
                if (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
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
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v8"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v8"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v8"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v8"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v8"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v8"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                    avl -= 1 * vl;
                }
                if (avl > 0) {
                    const size_t vl = avl;
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 3][t]) : "v7", "memory");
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
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v8"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v8"
                                             :: "f"(scalar_6) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v8"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(scalar_7) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                }
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n + 1][c][t + 18 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v8"
                                             :: "f"(scalar_3) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v8"
                                             :: "f"(scalar_6) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v8"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_4) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(scalar_7) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n + 1][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_5) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                }
            }
        }
    }
}
