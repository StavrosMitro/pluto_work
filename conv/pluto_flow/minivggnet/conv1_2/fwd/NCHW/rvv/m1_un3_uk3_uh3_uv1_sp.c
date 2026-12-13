/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=sp, LMUL=1, factors=(3, 3, 3, 1).
 * Peak physical vector registers=29.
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
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v27"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v27"
                                                             :: "f"(scalar_3) : "v3");
                                                asm volatile("vfmacc.vf v6, %0, v27"
                                                             :: "f"(scalar_6) : "v6");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v27"
                                                                 :: "f"(scalar_4) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                                 :: "f"(scalar_7) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v0, %0, v27"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v27"
                                                                 :: "f"(scalar_5) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v28"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v28"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v7, %0, v28"
                                                             :: "f"(scalar_6) : "v7");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v1, %0, v28"
                                                                 :: "f"(scalar_1) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v28"
                                                                 :: "f"(scalar_7) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v1, %0, v28"
                                                                 :: "f"(scalar_2) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v28"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v28"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v27"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v5, %0, v27"
                                                             :: "f"(scalar_3) : "v5");
                                                asm volatile("vfmacc.vf v8, %0, v27"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                                 :: "f"(scalar_1) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v27"
                                                                 :: "f"(scalar_4) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v2, %0, v27"
                                                                 :: "f"(scalar_2) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v27"
                                                                 :: "f"(scalar_5) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v28"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v12, %0, v28"
                                                             :: "f"(scalar_3) : "v12");
                                                asm volatile("vfmacc.vf v15, %0, v28"
                                                             :: "f"(scalar_6) : "v15");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v28"
                                                                 :: "f"(scalar_4) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                                 :: "f"(scalar_7) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v9, %0, v28"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v28"
                                                                 :: "f"(scalar_5) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v28"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v15");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v27"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v13, %0, v27"
                                                             :: "f"(scalar_3) : "v13");
                                                asm volatile("vfmacc.vf v16, %0, v27"
                                                             :: "f"(scalar_6) : "v16");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v10, %0, v27"
                                                                 :: "f"(scalar_1) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v27"
                                                                 :: "f"(scalar_7) : "v16");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v10, %0, v27"
                                                                 :: "f"(scalar_2) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v27"
                                                                 :: "f"(scalar_5) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v16");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v28"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v14, %0, v28"
                                                             :: "f"(scalar_3) : "v14");
                                                asm volatile("vfmacc.vf v17, %0, v28"
                                                             :: "f"(scalar_6) : "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                                 :: "f"(scalar_1) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v28"
                                                                 :: "f"(scalar_4) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                                 :: "f"(scalar_7) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v11, %0, v28"
                                                                 :: "f"(scalar_2) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v28"
                                                                 :: "f"(scalar_5) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v28"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
                                                }
                                                asm volatile("vfmacc.vf v18, %0, v27"
                                                             :: "f"(scalar_0) : "v18");
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 1 + r][w + s_lo]) : "v28", "memory");
                                                asm volatile("vfmacc.vf v21, %0, v27"
                                                             :: "f"(scalar_3) : "v21");
                                                asm volatile("vfmacc.vf v24, %0, v27"
                                                             :: "f"(scalar_6) : "v24");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                                 :: "f"(scalar_1) : "v18");
                                                    asm volatile("vfmacc.vf v21, %0, v27"
                                                                 :: "f"(scalar_4) : "v21");
                                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                                 :: "f"(scalar_7) : "v24");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v18, %0, v27"
                                                                 :: "f"(scalar_2) : "v18");
                                                    asm volatile("vfmacc.vf v21, %0, v27"
                                                                 :: "f"(scalar_5) : "v21");
                                                    asm volatile("vfmacc.vf v24, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v24");
                                                }
                                                asm volatile("vfmacc.vf v19, %0, v28"
                                                             :: "f"(scalar_0) : "v19");
                                                asm volatile("vle32.v v27, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 2 + r][w + s_lo]) : "v27", "memory");
                                                asm volatile("vfmacc.vf v22, %0, v28"
                                                             :: "f"(scalar_3) : "v22");
                                                asm volatile("vfmacc.vf v25, %0, v28"
                                                             :: "f"(scalar_6) : "v25");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v19, %0, v28"
                                                                 :: "f"(scalar_1) : "v19");
                                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                                 :: "f"(scalar_4) : "v22");
                                                    asm volatile("vfmacc.vf v25, %0, v28"
                                                                 :: "f"(scalar_7) : "v25");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v28, v28, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v28");
                                                    asm volatile("vfmacc.vf v19, %0, v28"
                                                                 :: "f"(scalar_2) : "v19");
                                                    asm volatile("vfmacc.vf v22, %0, v28"
                                                                 :: "f"(scalar_5) : "v22");
                                                    asm volatile("vfmacc.vf v25, %0, v28"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v25");
                                                }
                                                asm volatile("vfmacc.vf v20, %0, v27"
                                                             :: "f"(scalar_0) : "v20");
                                                asm volatile("vfmacc.vf v23, %0, v27"
                                                             :: "f"(scalar_3) : "v23");
                                                asm volatile("vfmacc.vf v26, %0, v27"
                                                             :: "f"(scalar_6) : "v26");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                                 :: "f"(scalar_1) : "v20");
                                                    asm volatile("vfmacc.vf v23, %0, v27"
                                                                 :: "f"(scalar_4) : "v23");
                                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                                 :: "f"(scalar_7) : "v26");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v27, v27, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v27");
                                                    asm volatile("vfmacc.vf v20, %0, v27"
                                                                 :: "f"(scalar_2) : "v20");
                                                    asm volatile("vfmacc.vf v23, %0, v27"
                                                                 :: "f"(scalar_5) : "v23");
                                                    asm volatile("vfmacc.vf v26, %0, v27"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v26");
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
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v10", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v9"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v9");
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
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v10"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v10"
                                                             :: "f"(scalar_6) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v10");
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
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_1) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_4) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_2) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v9"
                                                                 :: "f"(scalar_5) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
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
                                    avl -= 1 * vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v9", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_1) : "v0");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v0, %0, v9"
                                                                 :: "f"(scalar_2) : "v0");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v10"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v2, %0, v9"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v10"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v9"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v4, %0, v9"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v10"
                                                             :: "f"(scalar_0) : "v5");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + r][w + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(scalar_0) : "v6");
                                                asm volatile("vle32.v v10, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 1 + r][w + s_lo]) : "v10", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_1) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v6, %0, v9"
                                                                 :: "f"(scalar_2) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v7, %0, v10"
                                                             :: "f"(scalar_0) : "v7");
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&I[n + 2][c][h + 2 + r][w + s_lo]) : "v9", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_1) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v10, v10, %0"
                                                                 :: "f"(I[n + 2][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v10");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(scalar_2) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v8, %0, v9"
                                                             :: "f"(scalar_0) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_1) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v9, v9, %0"
                                                                 :: "f"(I[n + 2][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v9");
                                                    asm volatile("vfmacc.vf v8, %0, v9"
                                                                 :: "f"(scalar_2) : "v8");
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
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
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
                        for (int k = 16 * k_tile; k < 16 * k_tile + 15; k += 3) {
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v18"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v3, %0, v18"
                                                             :: "f"(scalar_3) : "v3");
                                                asm volatile("vfmacc.vf v6, %0, v18"
                                                             :: "f"(scalar_6) : "v6");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v18"
                                                                 :: "f"(scalar_4) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(scalar_7) : "v6");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v0, %0, v18"
                                                                 :: "f"(scalar_2) : "v0");
                                                    asm volatile("vfmacc.vf v3, %0, v18"
                                                                 :: "f"(scalar_5) : "v3");
                                                    asm volatile("vfmacc.vf v6, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v6");
                                                }
                                                asm volatile("vfmacc.vf v1, %0, v19"
                                                             :: "f"(scalar_0) : "v1");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n][c][h + 2 + r][w + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(scalar_3) : "v4");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(scalar_6) : "v7");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v1, %0, v19"
                                                                 :: "f"(scalar_1) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v19"
                                                                 :: "f"(scalar_7) : "v7");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v1, %0, v19"
                                                                 :: "f"(scalar_2) : "v1");
                                                    asm volatile("vfmacc.vf v4, %0, v19"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v7, %0, v19"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v7");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v18"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v5, %0, v18"
                                                             :: "f"(scalar_3) : "v5");
                                                asm volatile("vfmacc.vf v8, %0, v18"
                                                             :: "f"(scalar_6) : "v8");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(scalar_1) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                                 :: "f"(scalar_4) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(scalar_7) : "v8");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v2, %0, v18"
                                                                 :: "f"(scalar_2) : "v2");
                                                    asm volatile("vfmacc.vf v5, %0, v18"
                                                                 :: "f"(scalar_5) : "v5");
                                                    asm volatile("vfmacc.vf v8, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v8");
                                                }
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(scalar_0) : "v9");
                                                asm volatile("vle32.v v18, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s_lo]) : "v18", "memory");
                                                asm volatile("vfmacc.vf v12, %0, v19"
                                                             :: "f"(scalar_3) : "v12");
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(scalar_6) : "v15");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_1) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v19"
                                                                 :: "f"(scalar_4) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(scalar_7) : "v15");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v9, %0, v19"
                                                                 :: "f"(scalar_2) : "v9");
                                                    asm volatile("vfmacc.vf v12, %0, v19"
                                                                 :: "f"(scalar_5) : "v12");
                                                    asm volatile("vfmacc.vf v15, %0, v19"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v15");
                                                }
                                                asm volatile("vfmacc.vf v10, %0, v18"
                                                             :: "f"(scalar_0) : "v10");
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s_lo]) : "v19", "memory");
                                                asm volatile("vfmacc.vf v13, %0, v18"
                                                             :: "f"(scalar_3) : "v13");
                                                asm volatile("vfmacc.vf v16, %0, v18"
                                                             :: "f"(scalar_6) : "v16");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v10, %0, v18"
                                                                 :: "f"(scalar_1) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_4) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                                 :: "f"(scalar_7) : "v16");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v18, v18, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v18");
                                                    asm volatile("vfmacc.vf v10, %0, v18"
                                                                 :: "f"(scalar_2) : "v10");
                                                    asm volatile("vfmacc.vf v13, %0, v18"
                                                                 :: "f"(scalar_5) : "v13");
                                                    asm volatile("vfmacc.vf v16, %0, v18"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v16");
                                                }
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(scalar_0) : "v11");
                                                asm volatile("vfmacc.vf v14, %0, v19"
                                                             :: "f"(scalar_3) : "v14");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(scalar_6) : "v17");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(scalar_1) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v19"
                                                                 :: "f"(scalar_4) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(scalar_7) : "v17");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v19, v19, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v19");
                                                    asm volatile("vfmacc.vf v11, %0, v19"
                                                                 :: "f"(scalar_2) : "v11");
                                                    asm volatile("vfmacc.vf v14, %0, v19"
                                                                 :: "f"(scalar_5) : "v14");
                                                    asm volatile("vfmacc.vf v17, %0, v19"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v17");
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
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v7", "memory");
                                                asm volatile("vfmacc.vf v1, %0, v6"
                                                             :: "f"(scalar_3) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_6) : "v2");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(scalar_1) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(scalar_4) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_7) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + r][w + s_lo + 2 + vl - 1]) : "v6");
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
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_4) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_7) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v7"
                                                                 :: "f"(scalar_5) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k + 2][h][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k + 1][h][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k + 2][h][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                        }
                        {
                            const int k = 16 * k_tile + 15;
                            for (int h = 16 * h_tile; h < 16 * h_tile + 15; h += 3) {
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
                                    const size_t w = 32 - avl;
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
                                            if (s_lo <= s_hi) {
                                                const float scalar_0 = W[k][c][r][s_lo];
                                                const float scalar_1 = s_lo < s_hi ? W[k][c][r][s_lo + 1] : 0.0f;
                                                const float scalar_2 = s_lo + 1 < s_hi ? W[k][c][r][s_lo + 2] : 0.0f;
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n][c][h + r][w + s_lo]) : "v6", "memory");
                                                asm volatile("vfmacc.vf v0, %0, v6"
                                                             :: "f"(scalar_0) : "v0");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n][c][h + 1 + r][w + s_lo]) : "v7", "memory");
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
                                                             :: "r"(&I[n][c][h + 2 + r][w + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_1) : "v1");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v1, %0, v7"
                                                                 :: "f"(scalar_2) : "v1");
                                                }
                                                asm volatile("vfmacc.vf v2, %0, v6"
                                                             :: "f"(scalar_0) : "v2");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n + 1][c][h + r][w + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_1) : "v2");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(scalar_2) : "v2");
                                                }
                                                asm volatile("vfmacc.vf v3, %0, v7"
                                                             :: "f"(scalar_0) : "v3");
                                                asm volatile("vle32.v v6, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 1 + r][w + s_lo]) : "v6", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_1) : "v3");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + r][w + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v3, %0, v7"
                                                                 :: "f"(scalar_2) : "v3");
                                                }
                                                asm volatile("vfmacc.vf v4, %0, v6"
                                                             :: "f"(scalar_0) : "v4");
                                                asm volatile("vle32.v v7, (%0)"
                                                             :: "r"(&I[n + 1][c][h + 2 + r][w + s_lo]) : "v7", "memory");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 1 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_1) : "v4");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v6, v6, %0"
                                                                 :: "f"(I[n + 1][c][h + 1 + r][w + s_lo + 2 + vl - 1]) : "v6");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(scalar_2) : "v4");
                                                }
                                                asm volatile("vfmacc.vf v5, %0, v7"
                                                             :: "f"(scalar_0) : "v5");
                                                if (s_lo < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 1 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_1) : "v5");
                                                }
                                                if (s_lo + 1 < s_hi) {
                                                    asm volatile("vfslide1down.vf v7, v7, %0"
                                                                 :: "f"(I[n + 1][c][h + 2 + r][w + s_lo + 2 + vl - 1]) : "v7");
                                                    asm volatile("vfmacc.vf v5, %0, v7"
                                                                 :: "f"(scalar_2) : "v5");
                                                }
                                            }
                                        }
                                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][h][w]) : "memory");
                                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][k][h + 2][w]) : "memory");
                                    asm volatile("vse32.v v3, (%0)" :: "r"(&O[n + 1][k][h][w]) : "memory");
                                    asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][k][h + 1][w]) : "memory");
                                    asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][k][h + 2][w]) : "memory");
                                    avl -= 1 * vl;
                                }
                            }
                            {
                                const int h = 16 * h_tile + 15;
                                size_t avl = 32;
                                const size_t vl = full_vl;
                                while (avl >= 1 * vl) {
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
