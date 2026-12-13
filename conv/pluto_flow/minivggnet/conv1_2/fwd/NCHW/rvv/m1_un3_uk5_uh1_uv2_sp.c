/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sp, LMUL=1, factors=(3, 5, 1, 2).
 * Peak physical vector registers=32.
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
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(full_vl) : "r"((size_t)32));

    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int n = 0; n < 32; ++n)
            for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k)
                for (int h = 0; h < 32; ++h) {
                    size_t avl = 32;
                    while (avl > 0) {
                        const size_t w = 32 - avl;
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

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int h_tile = 0; h_tile < 2; ++h_tile)
            for (int t7 = 0; t7 <= 2; ++t7)
                for (int t8 = max(2 * t7, 3 * t7 - 1); t8 <= min(6, 3 * t7 + 2); ++t8) {
                    const int c_lo = max(max(0, ceild(16 * t8 - 3, 3)), 16 * t7 - 1);
                    const int c_hi = min(31, floord(16 * t8 + 15, 3));
                    for (int n = 0; n < 30; n += 3) {
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 5) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 16; h += 1) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 2 * vl) {
                                    const size_t w = 32 - avl;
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
                                                 :: "r"(&O[n + 1][k][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h][w]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h][w]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 2][k + 3][h][w]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 2][k + 4][h][w]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n][k][h][w + 1 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w + 1 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w + 1 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&O[n][k + 3][h][w + 1 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&O[n][k + 4][h][w + 1 * vl]) : "v19", "memory");
                                    asm volatile("vle32.v v20, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "v20", "memory");
                                    asm volatile("vle32.v v21, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w + 1 * vl]) : "v21", "memory");
                                    asm volatile("vle32.v v22, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w + 1 * vl]) : "v22", "memory");
                                    asm volatile("vle32.v v23, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w + 1 * vl]) : "v23", "memory");
                                    asm volatile("vle32.v v24, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w + 1 * vl]) : "v24", "memory");
                                    asm volatile("vle32.v v25, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w + 1 * vl]) : "v25", "memory");
                                    asm volatile("vle32.v v26, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h][w + 1 * vl]) : "v26", "memory");
                                    asm volatile("vle32.v v27, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h][w + 1 * vl]) : "v27", "memory");
                                    asm volatile("vle32.v v28, (%0)"
                                                 :: "r"(&O[n + 2][k + 3][h][w + 1 * vl]) : "v28", "memory");
                                    asm volatile("vle32.v v29, (%0)"
                                                 :: "r"(&O[n + 2][k + 4][h][w + 1 * vl]) : "v29", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v30", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v30"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v31", "memory");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v30");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v5, %0, v31"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v30", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v31"
                                                             :: "f"(scalar_3) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v31"
                                                             :: "f"(scalar_6) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                                 :: "f"(scalar_1) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                                 :: "f"(scalar_7) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                                 :: "f"(scalar_5) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v30"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + 1 * vl + s_lo]) : "v31", "memory");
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
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v30");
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
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v15, %0, v31"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vle32.v v30, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + 1 * vl + s_lo]) : "v30", "memory");
                                                asm volatile("vfmacc.vf v16, %0, v31"
                                                             :: "f"(scalar_3) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v31"
                                                             :: "f"(scalar_6) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v19");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                                 :: "f"(scalar_1) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                                 :: "f"(scalar_7) : "v17");
                                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v19");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                                 :: "f"(scalar_2) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                                 :: "f"(scalar_5) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v19");
                                                }
                                                asm volatile("vfmacc.vf v20, %0, v30"
                                                             :: "f"(scalar_0) : "v20");
                                                asm volatile("vle32.v v31, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + 1 * vl + s_lo]) : "v31", "memory");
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
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v30");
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
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v30");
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
                                                asm volatile("vfmacc.vf v25, %0, v31"
                                                             :: "f"(scalar_0) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v31"
                                                             :: "f"(scalar_3) : "v26");
                                                asm volatile("vfmacc.vf v27, %0, v31"
                                                             :: "f"(scalar_6) : "v27");
                                                asm volatile("vfmacc.vf v28, %0, v31"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v28");
                                                asm volatile("vfmacc.vf v29, %0, v31"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v29");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                                 :: "f"(scalar_1) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                                 :: "f"(scalar_4) : "v26");
                                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                                 :: "f"(scalar_7) : "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v28");
                                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v29");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v31");
                                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                                 :: "f"(scalar_2) : "v25");
                                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                                 :: "f"(scalar_5) : "v26");
                                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v27");
                                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v28");
                                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v29");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k + 1][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k + 2][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k + 3][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k + 4][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 1][k + 1][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 1][k + 2][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 1][k + 3][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 1][k + 4][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][k + 1][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n + 2][k + 2][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n + 2][k + 3][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n + 2][k + 4][h][w + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                 :: "r"(&O[n + 1][k][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n + 2][k + 1][h][w]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n + 2][k + 2][h][w]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n + 2][k + 3][h][w]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n + 2][k + 4][h][w]) : "v14", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v15"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v16, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v16", "memory");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v15");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v15");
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
                                                asm volatile("vfmacc.vf v5, %0, v16"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v15, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v15", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v16"
                                                             :: "f"(scalar_3) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v16"
                                                             :: "f"(scalar_6) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v16"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v16"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                                 :: "f"(scalar_1) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                                 :: "f"(scalar_7) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v16, v16, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v16");
                                                    asm volatile("vfmacc.vf v5, %0, v16"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v16"
                                                                 :: "f"(scalar_5) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v16"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v16"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v16"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                                }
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
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v15");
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
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v15");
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
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][k + 4][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 16; h += 1) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 2 * vl) {
                                    const size_t w = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n][k][h][w + 1 * vl]) : "v3", "memory");
                                    asm volatile("vle32.v v4, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "v4", "memory");
                                    asm volatile("vle32.v v5, (%0)"
                                                 :: "r"(&O[n + 2][k][h][w + 1 * vl]) : "v5", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v7"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + 1 * vl + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + 1 * vl + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + 1 * vl + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_0) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 2][k][h][w + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v3", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v3"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v4", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v4"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v3"
                                                             :: "f"(scalar_0) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n + 2][k][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                    {
                        const int n = 30;
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 5) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 16; h += 1) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 2 * vl) {
                                    const size_t w = 32 - avl;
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
                                                 :: "r"(&O[n + 1][k][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w]) : "v9", "memory");
                                    asm volatile("vle32.v v10, (%0)"
                                                 :: "r"(&O[n][k][h][w + 1 * vl]) : "v10", "memory");
                                    asm volatile("vle32.v v11, (%0)"
                                                 :: "r"(&O[n][k + 1][h][w + 1 * vl]) : "v11", "memory");
                                    asm volatile("vle32.v v12, (%0)"
                                                 :: "r"(&O[n][k + 2][h][w + 1 * vl]) : "v12", "memory");
                                    asm volatile("vle32.v v13, (%0)"
                                                 :: "r"(&O[n][k + 3][h][w + 1 * vl]) : "v13", "memory");
                                    asm volatile("vle32.v v14, (%0)"
                                                 :: "r"(&O[n][k + 4][h][w + 1 * vl]) : "v14", "memory");
                                    asm volatile("vle32.v v15, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "v15", "memory");
                                    asm volatile("vle32.v v16, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w + 1 * vl]) : "v16", "memory");
                                    asm volatile("vle32.v v17, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w + 1 * vl]) : "v17", "memory");
                                    asm volatile("vle32.v v18, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w + 1 * vl]) : "v18", "memory");
                                    asm volatile("vle32.v v19, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w + 1 * vl]) : "v19", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v20", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v20"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v21", "memory");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v20");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v5, %0, v21"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v20, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + 1 * vl + s_lo]) : "v20", "memory");
                                                asm volatile("vfmacc.vf v6, %0, v21"
                                                             :: "f"(scalar_3) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v21"
                                                             :: "f"(scalar_6) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v5, %0, v21"
                                                                 :: "f"(scalar_1) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v21"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v21"
                                                                 :: "f"(scalar_7) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v21"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v21"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v5, %0, v21"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v21"
                                                                 :: "f"(scalar_5) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v21"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v21"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v21"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v20"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v21, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + 1 * vl + s_lo]) : "v21", "memory");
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
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v20");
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
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v20");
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
                                                asm volatile("vfmacc.vf v15, %0, v21"
                                                             :: "f"(scalar_0) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v21"
                                                             :: "f"(scalar_3) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v21"
                                                             :: "f"(scalar_6) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v21"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v21"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v19");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v15, %0, v21"
                                                                 :: "f"(scalar_1) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v21"
                                                                 :: "f"(scalar_4) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v21"
                                                                 :: "f"(scalar_7) : "v17");
                                                    asm volatile("vfmacc.vf v18, %0, v21"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v21"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v19");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v21, v21, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v21");
                                                    asm volatile("vfmacc.vf v15, %0, v21"
                                                                 :: "f"(scalar_2) : "v15");
                                                    asm volatile("vfmacc.vf v16, %0, v21"
                                                                 :: "f"(scalar_5) : "v16");
                                                    asm volatile("vfmacc.vf v17, %0, v21"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                                    asm volatile("vfmacc.vf v18, %0, v21"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v18");
                                                    asm volatile("vfmacc.vf v19, %0, v21"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v19");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 1][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k + 2][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 3][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 4][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][k + 1][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][k + 2][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 1][k + 3][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 1][k + 4][h][w + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                 :: "r"(&O[n + 1][k][h][w]) : "v5", "memory");
                                    asm volatile("vle32.v v6, (%0)"
                                                 :: "r"(&O[n + 1][k + 1][h][w]) : "v6", "memory");
                                    asm volatile("vle32.v v7, (%0)"
                                                 :: "r"(&O[n + 1][k + 2][h][w]) : "v7", "memory");
                                    asm volatile("vle32.v v8, (%0)"
                                                 :: "r"(&O[n + 1][k + 3][h][w]) : "v8", "memory");
                                    asm volatile("vle32.v v9, (%0)"
                                                 :: "r"(&O[n + 1][k + 4][h][w]) : "v9", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v10", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v10"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v11, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v11", "memory");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v10");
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
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v10");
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
                                                asm volatile("vfmacc.vf v5, %0, v11"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v11"
                                                             :: "f"(scalar_3) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v11"
                                                             :: "f"(scalar_6) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v11"
                                                             :: "f"(W[k + 3][c][r][s_lo]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v11"
                                                             :: "f"(W[k + 4][c][r][s_lo]) : "v9");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v11, v11, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v11");
                                                    asm volatile("vfmacc.vf v5, %0, v11"
                                                                 :: "f"(scalar_1) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v11"
                                                                 :: "f"(scalar_4) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v11"
                                                                 :: "f"(scalar_7) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v11"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v11"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v9");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v11, v11, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v11");
                                                    asm volatile("vfmacc.vf v5, %0, v11"
                                                                 :: "f"(scalar_2) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v11"
                                                                 :: "f"(scalar_5) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v11"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v11"
                                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v11"
                                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v9");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][k + 4][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][k + 3][h][w]) : "memory");
                                    asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][k + 4][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 16; h += 1) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 2 * vl) {
                                    const size_t w = 32 - avl;
                                    asm volatile("vle32.v v0, (%0)"
                                                 :: "r"(&O[n][k][h][w]) : "v0", "memory");
                                    asm volatile("vle32.v v1, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w]) : "v1", "memory");
                                    asm volatile("vle32.v v2, (%0)"
                                                 :: "r"(&O[n][k][h][w + 1 * vl]) : "v2", "memory");
                                    asm volatile("vle32.v v3, (%0)"
                                                 :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "v3", "memory");
                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13) {
                                            const int r = t13 - 2 * c;
                                            const int s_lo = max(32 * t8, 2 * c + 2 * t13) - 2 * c - 2 * t13;
                                            const int s_hi = min(32 * t8 + 31, 2 * c + 2 * t13 + 2) - 2 * c - 2 * t13;
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v4", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v4"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v5", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v5"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v4, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + 1 * vl + s_lo]) : "v4", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v4"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v5, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + 1 * vl + s_lo]) : "v5", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v4, v4, %0"
                                                                 :: "f"(I[n][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v4");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v5"
                                                             :: "f"(scalar_0) : "v3");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 1 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v5, v5, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + 1 * vl + s_lo + 2 + vl - 1]) : "v5");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h][w + 1 * vl]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w + 1 * vl]) : "memory");
                                    avl -= 2 * vl;
                                }
                                if (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v2, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v2", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v2"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v3, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v3", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v2");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v3"
                                                             :: "f"(scalar_0) : "v1");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v3, v3, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v3");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                    }
                }
}
