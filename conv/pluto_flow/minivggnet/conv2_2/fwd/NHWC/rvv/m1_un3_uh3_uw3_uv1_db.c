/* Generated from simple.c by generate_scheduled_unrolls.py.
 * Schedule=db, LMUL=1, factors=(3, 3, 3, 1).
 * Peak physical vector registers=29.
 */
/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][18][18][64];
float W[3][3][64][64];
float bias[64];
float O[32][16][16][64];

void fwd_NHWC(void)
{
    size_t full_vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(full_vl) : "r"((size_t)64));

    /* Pluto emits the bias initialization before the tiled MAC phase. */
    for (int n = 0; n < 32; ++n)
        for (int h = 0; h < 16; ++h)
            for (int w = 0; w < 16; ++w) {
                size_t avl = 64;
                while (avl > 0) {
                    const size_t k = 64 - avl;
                    const size_t vl = full_vl;
                    asm volatile(
                        "vle32.v v0, (%[bias])\n\t"
                        "vse32.v v0, (%[output])"
                        :
                        : [bias] "r"(&bias[k]),
                          [output] "r"(&O[n][h][w][k])
                        : "v0", "memory");
                    avl -= vl;
                }
            }

    for (int h_tile = 0; h_tile < 2; ++h_tile)
        for (int w_tile = 0; w_tile < 2; ++w_tile)
            for (int t8 = 0; t8 <= 70; ++t8) {
                const int t12_lo = max(0, ceild(8 * t8 - 189, 189));
                const int t12_hi = min(2, floord(8 * t8 + 7, 189));
                for (int n = 0; n < 30; n += 3) {
                    for (int h = 8 * h_tile; h < 8 * h_tile + 6; h += 3) {
                        for (int w = 8 * w_tile; w < 8 * w_tile + 6; w += 3) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h][w + 2][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 1][w + 2][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][h + 2][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][h + 2][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][h + 2][w + 2][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h][w + 2][k]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 2][k]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w][k]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 1][k]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 2][k]) : "v17", "memory");
                                asm volatile("vle32.v v18, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v18", "memory");
                                asm volatile("vle32.v v19, (%0)"
                                             :: "r"(&O[n + 2][h][w + 1][k]) : "v19", "memory");
                                asm volatile("vle32.v v20, (%0)"
                                             :: "r"(&O[n + 2][h][w + 2][k]) : "v20", "memory");
                                asm volatile("vle32.v v21, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w][k]) : "v21", "memory");
                                asm volatile("vle32.v v22, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 1][k]) : "v22", "memory");
                                asm volatile("vle32.v v23, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 2][k]) : "v23", "memory");
                                asm volatile("vle32.v v24, (%0)"
                                             :: "r"(&O[n + 2][h + 2][w][k]) : "v24", "memory");
                                asm volatile("vle32.v v25, (%0)"
                                             :: "r"(&O[n + 2][h + 2][w + 1][k]) : "v25", "memory");
                                asm volatile("vle32.v v26, (%0)"
                                             :: "r"(&O[n + 2][h + 2][w + 2][k]) : "v26", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v27, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v27", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v27"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v28, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v28", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v27"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v27"
                                                         :: "f"(I[n][h + r][w + 2 + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v27"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v27"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v27"
                                                         :: "f"(I[n][h + 1 + r][w + 2 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v27"
                                                         :: "f"(I[n][h + 2 + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v27"
                                                         :: "f"(I[n][h + 2 + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v27"
                                                         :: "f"(I[n][h + 2 + r][w + 2 + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v27"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v27"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v27"
                                                         :: "f"(I[n + 1][h + r][w + 2 + s][c]) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v27"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v27"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v27"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v27"
                                                         :: "f"(I[n + 1][h + 2 + r][w + s][c]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v27"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v27"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 2 + s][c]) : "v17");
                                            asm volatile("vfmacc.vf v18, %0, v27"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v18");
                                            asm volatile("vfmacc.vf v19, %0, v27"
                                                         :: "f"(I[n + 2][h + r][w + 1 + s][c]) : "v19");
                                            asm volatile("vfmacc.vf v20, %0, v27"
                                                         :: "f"(I[n + 2][h + r][w + 2 + s][c]) : "v20");
                                            asm volatile("vfmacc.vf v21, %0, v27"
                                                         :: "f"(I[n + 2][h + 1 + r][w + s][c]) : "v21");
                                            asm volatile("vfmacc.vf v22, %0, v27"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c]) : "v22");
                                            asm volatile("vfmacc.vf v23, %0, v27"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 2 + s][c]) : "v23");
                                            asm volatile("vfmacc.vf v24, %0, v27"
                                                         :: "f"(I[n + 2][h + 2 + r][w + s][c]) : "v24");
                                            asm volatile("vfmacc.vf v25, %0, v27"
                                                         :: "f"(I[n + 2][h + 2 + r][w + 1 + s][c]) : "v25");
                                            asm volatile("vfmacc.vf v26, %0, v27"
                                                         :: "f"(I[n + 2][h + 2 + r][w + 2 + s][c]) : "v26");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v28"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v28"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v28"
                                                             :: "f"(I[n][h + r][w + 2 + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v28"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v28"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v28"
                                                             :: "f"(I[n][h + 1 + r][w + 2 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v28"
                                                             :: "f"(I[n][h + 2 + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v28"
                                                             :: "f"(I[n][h + 2 + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v28"
                                                             :: "f"(I[n][h + 2 + r][w + 2 + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v28"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v28"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v28"
                                                             :: "f"(I[n + 1][h + r][w + 2 + s][c + 1]) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v28"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v28"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v28"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v28"
                                                             :: "f"(I[n + 1][h + 2 + r][w + s][c + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v28"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v28"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 2 + s][c + 1]) : "v17");
                                                asm volatile("vfmacc.vf v18, %0, v28"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v18");
                                                asm volatile("vfmacc.vf v19, %0, v28"
                                                             :: "f"(I[n + 2][h + r][w + 1 + s][c + 1]) : "v19");
                                                asm volatile("vfmacc.vf v20, %0, v28"
                                                             :: "f"(I[n + 2][h + r][w + 2 + s][c + 1]) : "v20");
                                                asm volatile("vfmacc.vf v21, %0, v28"
                                                             :: "f"(I[n + 2][h + 1 + r][w + s][c + 1]) : "v21");
                                                asm volatile("vfmacc.vf v22, %0, v28"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c + 1]) : "v22");
                                                asm volatile("vfmacc.vf v23, %0, v28"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 2 + s][c + 1]) : "v23");
                                                asm volatile("vfmacc.vf v24, %0, v28"
                                                             :: "f"(I[n + 2][h + 2 + r][w + s][c + 1]) : "v24");
                                                asm volatile("vfmacc.vf v25, %0, v28"
                                                             :: "f"(I[n + 2][h + 2 + r][w + 1 + s][c + 1]) : "v25");
                                                asm volatile("vfmacc.vf v26, %0, v28"
                                                             :: "f"(I[n + 2][h + 2 + r][w + 2 + s][c + 1]) : "v26");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][h + 2][w + 2][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][h + 2][w + 2][k]) : "memory");
                                asm volatile("vse32.v v18, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v19, (%0)" :: "r"(&O[n + 2][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v20, (%0)" :: "r"(&O[n + 2][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v21, (%0)" :: "r"(&O[n + 2][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v22, (%0)" :: "r"(&O[n + 2][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v23, (%0)" :: "r"(&O[n + 2][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v24, (%0)" :: "r"(&O[n + 2][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v25, (%0)" :: "r"(&O[n + 2][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v26, (%0)" :: "r"(&O[n + 2][h + 2][w + 2][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                        {
                            const int w = 8 * w_tile + 6;
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 2][w][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 2][w + 1][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 1][k]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 2][h][w + 1][k]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w][k]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 1][k]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 2][h + 2][w][k]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 2][h + 2][w + 1][k]) : "v17", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v18", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v18"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v19", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v18"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v18"
                                                         :: "f"(I[n][h + 2 + r][w + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v18"
                                                         :: "f"(I[n][h + 2 + r][w + 1 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v18"
                                                         :: "f"(I[n + 1][h + 2 + r][w + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v18"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c]) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v18"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v18"
                                                         :: "f"(I[n + 2][h + r][w + 1 + s][c]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v18"
                                                         :: "f"(I[n + 2][h + 1 + r][w + s][c]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v18"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v18"
                                                         :: "f"(I[n + 2][h + 2 + r][w + s][c]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v18"
                                                         :: "f"(I[n + 2][h + 2 + r][w + 1 + s][c]) : "v17");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v19"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v19"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(I[n][h + 2 + r][w + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v19"
                                                             :: "f"(I[n][h + 2 + r][w + 1 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(I[n + 1][h + 2 + r][w + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c + 1]) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v19"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v19"
                                                             :: "f"(I[n + 2][h + r][w + 1 + s][c + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v19"
                                                             :: "f"(I[n + 2][h + 1 + r][w + s][c + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v19"
                                                             :: "f"(I[n + 2][h + 2 + r][w + s][c + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(I[n + 2][h + 2 + r][w + 1 + s][c + 1]) : "v17");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][h + 2][w + 1][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                    {
                        const int h = 8 * h_tile + 6;
                        for (int w = 8 * w_tile; w < 8 * w_tile + 6; w += 3) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h][w + 2][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 1][w + 2][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][h][w + 2][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 2][k]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 2][h][w + 1][k]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 2][h][w + 2][k]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w][k]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 1][k]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 2][k]) : "v17", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v18", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v18"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v19", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v18"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v18"
                                                         :: "f"(I[n][h + r][w + 2 + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + 2 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + 2 + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c]) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v18"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v18"
                                                         :: "f"(I[n + 2][h + r][w + 1 + s][c]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v18"
                                                         :: "f"(I[n + 2][h + r][w + 2 + s][c]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v18"
                                                         :: "f"(I[n + 2][h + 1 + r][w + s][c]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v18"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v18"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 2 + s][c]) : "v17");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v19"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v19"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v19"
                                                             :: "f"(I[n][h + r][w + 2 + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + 2 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + 2 + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c + 1]) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v19"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v19"
                                                             :: "f"(I[n + 2][h + r][w + 1 + s][c + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v19"
                                                             :: "f"(I[n + 2][h + r][w + 2 + s][c + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(I[n + 2][h + 1 + r][w + s][c + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v19"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 2 + s][c + 1]) : "v17");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 2][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 2][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 2][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 2][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 2][h + 1][w + 2][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                        {
                            const int w = 8 * w_tile + 6;
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 2][h][w][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 2][h][w + 1][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 2][h + 1][w + 1][k]) : "v11", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v12", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v12"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v13", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v12"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v12"
                                                         :: "f"(I[n + 2][h + r][w + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v12"
                                                         :: "f"(I[n + 2][h + r][w + 1 + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v12"
                                                         :: "f"(I[n + 2][h + 1 + r][w + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v12"
                                                         :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c]) : "v11");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v13"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v13"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(I[n + 2][h + r][w + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(I[n + 2][h + r][w + 1 + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(I[n + 2][h + 1 + r][w + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(I[n + 2][h + 1 + r][w + 1 + s][c + 1]) : "v11");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 2][h][w][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 2][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 2][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 2][h + 1][w + 1][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                }
                {
                    const int n = 30;
                    for (int h = 8 * h_tile; h < 8 * h_tile + 6; h += 3) {
                        for (int w = 8 * w_tile; w < 8 * w_tile + 6; w += 3) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h][w + 2][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 1][w + 2][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n][h + 2][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n][h + 2][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n][h + 2][w + 2][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h][w + 2][k]) : "v11", "memory");
                                asm volatile("vle32.v v12, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v12", "memory");
                                asm volatile("vle32.v v13, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v13", "memory");
                                asm volatile("vle32.v v14, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 2][k]) : "v14", "memory");
                                asm volatile("vle32.v v15, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w][k]) : "v15", "memory");
                                asm volatile("vle32.v v16, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 1][k]) : "v16", "memory");
                                asm volatile("vle32.v v17, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 2][k]) : "v17", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v18, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v18", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v18"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v19, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v19", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v18"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v18"
                                                         :: "f"(I[n][h + r][w + 2 + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v18"
                                                         :: "f"(I[n][h + 1 + r][w + 2 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v18"
                                                         :: "f"(I[n][h + 2 + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v18"
                                                         :: "f"(I[n][h + 2 + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v18"
                                                         :: "f"(I[n][h + 2 + r][w + 2 + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v18"
                                                         :: "f"(I[n + 1][h + r][w + 2 + s][c]) : "v11");
                                            asm volatile("vfmacc.vf v12, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v12");
                                            asm volatile("vfmacc.vf v13, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v13");
                                            asm volatile("vfmacc.vf v14, %0, v18"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c]) : "v14");
                                            asm volatile("vfmacc.vf v15, %0, v18"
                                                         :: "f"(I[n + 1][h + 2 + r][w + s][c]) : "v15");
                                            asm volatile("vfmacc.vf v16, %0, v18"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c]) : "v16");
                                            asm volatile("vfmacc.vf v17, %0, v18"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 2 + s][c]) : "v17");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v19"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v19"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v19"
                                                             :: "f"(I[n][h + r][w + 2 + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v19"
                                                             :: "f"(I[n][h + 1 + r][w + 2 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v19"
                                                             :: "f"(I[n][h + 2 + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v19"
                                                             :: "f"(I[n][h + 2 + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v19"
                                                             :: "f"(I[n][h + 2 + r][w + 2 + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v19"
                                                             :: "f"(I[n + 1][h + r][w + 2 + s][c + 1]) : "v11");
                                                asm volatile("vfmacc.vf v12, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v12");
                                                asm volatile("vfmacc.vf v13, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v13");
                                                asm volatile("vfmacc.vf v14, %0, v19"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c + 1]) : "v14");
                                                asm volatile("vfmacc.vf v15, %0, v19"
                                                             :: "f"(I[n + 1][h + 2 + r][w + s][c + 1]) : "v15");
                                                asm volatile("vfmacc.vf v16, %0, v19"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c + 1]) : "v16");
                                                asm volatile("vfmacc.vf v17, %0, v19"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 2 + s][c + 1]) : "v17");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n][h + 2][w + 2][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v12, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v13, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v14, (%0)" :: "r"(&O[n + 1][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v15, (%0)" :: "r"(&O[n + 1][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v16, (%0)" :: "r"(&O[n + 1][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v17, (%0)" :: "r"(&O[n + 1][h + 2][w + 2][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                        {
                            const int w = 8 * w_tile + 6;
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 2][w][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 2][w + 1][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h + 2][w + 1][k]) : "v11", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v12", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v12"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v13", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v12"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v12"
                                                         :: "f"(I[n][h + 2 + r][w + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v12"
                                                         :: "f"(I[n][h + 2 + r][w + 1 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v12"
                                                         :: "f"(I[n + 1][h + 2 + r][w + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v12"
                                                         :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c]) : "v11");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v13"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v13"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v13"
                                                             :: "f"(I[n][h + 2 + r][w + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v13"
                                                             :: "f"(I[n][h + 2 + r][w + 1 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(I[n + 1][h + 2 + r][w + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(I[n + 1][h + 2 + r][w + 1 + s][c + 1]) : "v11");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 2][w + 1][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h + 2][w][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h + 2][w + 1][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                    {
                        const int h = 8 * h_tile + 6;
                        for (int w = 8 * w_tile; w < 8 * w_tile + 6; w += 3) {
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h][w + 2][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n][h + 1][w + 2][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v7", "memory");
                                asm volatile("vle32.v v8, (%0)"
                                             :: "r"(&O[n + 1][h][w + 2][k]) : "v8", "memory");
                                asm volatile("vle32.v v9, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v9", "memory");
                                asm volatile("vle32.v v10, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v10", "memory");
                                asm volatile("vle32.v v11, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 2][k]) : "v11", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v12, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v12", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v12"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v13, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v13", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v12"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v12"
                                                         :: "f"(I[n][h + r][w + 2 + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v12"
                                                         :: "f"(I[n][h + 1 + r][w + 2 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v7");
                                            asm volatile("vfmacc.vf v8, %0, v12"
                                                         :: "f"(I[n + 1][h + r][w + 2 + s][c]) : "v8");
                                            asm volatile("vfmacc.vf v9, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v9");
                                            asm volatile("vfmacc.vf v10, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v10");
                                            asm volatile("vfmacc.vf v11, %0, v12"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c]) : "v11");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v13"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v13"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v13"
                                                             :: "f"(I[n][h + r][w + 2 + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v13"
                                                             :: "f"(I[n][h + 1 + r][w + 2 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v7");
                                                asm volatile("vfmacc.vf v8, %0, v13"
                                                             :: "f"(I[n + 1][h + r][w + 2 + s][c + 1]) : "v8");
                                                asm volatile("vfmacc.vf v9, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v9");
                                                asm volatile("vfmacc.vf v10, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v10");
                                                asm volatile("vfmacc.vf v11, %0, v13"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 2 + s][c + 1]) : "v11");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n][h + 1][w + 2][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v8, (%0)" :: "r"(&O[n + 1][h][w + 2][k]) : "memory");
                                asm volatile("vse32.v v9, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v10, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v11, (%0)" :: "r"(&O[n + 1][h + 1][w + 2][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                        {
                            const int w = 8 * w_tile + 6;
                            size_t avl = 64;
                            const size_t vl = full_vl;
                            while (avl >= 1 * vl) {
                                const size_t k = 64 - avl;
                                asm volatile("vle32.v v0, (%0)"
                                             :: "r"(&O[n][h][w][k]) : "v0", "memory");
                                asm volatile("vle32.v v1, (%0)"
                                             :: "r"(&O[n][h][w + 1][k]) : "v1", "memory");
                                asm volatile("vle32.v v2, (%0)"
                                             :: "r"(&O[n][h + 1][w][k]) : "v2", "memory");
                                asm volatile("vle32.v v3, (%0)"
                                             :: "r"(&O[n][h + 1][w + 1][k]) : "v3", "memory");
                                asm volatile("vle32.v v4, (%0)"
                                             :: "r"(&O[n + 1][h][w][k]) : "v4", "memory");
                                asm volatile("vle32.v v5, (%0)"
                                             :: "r"(&O[n + 1][h][w + 1][k]) : "v5", "memory");
                                asm volatile("vle32.v v6, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w][k]) : "v6", "memory");
                                asm volatile("vle32.v v7, (%0)"
                                             :: "r"(&O[n + 1][h + 1][w + 1][k]) : "v7", "memory");
                                for (int t12 = t12_lo; t12 <= t12_hi; ++t12)
                                    for (int t13 = max(ceild(8 * t8 - 63 * t12 - 63, 63), 2 * t12);
                                         t13 <= min(floord(8 * t8 - 63 * t12 + 7, 63), 2 * t12 + 2); ++t13)
                                        for (int t14 = max(8 * t8, 63 * t12 + 63 * t13);
                                             t14 <= min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63); t14 += 2) {
                                            const int r = t12;
                                            const int s = t13 - 2 * t12;
                                            const int c = t14 - 63 * t12 - 63 * t13;
                                            const int paired = t14 < min(8 * t8 + 7, 63 * t12 + 63 * t13 + 63);
                                            asm volatile("vle32.v v8, (%0)"
                                                         :: "r"(&W[r][s][c][k]) : "v8", "memory");
                                            asm volatile("vfmacc.vf v0, %0, v8"
                                                         :: "f"(I[n][h + r][w + s][c]) : "v0");
                                            if (paired) {
                                                asm volatile("vle32.v v9, (%0)"
                                                             :: "r"(&W[r][s][c + 1][k]) : "v9", "memory");
                                            }
                                            asm volatile("vfmacc.vf v1, %0, v8"
                                                         :: "f"(I[n][h + r][w + 1 + s][c]) : "v1");
                                            asm volatile("vfmacc.vf v2, %0, v8"
                                                         :: "f"(I[n][h + 1 + r][w + s][c]) : "v2");
                                            asm volatile("vfmacc.vf v3, %0, v8"
                                                         :: "f"(I[n][h + 1 + r][w + 1 + s][c]) : "v3");
                                            asm volatile("vfmacc.vf v4, %0, v8"
                                                         :: "f"(I[n + 1][h + r][w + s][c]) : "v4");
                                            asm volatile("vfmacc.vf v5, %0, v8"
                                                         :: "f"(I[n + 1][h + r][w + 1 + s][c]) : "v5");
                                            asm volatile("vfmacc.vf v6, %0, v8"
                                                         :: "f"(I[n + 1][h + 1 + r][w + s][c]) : "v6");
                                            asm volatile("vfmacc.vf v7, %0, v8"
                                                         :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c]) : "v7");
                                            if (paired) {
                                                asm volatile("vfmacc.vf v0, %0, v9"
                                                             :: "f"(I[n][h + r][w + s][c + 1]) : "v0");
                                                asm volatile("vfmacc.vf v1, %0, v9"
                                                             :: "f"(I[n][h + r][w + 1 + s][c + 1]) : "v1");
                                                asm volatile("vfmacc.vf v2, %0, v9"
                                                             :: "f"(I[n][h + 1 + r][w + s][c + 1]) : "v2");
                                                asm volatile("vfmacc.vf v3, %0, v9"
                                                             :: "f"(I[n][h + 1 + r][w + 1 + s][c + 1]) : "v3");
                                                asm volatile("vfmacc.vf v4, %0, v9"
                                                             :: "f"(I[n + 1][h + r][w + s][c + 1]) : "v4");
                                                asm volatile("vfmacc.vf v5, %0, v9"
                                                             :: "f"(I[n + 1][h + r][w + 1 + s][c + 1]) : "v5");
                                                asm volatile("vfmacc.vf v6, %0, v9"
                                                             :: "f"(I[n + 1][h + 1 + r][w + s][c + 1]) : "v6");
                                                asm volatile("vfmacc.vf v7, %0, v9"
                                                             :: "f"(I[n + 1][h + 1 + r][w + 1 + s][c + 1]) : "v7");
                                            }
                                        }
                                asm volatile("vse32.v v0, (%0)" :: "r"(&O[n][h][w][k]) : "memory");
                                asm volatile("vse32.v v1, (%0)" :: "r"(&O[n][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v2, (%0)" :: "r"(&O[n][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v3, (%0)" :: "r"(&O[n][h + 1][w + 1][k]) : "memory");
                                asm volatile("vse32.v v4, (%0)" :: "r"(&O[n + 1][h][w][k]) : "memory");
                                asm volatile("vse32.v v5, (%0)" :: "r"(&O[n + 1][h][w + 1][k]) : "memory");
                                asm volatile("vse32.v v6, (%0)" :: "r"(&O[n + 1][h + 1][w][k]) : "memory");
                                asm volatile("vse32.v v7, (%0)" :: "r"(&O[n + 1][h + 1][w + 1][k]) : "memory");
                                avl -= 1 * vl;
                            }
                        }
                    }
                }
            }
}
