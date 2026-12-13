/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sp, LMUL=1, factors=(3, 10, 1).
 * Peak physical vector registers=32.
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

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int t6 = 0; t6 <= 2; ++t6)
                for (int t7 = max(2 * t6, 3 * t6 - 1); t7 <= min(6, 3 * t6 + 2); ++t7) {
                    const int c_lo = max(max(0, ceild(16 * t7 - 3, 3)), 16 * t6 - 1);
                    const int c_hi = min(31, floord(16 * t7 + 15, 3));
                    const size_t tile_span = min(512, 1088 - 512 * t_tile);
                    for (int n = 0; n < 30; n += 3) {
                        for (int k = 16 * k_tile; k < 16 * k_tile + 10; k += 10) {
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
                                             :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][k + 6][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][k + 7][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][k + 8][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n][k + 9][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][k + 6][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][k + 7][t]) : "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 1][k + 8][t]) : "v18", "memory");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&O[n + 1][k + 9][t]) : "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&O[n + 2][k][t]) : "v20", "memory");
                                asm volatile("vle32.v v21, (%0)"
                                             :: "r"(&O[n + 2][k + 1][t]) : "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&O[n + 2][k + 2][t]) : "v22", "memory");
                                asm volatile("vle32.v v23, (%0)"
                                             :: "r"(&O[n + 2][k + 3][t]) : "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&O[n + 2][k + 4][t]) : "v24", "memory");
                                asm volatile("vle32.v v25, (%0)"
                                             :: "r"(&O[n + 2][k + 5][t]) : "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&O[n + 2][k + 6][t]) : "v26", "memory");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&O[n + 2][k + 7][t]) : "v27", "memory");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&O[n + 2][k + 8][t]) : "v28", "memory");
                                asm volatile("vle32.v v29, (%0)"
                                             :: "r"(&O[n + 2][k + 9][t]) : "v29", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                         :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v30", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                         :: "f"(scalar_0) : "v0");
                                            asm volatile("vle32.v v31, (%0)"
                                                         :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v31", "memory");
                                            asm volatile("vfmacc.vf v1, %0, v30"
                                                         :: "f"(scalar_3) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                         :: "f"(scalar_6) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v30"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v30"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v30"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v30"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                            }
                                            asm volatile("vfmacc.vf v10, %0, v31"
                                                         :: "f"(scalar_0) : "v10");
                                            asm volatile("vle32.v v30, (%0)"
                                                         :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v30", "memory");
                                            asm volatile("vfmacc.vf v11, %0, v31"
                                                         :: "f"(scalar_3) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v31"
                                                         :: "f"(scalar_6) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v31"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v31"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v31"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v31"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v31"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v17");
                                            asm volatile("vfmacc.vf v18, %0, v31"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v18");
                                            asm volatile("vfmacc.vf v19, %0, v31"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v19");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vf v10, %0, v31"
                                                             :: "f"(scalar_1) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v31"
                                                             :: "f"(scalar_4) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v31"
                                                             :: "f"(scalar_7) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v31"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v31"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v19");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vf v10, %0, v31"
                                                             :: "f"(scalar_2) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v31"
                                                             :: "f"(scalar_5) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v31"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v31"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v31"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v19");
                                            }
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
                                            asm volatile("vfmacc.vf v25, %0, v30"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v25");
                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v26");
                                            asm volatile("vfmacc.vf v27, %0, v30"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v27");
                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v28");
                                            asm volatile("vfmacc.vf v29, %0, v30"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v29");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v26");
                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v28");
                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v29");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v26");
                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v28");
                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v29");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 6][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 7][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 8][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 9][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 6][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 7][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 8][t]) : "memory");
                                asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 9][t]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                                asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k + 5][t]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 6][t]) : "memory");
                                asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 2][k + 7][t]) : "memory");
                                asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 8][t]) : "memory");
                                asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 2][k + 9][t]) : "memory");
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
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][k + 6][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][k + 7][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][k + 8][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n][k + 9][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][k + 6][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][k + 7][t]) : "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 1][k + 8][t]) : "v18", "memory");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&O[n + 1][k + 9][t]) : "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&O[n + 2][k][t]) : "v20", "memory");
                                asm volatile("vle32.v v21, (%0)"
                                             :: "r"(&O[n + 2][k + 1][t]) : "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&O[n + 2][k + 2][t]) : "v22", "memory");
                                asm volatile("vle32.v v23, (%0)"
                                             :: "r"(&O[n + 2][k + 3][t]) : "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&O[n + 2][k + 4][t]) : "v24", "memory");
                                asm volatile("vle32.v v25, (%0)"
                                             :: "r"(&O[n + 2][k + 5][t]) : "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&O[n + 2][k + 6][t]) : "v26", "memory");
                                asm volatile("vle32.v v27, (%0)"
                                             :: "r"(&O[n + 2][k + 7][t]) : "v27", "memory");
                                asm volatile("vle32.v v28, (%0)"
                                             :: "r"(&O[n + 2][k + 8][t]) : "v28", "memory");
                                asm volatile("vle32.v v29, (%0)"
                                             :: "r"(&O[n + 2][k + 9][t]) : "v29", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                         :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v30", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v30"
                                                         :: "f"(scalar_0) : "v0");
                                            asm volatile("vle32.v v31, (%0)"
                                                         :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v31", "memory");
                                            asm volatile("vfmacc.vf v1, %0, v30"
                                                         :: "f"(scalar_3) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v30"
                                                         :: "f"(scalar_6) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v30"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v30"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v30"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v30"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v30"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v30"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v30"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v5, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                            }
                                            asm volatile("vfmacc.vf v10, %0, v31"
                                                         :: "f"(scalar_0) : "v10");
                                            asm volatile("vle32.v v30, (%0)"
                                                         :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v30", "memory");
                                            asm volatile("vfmacc.vf v11, %0, v31"
                                                         :: "f"(scalar_3) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v31"
                                                         :: "f"(scalar_6) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v31"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v31"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v31"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v31"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v31"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v17");
                                            asm volatile("vfmacc.vf v18, %0, v31"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v18");
                                            asm volatile("vfmacc.vf v19, %0, v31"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v19");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vf v10, %0, v31"
                                                             :: "f"(scalar_1) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v31"
                                                             :: "f"(scalar_4) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v31"
                                                             :: "f"(scalar_7) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v31"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v31"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v19");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v31, v31, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v31");
                                                asm volatile("vfmacc.vf v10, %0, v31"
                                                             :: "f"(scalar_2) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v31"
                                                             :: "f"(scalar_5) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v31"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v31"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v31"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v19");
                                            }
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
                                            asm volatile("vfmacc.vf v25, %0, v30"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v25");
                                            asm volatile("vfmacc.vf v26, %0, v30"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v26");
                                            asm volatile("vfmacc.vf v27, %0, v30"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v27");
                                            asm volatile("vfmacc.vf v28, %0, v30"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v28");
                                            asm volatile("vfmacc.vf v29, %0, v30"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v29");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v26");
                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v28");
                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v29");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v30, v30, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v25, %0, v30"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v30"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v26");
                                                asm volatile("vfmacc.vf v27, %0, v30"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v27");
                                                asm volatile("vfmacc.vf v28, %0, v30"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v28");
                                                asm volatile("vfmacc.vf v29, %0, v30"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v29");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 6][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 7][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 8][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 9][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 6][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 7][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 8][t]) : "memory");
                                asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 9][t]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                                asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k + 5][t]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 6][t]) : "memory");
                                asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 2][k + 7][t]) : "memory");
                                asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 8][t]) : "memory");
                                asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 2][k + 9][t]) : "memory");
                            }
                        }
                        {
                            const int k = 16 * k_tile + 10;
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
                                             :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 2][k][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 2][k + 1][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 2][k + 2][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 2][k + 3][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 2][k + 4][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 2][k + 5][t]) : "v17", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                            asm volatile("vfmacc.vf v3, %0, v18"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v18"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v18"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_1) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v18"
                                                             :: "f"(scalar_4) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_7) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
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
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                            }
                                            asm volatile("vfmacc.vf v6, %0, v19"
                                                         :: "f"(scalar_0) : "v6");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v18", "memory");
                                            asm volatile("vfmacc.vf v7, %0, v19"
                                                         :: "f"(scalar_3) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v19"
                                                         :: "f"(scalar_6) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v19"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v19"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v19"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v11");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(scalar_1) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(scalar_4) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(scalar_7) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v11");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(scalar_2) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(scalar_5) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v11");
                                            }
                                            asm volatile("vfmacc.vf v12, %0, v18"
                                                         :: "f"(scalar_0) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v18"
                                                         :: "f"(scalar_3) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v18"
                                                         :: "f"(scalar_6) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v18"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v18"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v18"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v17");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_1) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_4) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(scalar_7) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v17");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_2) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_5) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v17");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][k + 5][t]) : "memory");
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
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 2][k][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 2][k + 1][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 2][k + 2][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 2][k + 3][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 2][k + 4][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 2][k + 5][t]) : "v17", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                            asm volatile("vfmacc.vf v3, %0, v18"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v18"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v18"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_1) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v18"
                                                             :: "f"(scalar_4) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_7) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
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
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                            }
                                            asm volatile("vfmacc.vf v6, %0, v19"
                                                         :: "f"(scalar_0) : "v6");
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&I[n + 2][c][t + 34 * r + s_lo]) : "v18", "memory");
                                            asm volatile("vfmacc.vf v7, %0, v19"
                                                         :: "f"(scalar_3) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v19"
                                                         :: "f"(scalar_6) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v19"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v19"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v19"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v11");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(scalar_1) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(scalar_4) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(scalar_7) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v11");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v19, v19, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v19");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(scalar_2) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(scalar_5) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v11");
                                            }
                                            asm volatile("vfmacc.vf v12, %0, v18"
                                                         :: "f"(scalar_0) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v18"
                                                         :: "f"(scalar_3) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v18"
                                                         :: "f"(scalar_6) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v18"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v18"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v18"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v17");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_1) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_4) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(scalar_7) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v17");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v18, v18, %0"
                                                             :: "f"(I[n + 2][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v18");
                                                asm volatile("vfmacc.vf v12, %0, v18"
                                                             :: "f"(scalar_2) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_5) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v18"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v18"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v18"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v17");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 1][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 2][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][k + 3][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][k + 4][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][k + 5][t]) : "memory");
                            }
                        }
                    }
                    {
                        const int n = 30;
                        for (int k = 16 * k_tile; k < 16 * k_tile + 10; k += 10) {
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
                                             :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][k + 6][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][k + 7][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][k + 8][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n][k + 9][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][k + 6][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][k + 7][t]) : "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 1][k + 8][t]) : "v18", "memory");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&O[n + 1][k + 9][t]) : "v19", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                         :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v20", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v20"
                                                         :: "f"(scalar_0) : "v0");
                                            asm volatile("vle32.v v21, (%0)"
                                                         :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v21", "memory");
                                            asm volatile("vfmacc.vf v1, %0, v20"
                                                         :: "f"(scalar_3) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v20"
                                                         :: "f"(scalar_6) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v20"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v20"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v20"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v20"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v20"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v20"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v20"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                            }
                                            asm volatile("vfmacc.vf v10, %0, v21"
                                                         :: "f"(scalar_0) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v21"
                                                         :: "f"(scalar_3) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v21"
                                                         :: "f"(scalar_6) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v21"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v21"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v21"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v21"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v21"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v17");
                                            asm volatile("vfmacc.vf v18, %0, v21"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v18");
                                            asm volatile("vfmacc.vf v19, %0, v21"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v19");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vf v10, %0, v21"
                                                             :: "f"(scalar_1) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v21"
                                                             :: "f"(scalar_4) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v21"
                                                             :: "f"(scalar_7) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v21"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v21"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v19");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vf v10, %0, v21"
                                                             :: "f"(scalar_2) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v21"
                                                             :: "f"(scalar_5) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v21"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v21"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v21"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v19");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 6][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 7][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 8][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 9][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 6][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 7][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 8][t]) : "memory");
                                asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 9][t]) : "memory");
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
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][k + 6][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][k + 7][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][k + 8][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n][k + 9][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][k + 6][t]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][k + 7][t]) : "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 1][k + 8][t]) : "v18", "memory");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&O[n + 1][k + 9][t]) : "v19", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                                         :: "r"(&I[n][c][t + 34 * r + s_lo]) : "v20", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v20"
                                                         :: "f"(scalar_0) : "v0");
                                            asm volatile("vle32.v v21, (%0)"
                                                         :: "r"(&I[n + 1][c][t + 34 * r + s_lo]) : "v21", "memory");
                                            asm volatile("vfmacc.vf v1, %0, v20"
                                                         :: "f"(scalar_3) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v20"
                                                         :: "f"(scalar_6) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v20"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v20"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v20"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v20"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v20"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v20"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v20"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v20, v20, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v5, %0, v20"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v20"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v20"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v20"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v20"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                            }
                                            asm volatile("vfmacc.vf v10, %0, v21"
                                                         :: "f"(scalar_0) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v21"
                                                         :: "f"(scalar_3) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v21"
                                                         :: "f"(scalar_6) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v21"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v21"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v21"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v21"
                                                         :: "f"(W[k + 6][c][r][s_lo]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v21"
                                                         :: "f"(W[k + 7][c][r][s_lo]) : "v17");
                                            asm volatile("vfmacc.vf v18, %0, v21"
                                                         :: "f"(W[k + 8][c][r][s_lo]) : "v18");
                                            asm volatile("vfmacc.vf v19, %0, v21"
                                                         :: "f"(W[k + 9][c][r][s_lo]) : "v19");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vf v10, %0, v21"
                                                             :: "f"(scalar_1) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v21"
                                                             :: "f"(scalar_4) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v21"
                                                             :: "f"(scalar_7) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v21"
                                                             :: "f"(W[k + 6][c][r][s_lo + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(W[k + 7][c][r][s_lo + 1]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v21"
                                                             :: "f"(W[k + 8][c][r][s_lo + 1]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(W[k + 9][c][r][s_lo + 1]) : "v19");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v21, v21, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v21");
                                                asm volatile("vfmacc.vf v10, %0, v21"
                                                             :: "f"(scalar_2) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v21"
                                                             :: "f"(scalar_5) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v21"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v21"
                                                             :: "f"(W[k + 6][c][r][s_lo + 2]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(W[k + 7][c][r][s_lo + 2]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v21"
                                                             :: "f"(W[k + 8][c][r][s_lo + 2]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(W[k + 9][c][r][s_lo + 2]) : "v19");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][k + 6][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][k + 7][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][k + 8][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n][k + 9][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 6][t]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 7][t]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 8][t]) : "memory");
                                asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 9][t]) : "memory");
                            }
                        }
                        {
                            const int k = 16 * k_tile + 10;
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
                                             :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][k + 2][t]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v11", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                            asm volatile("vfmacc.vf v3, %0, v12"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v12"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v12"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v12, v12, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_1) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v12"
                                                             :: "f"(scalar_4) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_7) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v12"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v12"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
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
                                                asm volatile("vfmacc.vf v3, %0, v12"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v12"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                            }
                                            asm volatile("vfmacc.vf v6, %0, v13"
                                                         :: "f"(scalar_0) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v13"
                                                         :: "f"(scalar_3) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v13"
                                                         :: "f"(scalar_6) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v13"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v13"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v13"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v11");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(scalar_1) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(scalar_4) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(scalar_7) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v11");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(scalar_2) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(scalar_5) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v11");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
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
                                             :: "r"(&O[n][k + 3][t]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][k + 4][t]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][k + 5][t]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][k][t]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][k + 1][t]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][k + 2][t]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][k + 3][t]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][k + 4][t]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][k + 5][t]) : "v11", "memory");
                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11) {
                                        const int r = t11 - 2 * c;
                                        const int s_lo = max(32 * t7, 2 * c + 2 * t11) - 2 * c - 2 * t11;
                                        const int s_hi = min(32 * t7 + 31, 2 * c + 2 * t11 + 2) - 2 * c - 2 * t11;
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
                                            asm volatile("vfmacc.vf v3, %0, v12"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v12"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v12"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v12, v12, %0"
                                                             :: "f"(I[n][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v12");
                                                asm volatile("vfmacc.vf v0, %0, v12"
                                                             :: "f"(scalar_1) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v12"
                                                             :: "f"(scalar_4) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v12"
                                                             :: "f"(scalar_7) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v12"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v12"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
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
                                                asm volatile("vfmacc.vf v3, %0, v12"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v12"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v12"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                            }
                                            asm volatile("vfmacc.vf v6, %0, v13"
                                                         :: "f"(scalar_0) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v13"
                                                         :: "f"(scalar_3) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v13"
                                                         :: "f"(scalar_6) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v13"
                                                         :: "f"(W[k + 3][c][r][s_lo]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v13"
                                                         :: "f"(W[k + 4][c][r][s_lo]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v13"
                                                         :: "f"(W[k + 5][c][r][s_lo]) : "v11");
                                            if (s_lo < s_hi) {
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 1 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(scalar_1) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(scalar_4) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(scalar_7) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(W[k + 3][c][r][s_lo + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(W[k + 4][c][r][s_lo + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(W[k + 5][c][r][s_lo + 1]) : "v11");
                                            }
                                            if (s_lo + 1 < s_hi) {
                                                asm volatile("vfslide1down.vf v13, v13, %0"
                                                             :: "f"(I[n + 1][c][t + 34 * r + s_lo + 2 + vl - 1]) : "v13");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(scalar_2) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(scalar_5) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(W[k + 3][c][r][s_lo + 2]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(W[k + 4][c][r][s_lo + 2]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(W[k + 5][c][r][s_lo + 2]) : "v11");
                                            }
                                        }
                                    }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][t]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][t]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][t]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][k + 5][t]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k][t]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 1][t]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 2][t]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 3][t]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][k + 4][t]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][k + 5][t]) : "memory");
                            }
                        }
                    }
                }
}
