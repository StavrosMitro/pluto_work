/* conv1_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, sp, m1, block (3, 3, 3). */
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
        for (int n = 0; n < 30; n += 3) {
            for (int k = 0; k < 30; k += 3) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 3 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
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
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n][k + 1][t + 2 * vl]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n][k + 2][t + 2 * vl]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n + 1][k][t + 2 * vl]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 2 * vl]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n + 2][k][t + 2 * vl]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 2 * vl]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t + 2 * vl]) : "v26", "memory");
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
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v27", "memory");
                                asm volatile("vfmacc.vf v0, %0, v27"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v28", "memory");
                                asm volatile("vfmacc.vf v1, %0, v27"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v27"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v27"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v28"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v27", "memory");
                                asm volatile("vfmacc.vf v4, %0, v28"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v28"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v3, %0, v28"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v28"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v3, %0, v28"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v28"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v27"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v28", "memory");
                                asm volatile("vfmacc.vf v7, %0, v27"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v27"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v27"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                }
                                asm volatile("vfmacc.vf v9, %0, v28"
                                             :: "f"(scalar_0) : "v9");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v27", "memory");
                                asm volatile("vfmacc.vf v10, %0, v28"
                                             :: "f"(scalar_3) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v28"
                                             :: "f"(scalar_6) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                 :: "f"(scalar_1) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v28"
                                                 :: "f"(scalar_4) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                 :: "f"(scalar_7) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                 :: "f"(scalar_2) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v28"
                                                 :: "f"(scalar_5) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v11");
                                }
                                asm volatile("vfmacc.vf v12, %0, v27"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s_lo]) : "v28", "memory");
                                asm volatile("vfmacc.vf v13, %0, v27"
                                             :: "f"(scalar_3) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v27"
                                             :: "f"(scalar_6) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                 :: "f"(scalar_4) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                 :: "f"(scalar_7) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v12, %0, v27"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                 :: "f"(scalar_5) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v27"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                }
                                asm volatile("vfmacc.vf v15, %0, v28"
                                             :: "f"(scalar_0) : "v15");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s_lo]) : "v27", "memory");
                                asm volatile("vfmacc.vf v16, %0, v28"
                                             :: "f"(scalar_3) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v28"
                                             :: "f"(scalar_6) : "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                 :: "f"(scalar_1) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                 :: "f"(scalar_4) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                 :: "f"(scalar_7) : "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                 :: "f"(scalar_2) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v28"
                                                 :: "f"(scalar_5) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                }
                                asm volatile("vfmacc.vf v18, %0, v27"
                                             :: "f"(scalar_0) : "v18");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&I[n + 1][c][t + 2 * vl + 34 * r + s_lo]) : "v28", "memory");
                                asm volatile("vfmacc.vf v19, %0, v27"
                                             :: "f"(scalar_3) : "v19");
                                asm volatile("vfmacc.vf v20, %0, v27"
                                             :: "f"(scalar_6) : "v20");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                 :: "f"(scalar_1) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                 :: "f"(scalar_4) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                 :: "f"(scalar_7) : "v20");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                 :: "f"(scalar_2) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v27"
                                                 :: "f"(scalar_5) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v20");
                                }
                                asm volatile("vfmacc.vf v21, %0, v28"
                                             :: "f"(scalar_0) : "v21");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&I[n + 2][c][t + 2 * vl + 34 * r + s_lo]) : "v27", "memory");
                                asm volatile("vfmacc.vf v22, %0, v28"
                                             :: "f"(scalar_3) : "v22");
                                asm volatile("vfmacc.vf v23, %0, v28"
                                             :: "f"(scalar_6) : "v23");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v21, %0, v28"
                                                 :: "f"(scalar_1) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                 :: "f"(scalar_4) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v28"
                                                 :: "f"(scalar_7) : "v23");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v28");
                                    asm volatile("vfmacc.vf v21, %0, v28"
                                                 :: "f"(scalar_2) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                 :: "f"(scalar_5) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v28"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v23");
                                }
                                asm volatile("vfmacc.vf v24, %0, v27"
                                             :: "f"(scalar_0) : "v24");
                                asm volatile("vfmacc.vf v25, %0, v27"
                                             :: "f"(scalar_3) : "v25");
                                asm volatile("vfmacc.vf v26, %0, v27"
                                             :: "f"(scalar_6) : "v26");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 2][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                 :: "f"(scalar_1) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                 :: "f"(scalar_4) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                 :: "f"(scalar_7) : "v26");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                 :: "f"(I[n + 2][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v27");
                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                 :: "f"(scalar_2) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v27"
                                                 :: "f"(scalar_5) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v26");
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
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n][k + 2][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 1][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 1][k + 2][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 2][t + 2 * vl]) : "memory");
                    avl -= 3 * vl;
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
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 2][t + 1 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "v17", "memory");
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
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v0, %0, v18"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v1, %0, v18"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v18"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v19"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v4, %0, v19"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v19"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v18"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v7, %0, v18"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v18"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                }
                                asm volatile("vfmacc.vf v9, %0, v19"
                                             :: "f"(scalar_0) : "v9");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v10, %0, v19"
                                             :: "f"(scalar_3) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v19"
                                             :: "f"(scalar_6) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                 :: "f"(scalar_1) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_4) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(scalar_7) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                 :: "f"(scalar_2) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_5) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v11");
                                }
                                asm volatile("vfmacc.vf v12, %0, v18"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v13, %0, v18"
                                             :: "f"(scalar_3) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v18"
                                             :: "f"(scalar_6) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_4) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(scalar_7) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_5) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                }
                                asm volatile("vfmacc.vf v15, %0, v19"
                                             :: "f"(scalar_0) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v19"
                                             :: "f"(scalar_3) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v19"
                                             :: "f"(scalar_6) : "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_1) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                 :: "f"(scalar_4) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                 :: "f"(scalar_7) : "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_2) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                 :: "f"(scalar_5) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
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
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][k + 2][t + 1 * vl]) : "memory");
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
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v0, %0, v9"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v1, %0, v9"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v9"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v10"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v4, %0, v10"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v10"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v9"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v9"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v9"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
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
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v0, %0, v9"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v10", "memory");
                                asm volatile("vfmacc.vf v1, %0, v9"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v9"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v10"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v4, %0, v10"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v10"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v10");
                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v9"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v9"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v9"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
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
                }
            }
            {
                const int k = 30;
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 3 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 1][t + 2 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n + 1][k][t + 2 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 2][k][t + 2 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 2 * vl]) : "v17", "memory");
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
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v0, %0, v18"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v1, %0, v18"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v19"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v3, %0, v19"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v2, %0, v19"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v2, %0, v19"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v18"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v5, %0, v18"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v4, %0, v18"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v4, %0, v18"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                 :: "f"(scalar_5) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v19"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v7, %0, v19"
                                             :: "f"(scalar_3) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v6, %0, v19"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v19"
                                                 :: "f"(scalar_4) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v6, %0, v19"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v19"
                                                 :: "f"(scalar_5) : "v7");
                                }
                                asm volatile("vfmacc.vf v8, %0, v18"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v9, %0, v18"
                                             :: "f"(scalar_3) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v18"
                                                 :: "f"(scalar_4) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v18"
                                                 :: "f"(scalar_5) : "v9");
                                }
                                asm volatile("vfmacc.vf v10, %0, v19"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v11, %0, v19"
                                             :: "f"(scalar_3) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(scalar_4) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(scalar_5) : "v11");
                                }
                                asm volatile("vfmacc.vf v12, %0, v18"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 2 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v13, %0, v18"
                                             :: "f"(scalar_3) : "v13");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_4) : "v13");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_5) : "v13");
                                }
                                asm volatile("vfmacc.vf v14, %0, v19"
                                             :: "f"(scalar_0) : "v14");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n + 2][c][t + 2 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v15, %0, v19"
                                             :: "f"(scalar_3) : "v15");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v14, %0, v19"
                                                 :: "f"(scalar_1) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_4) : "v15");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v14, %0, v19"
                                                 :: "f"(scalar_2) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_5) : "v15");
                                }
                                asm volatile("vfmacc.vf v16, %0, v18"
                                             :: "f"(scalar_0) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v18"
                                             :: "f"(scalar_3) : "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                 :: "f"(scalar_1) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v18"
                                                 :: "f"(scalar_4) : "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n + 2][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                 :: "f"(scalar_2) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v18"
                                                 :: "f"(scalar_5) : "v17");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][k + 1][t + 2 * vl]) : "memory");
                    avl -= 3 * vl;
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
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 2][k][t + 1 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "v11", "memory");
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
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v1, %0, v12"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v13"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v3, %0, v13"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v2, %0, v13"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v2, %0, v13"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v5, %0, v12"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_5) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v13"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v7, %0, v13"
                                             :: "f"(scalar_3) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v6, %0, v13"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                 :: "f"(scalar_4) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v6, %0, v13"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                 :: "f"(scalar_5) : "v7");
                                }
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 2][c][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v9, %0, v12"
                                             :: "f"(scalar_3) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_4) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_5) : "v9");
                                }
                                asm volatile("vfmacc.vf v10, %0, v13"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v13"
                                             :: "f"(scalar_3) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(scalar_4) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 2][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(scalar_5) : "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][t + 1 * vl]) : "memory");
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
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v5", "memory");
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
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v0, %0, v6"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v7", "memory");
                                asm volatile("vfmacc.vf v1, %0, v6"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v7"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v3, %0, v7"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v2, %0, v7"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v2, %0, v7"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v6"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v6"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_5) : "v5");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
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
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 2][k][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 2][k + 1][t]) : "v5", "memory");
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
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v0, %0, v6"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v7", "memory");
                                asm volatile("vfmacc.vf v1, %0, v6"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v7"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v3, %0, v7"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v2, %0, v7"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v2, %0, v7"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v6"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v6"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                 :: "f"(scalar_5) : "v5");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                }
            }
        }
        {
            const int n = 30;
            for (int k = 0; k < 30; k += 3) {
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 3 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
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
                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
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
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 1][t + 2 * vl]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k + 2][t + 2 * vl]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n + 1][k][t + 2 * vl]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t + 2 * vl]) : "v17", "memory");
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
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v0, %0, v18"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v1, %0, v18"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v18"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v18"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v19"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v4, %0, v19"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v19"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v3, %0, v19"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v18"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v7, %0, v18"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v18"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v18"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                }
                                asm volatile("vfmacc.vf v9, %0, v19"
                                             :: "f"(scalar_0) : "v9");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s_lo]) : "v18", "memory");
                                asm volatile("vfmacc.vf v10, %0, v19"
                                             :: "f"(scalar_3) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v19"
                                             :: "f"(scalar_6) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                 :: "f"(scalar_1) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_4) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(scalar_7) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                 :: "f"(scalar_2) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v19"
                                                 :: "f"(scalar_5) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v11");
                                }
                                asm volatile("vfmacc.vf v12, %0, v18"
                                             :: "f"(scalar_0) : "v12");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&I[n + 1][c][t + 2 * vl + 34 * r + s_lo]) : "v19", "memory");
                                asm volatile("vfmacc.vf v13, %0, v18"
                                             :: "f"(scalar_3) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v18"
                                             :: "f"(scalar_6) : "v14");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_1) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_4) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(scalar_7) : "v14");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                    asm volatile("vfmacc.vf v12, %0, v18"
                                                 :: "f"(scalar_2) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                 :: "f"(scalar_5) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v18"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                }
                                asm volatile("vfmacc.vf v15, %0, v19"
                                             :: "f"(scalar_0) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v19"
                                             :: "f"(scalar_3) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v19"
                                             :: "f"(scalar_6) : "v17");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_1) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                 :: "f"(scalar_4) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                 :: "f"(scalar_7) : "v17");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                 :: "f"(scalar_2) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v19"
                                                 :: "f"(scalar_5) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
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
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 2][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 2][t + 2 * vl]) : "memory");
                    avl -= 3 * vl;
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
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v1, %0, v12"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v12"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v13"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v4, %0, v13"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v13"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v13"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v13"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v13"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v12"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v7, %0, v12"
                                             :: "f"(scalar_3) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_6) : "v8");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(scalar_4) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_7) : "v8");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                 :: "f"(scalar_5) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                }
                                asm volatile("vfmacc.vf v9, %0, v13"
                                             :: "f"(scalar_0) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v13"
                                             :: "f"(scalar_3) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v13"
                                             :: "f"(scalar_6) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                 :: "f"(scalar_1) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_4) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(scalar_7) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v9, %0, v13"
                                                 :: "f"(scalar_2) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_5) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v11");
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
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 2][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 2][t + 1 * vl]) : "memory");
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
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v0, %0, v6"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v7", "memory");
                                asm volatile("vfmacc.vf v1, %0, v6"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v6"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v7"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v7"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v7"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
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
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n + 1][k + 2][t]) : "v5", "memory");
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
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v6", "memory");
                                asm volatile("vfmacc.vf v0, %0, v6"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v7", "memory");
                                asm volatile("vfmacc.vf v1, %0, v6"
                                             :: "f"(scalar_3) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v6"
                                             :: "f"(scalar_6) : "v2");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_4) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(scalar_7) : "v2");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v6");
                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                 :: "f"(scalar_5) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                }
                                asm volatile("vfmacc.vf v3, %0, v7"
                                             :: "f"(scalar_0) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v7"
                                             :: "f"(scalar_3) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v7"
                                             :: "f"(scalar_6) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_1) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                 :: "f"(scalar_4) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                 :: "f"(scalar_7) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v7");
                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                 :: "f"(scalar_2) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                 :: "f"(scalar_5) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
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
                }
            }
            {
                const int k = 30;
                size_t avl = tile_span;
                const size_t vl = full_vl;
                while (avl >= 3 * vl) {
                    const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v7", "memory");
                    asm volatile("vle32.v v8, (%0)"
                                 :: "r"(&O[n][k][t + 2 * vl]) : "v8", "memory");
                    asm volatile("vle32.v v9, (%0)"
                                 :: "r"(&O[n][k + 1][t + 2 * vl]) : "v9", "memory");
                    asm volatile("vle32.v v10, (%0)"
                                 :: "r"(&O[n + 1][k][t + 2 * vl]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "v11", "memory");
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
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v0, %0, v12"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v1, %0, v12"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v13"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v3, %0, v13"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v2, %0, v13"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v2, %0, v13"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v13"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v12"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v5, %0, v12"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                 :: "f"(scalar_5) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v13"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&I[n][c][t + 2 * vl + 34 * r + s_lo]) : "v12", "memory");
                                asm volatile("vfmacc.vf v7, %0, v13"
                                             :: "f"(scalar_3) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v6, %0, v13"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                 :: "f"(scalar_4) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v6, %0, v13"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v13"
                                                 :: "f"(scalar_5) : "v7");
                                }
                                asm volatile("vfmacc.vf v8, %0, v12"
                                             :: "f"(scalar_0) : "v8");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&I[n + 1][c][t + 2 * vl + 34 * r + s_lo]) : "v13", "memory");
                                asm volatile("vfmacc.vf v9, %0, v12"
                                             :: "f"(scalar_3) : "v9");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_1) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_4) : "v9");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v12, v12, %0"
                                                 :: "f"(I[n][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v12");
                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                 :: "f"(scalar_2) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                 :: "f"(scalar_5) : "v9");
                                }
                                asm volatile("vfmacc.vf v10, %0, v13"
                                             :: "f"(scalar_0) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v13"
                                             :: "f"(scalar_3) : "v11");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_1) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(scalar_4) : "v11");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v13, v13, %0"
                                                 :: "f"(I[n + 1][c][t + 2 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                    asm volatile("vfmacc.vf v10, %0, v13"
                                                 :: "f"(scalar_2) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v13"
                                                 :: "f"(scalar_5) : "v11");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 1][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t + 2 * vl]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 1][t + 2 * vl]) : "memory");
                    avl -= 3 * vl;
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
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
                    asm volatile("vle32.v v4, (%0)"
                                 :: "r"(&O[n][k][t + 1 * vl]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)"
                                 :: "r"(&O[n][k + 1][t + 1 * vl]) : "v5", "memory");
                    asm volatile("vle32.v v6, (%0)"
                                 :: "r"(&O[n + 1][k][t + 1 * vl]) : "v6", "memory");
                    asm volatile("vle32.v v7, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "v7", "memory");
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
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v0, %0, v8"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v1, %0, v8"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v9"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&I[n][c][t + 1 * vl + 34 * r + s_lo]) : "v8", "memory");
                                asm volatile("vfmacc.vf v3, %0, v9"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v9"
                                                 :: "f"(scalar_5) : "v3");
                                }
                                asm volatile("vfmacc.vf v4, %0, v8"
                                             :: "f"(scalar_0) : "v4");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&I[n + 1][c][t + 1 * vl + 34 * r + s_lo]) : "v9", "memory");
                                asm volatile("vfmacc.vf v5, %0, v8"
                                             :: "f"(scalar_3) : "v5");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_1) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_4) : "v5");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v8, v8, %0"
                                                 :: "f"(I[n][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v8");
                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                 :: "f"(scalar_2) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                 :: "f"(scalar_5) : "v5");
                                }
                                asm volatile("vfmacc.vf v6, %0, v9"
                                             :: "f"(scalar_0) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v9"
                                             :: "f"(scalar_3) : "v7");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 1 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_1) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_4) : "v7");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                 :: "f"(I[n + 1][c][t + 1 * vl + 34 * r + s_lo + 2 + vl - 1]) : "v9");
                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                 :: "f"(scalar_2) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                 :: "f"(scalar_5) : "v7");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 1][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t + 1 * vl]) : "memory");
                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t + 1 * vl]) : "memory");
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
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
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
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v4", "memory");
                                asm volatile("vfmacc.vf v0, %0, v4"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v5", "memory");
                                asm volatile("vfmacc.vf v1, %0, v4"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v5"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v5"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v5");
                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v5");
                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                 :: "f"(scalar_5) : "v3");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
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
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    asm volatile("vle32.v v2, (%0)"
                                 :: "r"(&O[n + 1][k][t]) : "v2", "memory");
                    asm volatile("vle32.v v3, (%0)"
                                 :: "r"(&O[n + 1][k + 1][t]) : "v3", "memory");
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
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v4", "memory");
                                asm volatile("vfmacc.vf v0, %0, v4"
                                             :: "f"(scalar_0) : "v0");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v5", "memory");
                                asm volatile("vfmacc.vf v1, %0, v4"
                                             :: "f"(scalar_3) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v4");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(scalar_1) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(scalar_4) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                 :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v4");
                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                 :: "f"(scalar_2) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                 :: "f"(scalar_5) : "v1");
                                }
                                asm volatile("vfmacc.vf v2, %0, v5"
                                             :: "f"(scalar_0) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v5"
                                             :: "f"(scalar_3) : "v3");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v5");
                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                 :: "f"(scalar_1) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                 :: "f"(scalar_4) : "v3");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                 :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v5");
                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                 :: "f"(scalar_2) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                 :: "f"(scalar_5) : "v3");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                }
            }
        }
    }
}
