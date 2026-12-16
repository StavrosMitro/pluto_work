/* conv2_2 fwd/FLAT, v2 one reduction pass, Pluto tiles n/32, k/1024, t/512, q/4088, sc, m1, block (1, 31, 1). */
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
        for (int n = 0; n < 32; n += 1) {
            for (int k = 0; k < 62; k += 31) {
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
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
                                 :: "r"(&O[n][k + 10][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 11][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k + 12][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 13][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k + 14][t]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k + 15][t]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n][k + 16][t]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n][k + 17][t]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n][k + 18][t]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n][k + 19][t]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n][k + 20][t]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n][k + 21][t]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n][k + 22][t]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n][k + 23][t]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n][k + 24][t]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n][k + 25][t]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n][k + 26][t]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n][k + 27][t]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n][k + 28][t]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n][k + 29][t]) : "v29", "memory");
                    asm volatile("vle32.v v30, (%0)"
                                 :: "r"(&O[n][k + 30][t]) : "v30", "memory");
                    for (int c = 0; c < 64; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v31"
                                             :: "f"(W[k][c][r][s_lo]) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v31"
                                             :: "f"(W[k + 1][c][r][s_lo]) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v31"
                                             :: "f"(W[k + 2][c][r][s_lo]) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v31"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v31"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v31"
                                             :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v31"
                                             :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v31"
                                             :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v31"
                                             :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v31"
                                             :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v31"
                                             :: "f"(W[k + 10][c][r][s_lo]) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v31"
                                             :: "f"(W[k + 11][c][r][s_lo]) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v31"
                                             :: "f"(W[k + 12][c][r][s_lo]) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v31"
                                             :: "f"(W[k + 13][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v31"
                                             :: "f"(W[k + 14][c][r][s_lo]) : "v14");
                                asm volatile("vfmacc.vf v15, %0, v31"
                                             :: "f"(W[k + 15][c][r][s_lo]) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v31"
                                             :: "f"(W[k + 16][c][r][s_lo]) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v31"
                                             :: "f"(W[k + 17][c][r][s_lo]) : "v17");
                                asm volatile("vfmacc.vf v18, %0, v31"
                                             :: "f"(W[k + 18][c][r][s_lo]) : "v18");
                                asm volatile("vfmacc.vf v19, %0, v31"
                                             :: "f"(W[k + 19][c][r][s_lo]) : "v19");
                                asm volatile("vfmacc.vf v20, %0, v31"
                                             :: "f"(W[k + 20][c][r][s_lo]) : "v20");
                                asm volatile("vfmacc.vf v21, %0, v31"
                                             :: "f"(W[k + 21][c][r][s_lo]) : "v21");
                                asm volatile("vfmacc.vf v22, %0, v31"
                                             :: "f"(W[k + 22][c][r][s_lo]) : "v22");
                                asm volatile("vfmacc.vf v23, %0, v31"
                                             :: "f"(W[k + 23][c][r][s_lo]) : "v23");
                                asm volatile("vfmacc.vf v24, %0, v31"
                                             :: "f"(W[k + 24][c][r][s_lo]) : "v24");
                                asm volatile("vfmacc.vf v25, %0, v31"
                                             :: "f"(W[k + 25][c][r][s_lo]) : "v25");
                                asm volatile("vfmacc.vf v26, %0, v31"
                                             :: "f"(W[k + 26][c][r][s_lo]) : "v26");
                                asm volatile("vfmacc.vf v27, %0, v31"
                                             :: "f"(W[k + 27][c][r][s_lo]) : "v27");
                                asm volatile("vfmacc.vf v28, %0, v31"
                                             :: "f"(W[k + 28][c][r][s_lo]) : "v28");
                                asm volatile("vfmacc.vf v29, %0, v31"
                                             :: "f"(W[k + 29][c][r][s_lo]) : "v29");
                                asm volatile("vfmacc.vf v30, %0, v31"
                                             :: "f"(W[k + 30][c][r][s_lo]) : "v30");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s_lo + 1]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k + 1][c][r][s_lo + 1]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k + 2][c][r][s_lo + 1]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k + 10][c][r][s_lo + 1]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k + 11][c][r][s_lo + 1]) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k + 12][c][r][s_lo + 1]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k + 13][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k + 14][c][r][s_lo + 1]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k + 15][c][r][s_lo + 1]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k + 16][c][r][s_lo + 1]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k + 17][c][r][s_lo + 1]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k + 18][c][r][s_lo + 1]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k + 19][c][r][s_lo + 1]) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k + 20][c][r][s_lo + 1]) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k + 21][c][r][s_lo + 1]) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k + 22][c][r][s_lo + 1]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k + 23][c][r][s_lo + 1]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k + 24][c][r][s_lo + 1]) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k + 25][c][r][s_lo + 1]) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k + 26][c][r][s_lo + 1]) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k + 27][c][r][s_lo + 1]) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k + 28][c][r][s_lo + 1]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k + 29][c][r][s_lo + 1]) : "v29");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k + 30][c][r][s_lo + 1]) : "v30");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s_lo + 2]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k + 1][c][r][s_lo + 2]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k + 10][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k + 11][c][r][s_lo + 2]) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k + 12][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k + 13][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k + 14][c][r][s_lo + 2]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k + 15][c][r][s_lo + 2]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k + 16][c][r][s_lo + 2]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k + 17][c][r][s_lo + 2]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k + 18][c][r][s_lo + 2]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k + 19][c][r][s_lo + 2]) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k + 20][c][r][s_lo + 2]) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k + 21][c][r][s_lo + 2]) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k + 22][c][r][s_lo + 2]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k + 23][c][r][s_lo + 2]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k + 24][c][r][s_lo + 2]) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k + 25][c][r][s_lo + 2]) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k + 26][c][r][s_lo + 2]) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k + 27][c][r][s_lo + 2]) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k + 28][c][r][s_lo + 2]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k + 29][c][r][s_lo + 2]) : "v29");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k + 30][c][r][s_lo + 2]) : "v30");
                                }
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
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 10][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 11][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k + 12][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 13][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 14][t]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k + 15][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k + 16][t]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k + 17][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k + 18][t]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k + 19][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n][k + 20][t]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n][k + 21][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n][k + 22][t]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n][k + 23][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n][k + 24][t]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n][k + 25][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n][k + 26][t]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n][k + 27][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n][k + 28][t]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n][k + 29][t]) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(&O[n][k + 30][t]) : "memory");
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
                                 :: "r"(&O[n][k + 10][t]) : "v10", "memory");
                    asm volatile("vle32.v v11, (%0)"
                                 :: "r"(&O[n][k + 11][t]) : "v11", "memory");
                    asm volatile("vle32.v v12, (%0)"
                                 :: "r"(&O[n][k + 12][t]) : "v12", "memory");
                    asm volatile("vle32.v v13, (%0)"
                                 :: "r"(&O[n][k + 13][t]) : "v13", "memory");
                    asm volatile("vle32.v v14, (%0)"
                                 :: "r"(&O[n][k + 14][t]) : "v14", "memory");
                    asm volatile("vle32.v v15, (%0)"
                                 :: "r"(&O[n][k + 15][t]) : "v15", "memory");
                    asm volatile("vle32.v v16, (%0)"
                                 :: "r"(&O[n][k + 16][t]) : "v16", "memory");
                    asm volatile("vle32.v v17, (%0)"
                                 :: "r"(&O[n][k + 17][t]) : "v17", "memory");
                    asm volatile("vle32.v v18, (%0)"
                                 :: "r"(&O[n][k + 18][t]) : "v18", "memory");
                    asm volatile("vle32.v v19, (%0)"
                                 :: "r"(&O[n][k + 19][t]) : "v19", "memory");
                    asm volatile("vle32.v v20, (%0)"
                                 :: "r"(&O[n][k + 20][t]) : "v20", "memory");
                    asm volatile("vle32.v v21, (%0)"
                                 :: "r"(&O[n][k + 21][t]) : "v21", "memory");
                    asm volatile("vle32.v v22, (%0)"
                                 :: "r"(&O[n][k + 22][t]) : "v22", "memory");
                    asm volatile("vle32.v v23, (%0)"
                                 :: "r"(&O[n][k + 23][t]) : "v23", "memory");
                    asm volatile("vle32.v v24, (%0)"
                                 :: "r"(&O[n][k + 24][t]) : "v24", "memory");
                    asm volatile("vle32.v v25, (%0)"
                                 :: "r"(&O[n][k + 25][t]) : "v25", "memory");
                    asm volatile("vle32.v v26, (%0)"
                                 :: "r"(&O[n][k + 26][t]) : "v26", "memory");
                    asm volatile("vle32.v v27, (%0)"
                                 :: "r"(&O[n][k + 27][t]) : "v27", "memory");
                    asm volatile("vle32.v v28, (%0)"
                                 :: "r"(&O[n][k + 28][t]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)"
                                 :: "r"(&O[n][k + 29][t]) : "v29", "memory");
                    asm volatile("vle32.v v30, (%0)"
                                 :: "r"(&O[n][k + 30][t]) : "v30", "memory");
                    for (int c = 0; c < 64; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                asm volatile("vle32.v v31, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v31", "memory");
                                asm volatile("vfmacc.vf v0, %0, v31"
                                             :: "f"(W[k][c][r][s_lo]) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v31"
                                             :: "f"(W[k + 1][c][r][s_lo]) : "v1");
                                asm volatile("vfmacc.vf v2, %0, v31"
                                             :: "f"(W[k + 2][c][r][s_lo]) : "v2");
                                asm volatile("vfmacc.vf v3, %0, v31"
                                             :: "f"(W[k + 3][c][r][s_lo]) : "v3");
                                asm volatile("vfmacc.vf v4, %0, v31"
                                             :: "f"(W[k + 4][c][r][s_lo]) : "v4");
                                asm volatile("vfmacc.vf v5, %0, v31"
                                             :: "f"(W[k + 5][c][r][s_lo]) : "v5");
                                asm volatile("vfmacc.vf v6, %0, v31"
                                             :: "f"(W[k + 6][c][r][s_lo]) : "v6");
                                asm volatile("vfmacc.vf v7, %0, v31"
                                             :: "f"(W[k + 7][c][r][s_lo]) : "v7");
                                asm volatile("vfmacc.vf v8, %0, v31"
                                             :: "f"(W[k + 8][c][r][s_lo]) : "v8");
                                asm volatile("vfmacc.vf v9, %0, v31"
                                             :: "f"(W[k + 9][c][r][s_lo]) : "v9");
                                asm volatile("vfmacc.vf v10, %0, v31"
                                             :: "f"(W[k + 10][c][r][s_lo]) : "v10");
                                asm volatile("vfmacc.vf v11, %0, v31"
                                             :: "f"(W[k + 11][c][r][s_lo]) : "v11");
                                asm volatile("vfmacc.vf v12, %0, v31"
                                             :: "f"(W[k + 12][c][r][s_lo]) : "v12");
                                asm volatile("vfmacc.vf v13, %0, v31"
                                             :: "f"(W[k + 13][c][r][s_lo]) : "v13");
                                asm volatile("vfmacc.vf v14, %0, v31"
                                             :: "f"(W[k + 14][c][r][s_lo]) : "v14");
                                asm volatile("vfmacc.vf v15, %0, v31"
                                             :: "f"(W[k + 15][c][r][s_lo]) : "v15");
                                asm volatile("vfmacc.vf v16, %0, v31"
                                             :: "f"(W[k + 16][c][r][s_lo]) : "v16");
                                asm volatile("vfmacc.vf v17, %0, v31"
                                             :: "f"(W[k + 17][c][r][s_lo]) : "v17");
                                asm volatile("vfmacc.vf v18, %0, v31"
                                             :: "f"(W[k + 18][c][r][s_lo]) : "v18");
                                asm volatile("vfmacc.vf v19, %0, v31"
                                             :: "f"(W[k + 19][c][r][s_lo]) : "v19");
                                asm volatile("vfmacc.vf v20, %0, v31"
                                             :: "f"(W[k + 20][c][r][s_lo]) : "v20");
                                asm volatile("vfmacc.vf v21, %0, v31"
                                             :: "f"(W[k + 21][c][r][s_lo]) : "v21");
                                asm volatile("vfmacc.vf v22, %0, v31"
                                             :: "f"(W[k + 22][c][r][s_lo]) : "v22");
                                asm volatile("vfmacc.vf v23, %0, v31"
                                             :: "f"(W[k + 23][c][r][s_lo]) : "v23");
                                asm volatile("vfmacc.vf v24, %0, v31"
                                             :: "f"(W[k + 24][c][r][s_lo]) : "v24");
                                asm volatile("vfmacc.vf v25, %0, v31"
                                             :: "f"(W[k + 25][c][r][s_lo]) : "v25");
                                asm volatile("vfmacc.vf v26, %0, v31"
                                             :: "f"(W[k + 26][c][r][s_lo]) : "v26");
                                asm volatile("vfmacc.vf v27, %0, v31"
                                             :: "f"(W[k + 27][c][r][s_lo]) : "v27");
                                asm volatile("vfmacc.vf v28, %0, v31"
                                             :: "f"(W[k + 28][c][r][s_lo]) : "v28");
                                asm volatile("vfmacc.vf v29, %0, v31"
                                             :: "f"(W[k + 29][c][r][s_lo]) : "v29");
                                asm volatile("vfmacc.vf v30, %0, v31"
                                             :: "f"(W[k + 30][c][r][s_lo]) : "v30");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s_lo + 1]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k + 1][c][r][s_lo + 1]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k + 2][c][r][s_lo + 1]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k + 3][c][r][s_lo + 1]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k + 4][c][r][s_lo + 1]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k + 5][c][r][s_lo + 1]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k + 6][c][r][s_lo + 1]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k + 7][c][r][s_lo + 1]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k + 8][c][r][s_lo + 1]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k + 9][c][r][s_lo + 1]) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k + 10][c][r][s_lo + 1]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k + 11][c][r][s_lo + 1]) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k + 12][c][r][s_lo + 1]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k + 13][c][r][s_lo + 1]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k + 14][c][r][s_lo + 1]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k + 15][c][r][s_lo + 1]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k + 16][c][r][s_lo + 1]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k + 17][c][r][s_lo + 1]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k + 18][c][r][s_lo + 1]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k + 19][c][r][s_lo + 1]) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k + 20][c][r][s_lo + 1]) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k + 21][c][r][s_lo + 1]) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k + 22][c][r][s_lo + 1]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k + 23][c][r][s_lo + 1]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k + 24][c][r][s_lo + 1]) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k + 25][c][r][s_lo + 1]) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k + 26][c][r][s_lo + 1]) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k + 27][c][r][s_lo + 1]) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k + 28][c][r][s_lo + 1]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k + 29][c][r][s_lo + 1]) : "v29");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k + 30][c][r][s_lo + 1]) : "v30");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v31, v31, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v31");
                                    asm volatile("vfmacc.vf v0, %0, v31"
                                                 :: "f"(W[k][c][r][s_lo + 2]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v31"
                                                 :: "f"(W[k + 1][c][r][s_lo + 2]) : "v1");
                                    asm volatile("vfmacc.vf v2, %0, v31"
                                                 :: "f"(W[k + 2][c][r][s_lo + 2]) : "v2");
                                    asm volatile("vfmacc.vf v3, %0, v31"
                                                 :: "f"(W[k + 3][c][r][s_lo + 2]) : "v3");
                                    asm volatile("vfmacc.vf v4, %0, v31"
                                                 :: "f"(W[k + 4][c][r][s_lo + 2]) : "v4");
                                    asm volatile("vfmacc.vf v5, %0, v31"
                                                 :: "f"(W[k + 5][c][r][s_lo + 2]) : "v5");
                                    asm volatile("vfmacc.vf v6, %0, v31"
                                                 :: "f"(W[k + 6][c][r][s_lo + 2]) : "v6");
                                    asm volatile("vfmacc.vf v7, %0, v31"
                                                 :: "f"(W[k + 7][c][r][s_lo + 2]) : "v7");
                                    asm volatile("vfmacc.vf v8, %0, v31"
                                                 :: "f"(W[k + 8][c][r][s_lo + 2]) : "v8");
                                    asm volatile("vfmacc.vf v9, %0, v31"
                                                 :: "f"(W[k + 9][c][r][s_lo + 2]) : "v9");
                                    asm volatile("vfmacc.vf v10, %0, v31"
                                                 :: "f"(W[k + 10][c][r][s_lo + 2]) : "v10");
                                    asm volatile("vfmacc.vf v11, %0, v31"
                                                 :: "f"(W[k + 11][c][r][s_lo + 2]) : "v11");
                                    asm volatile("vfmacc.vf v12, %0, v31"
                                                 :: "f"(W[k + 12][c][r][s_lo + 2]) : "v12");
                                    asm volatile("vfmacc.vf v13, %0, v31"
                                                 :: "f"(W[k + 13][c][r][s_lo + 2]) : "v13");
                                    asm volatile("vfmacc.vf v14, %0, v31"
                                                 :: "f"(W[k + 14][c][r][s_lo + 2]) : "v14");
                                    asm volatile("vfmacc.vf v15, %0, v31"
                                                 :: "f"(W[k + 15][c][r][s_lo + 2]) : "v15");
                                    asm volatile("vfmacc.vf v16, %0, v31"
                                                 :: "f"(W[k + 16][c][r][s_lo + 2]) : "v16");
                                    asm volatile("vfmacc.vf v17, %0, v31"
                                                 :: "f"(W[k + 17][c][r][s_lo + 2]) : "v17");
                                    asm volatile("vfmacc.vf v18, %0, v31"
                                                 :: "f"(W[k + 18][c][r][s_lo + 2]) : "v18");
                                    asm volatile("vfmacc.vf v19, %0, v31"
                                                 :: "f"(W[k + 19][c][r][s_lo + 2]) : "v19");
                                    asm volatile("vfmacc.vf v20, %0, v31"
                                                 :: "f"(W[k + 20][c][r][s_lo + 2]) : "v20");
                                    asm volatile("vfmacc.vf v21, %0, v31"
                                                 :: "f"(W[k + 21][c][r][s_lo + 2]) : "v21");
                                    asm volatile("vfmacc.vf v22, %0, v31"
                                                 :: "f"(W[k + 22][c][r][s_lo + 2]) : "v22");
                                    asm volatile("vfmacc.vf v23, %0, v31"
                                                 :: "f"(W[k + 23][c][r][s_lo + 2]) : "v23");
                                    asm volatile("vfmacc.vf v24, %0, v31"
                                                 :: "f"(W[k + 24][c][r][s_lo + 2]) : "v24");
                                    asm volatile("vfmacc.vf v25, %0, v31"
                                                 :: "f"(W[k + 25][c][r][s_lo + 2]) : "v25");
                                    asm volatile("vfmacc.vf v26, %0, v31"
                                                 :: "f"(W[k + 26][c][r][s_lo + 2]) : "v26");
                                    asm volatile("vfmacc.vf v27, %0, v31"
                                                 :: "f"(W[k + 27][c][r][s_lo + 2]) : "v27");
                                    asm volatile("vfmacc.vf v28, %0, v31"
                                                 :: "f"(W[k + 28][c][r][s_lo + 2]) : "v28");
                                    asm volatile("vfmacc.vf v29, %0, v31"
                                                 :: "f"(W[k + 29][c][r][s_lo + 2]) : "v29");
                                    asm volatile("vfmacc.vf v30, %0, v31"
                                                 :: "f"(W[k + 30][c][r][s_lo + 2]) : "v30");
                                }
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
                    asm volatile("vse32.v v10, (%0)" :: "r"(&O[n][k + 10][t]) : "memory");
                    asm volatile("vse32.v v11, (%0)" :: "r"(&O[n][k + 11][t]) : "memory");
                    asm volatile("vse32.v v12, (%0)" :: "r"(&O[n][k + 12][t]) : "memory");
                    asm volatile("vse32.v v13, (%0)" :: "r"(&O[n][k + 13][t]) : "memory");
                    asm volatile("vse32.v v14, (%0)" :: "r"(&O[n][k + 14][t]) : "memory");
                    asm volatile("vse32.v v15, (%0)" :: "r"(&O[n][k + 15][t]) : "memory");
                    asm volatile("vse32.v v16, (%0)" :: "r"(&O[n][k + 16][t]) : "memory");
                    asm volatile("vse32.v v17, (%0)" :: "r"(&O[n][k + 17][t]) : "memory");
                    asm volatile("vse32.v v18, (%0)" :: "r"(&O[n][k + 18][t]) : "memory");
                    asm volatile("vse32.v v19, (%0)" :: "r"(&O[n][k + 19][t]) : "memory");
                    asm volatile("vse32.v v20, (%0)" :: "r"(&O[n][k + 20][t]) : "memory");
                    asm volatile("vse32.v v21, (%0)" :: "r"(&O[n][k + 21][t]) : "memory");
                    asm volatile("vse32.v v22, (%0)" :: "r"(&O[n][k + 22][t]) : "memory");
                    asm volatile("vse32.v v23, (%0)" :: "r"(&O[n][k + 23][t]) : "memory");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&O[n][k + 24][t]) : "memory");
                    asm volatile("vse32.v v25, (%0)" :: "r"(&O[n][k + 25][t]) : "memory");
                    asm volatile("vse32.v v26, (%0)" :: "r"(&O[n][k + 26][t]) : "memory");
                    asm volatile("vse32.v v27, (%0)" :: "r"(&O[n][k + 27][t]) : "memory");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&O[n][k + 28][t]) : "memory");
                    asm volatile("vse32.v v29, (%0)" :: "r"(&O[n][k + 29][t]) : "memory");
                    asm volatile("vse32.v v30, (%0)" :: "r"(&O[n][k + 30][t]) : "memory");
                }
            }
            {
                const int k = 62;
                size_t avl = 288;
                const size_t vl = full_vl;
                while (avl >= 1 * vl) {
                    const size_t t = 288 - avl;
                    if (active_vl != vl) {
                        asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                        active_vl = vl;
                    }
                    asm volatile("vle32.v v0, (%0)"
                                 :: "r"(&O[n][k][t]) : "v0", "memory");
                    asm volatile("vle32.v v1, (%0)"
                                 :: "r"(&O[n][k + 1][t]) : "v1", "memory");
                    for (int c = 0; c < 64; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v2", "memory");
                                asm volatile("vfmacc.vf v0, %0, v2"
                                             :: "f"(W[k][c][r][s_lo]) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v2"
                                             :: "f"(W[k + 1][c][r][s_lo]) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v2");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(W[k][c][r][s_lo + 1]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(W[k + 1][c][r][s_lo + 1]) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v2");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(W[k][c][r][s_lo + 2]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(W[k + 1][c][r][s_lo + 2]) : "v1");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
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
                    for (int c = 0; c < 64; ++c) {
                        for (int r = 0; r < 3; ++r) {
                            const int s_lo = 0, s_hi = 2;
                            if (s_lo <= s_hi) {
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&I[n][c][t + 18 * r + s_lo]) : "v2", "memory");
                                asm volatile("vfmacc.vf v0, %0, v2"
                                             :: "f"(W[k][c][r][s_lo]) : "v0");
                                asm volatile("vfmacc.vf v1, %0, v2"
                                             :: "f"(W[k + 1][c][r][s_lo]) : "v1");
                                if (s_lo < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 1 + vl - 1]) : "v2");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(W[k][c][r][s_lo + 1]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(W[k + 1][c][r][s_lo + 1]) : "v1");
                                }
                                if (s_lo + 1 < s_hi) {
                                    asm volatile("vfslide1down.vf v2, v2, %0"
                                                 :: "f"(I[n][c][t + 18 * r + s_lo + 2 + vl - 1]) : "v2");
                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                 :: "f"(W[k][c][r][s_lo + 2]) : "v0");
                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                 :: "f"(W[k + 1][c][r][s_lo + 2]) : "v1");
                                }
                            }
                        }
                    }
                    asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][k][t]) : "memory");
                    asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][k + 1][t]) : "memory");
                }
            }
        }
    }
}
