/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(2, 1, 5, 3), peak vector registers=31.
 */
/* Handwritten RVV lowering of tiled.c, with output lanes along k. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][18][18][64];
float dW[3][3][64][64];
float dO[32][16][16][64];

void dWeights_NHWC(void)
{
    for (int c_tile = 0; c_tile < 2; ++c_tile)
        for (int r = 0; r < 3; ++r)
            for (int s = 0; s < 3; ++s)
                for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c) {
                    size_t avl = 64;
                    while (avl > 0) {
                        const size_t k = 64 - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
                            "vmv.v.i v0, 0\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [output] "r"(&dW[r][s][c][k])
                            : "v0", "memory");
                        avl -= vl;
                    }
                }

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));

    for (int c_tile = 0; c_tile < 8; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 15 * t6; t7 <= 15 * t6 + 15; ++t7)
                for (int t8 = max(240 * t6, 16 * t7 - 1); t8 <= min(240 * t6 + 240, 16 * t7 + 15); ++t8) {
                    const int n_lo = max(max(ceild(16 * t7 - 15, 15), ceild(t8 - 15, 15)), 16 * t6);
                    const int n_hi = min(floord(t8, 15), 16 * t6 + 15);
                    for (int r = 0; r < 2; r += 2) {
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 5; c += 5) {
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 2 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 2 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 3][k]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 4][k]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k + 1 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k + 1 * vl]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 3][k + 1 * vl]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 4][k + 1 * vl]) : "v19", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 2 * vl]) : "v20", "memory");
                                        asm volatile("vle32.v v21, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "v22", "memory");
                                        asm volatile("vle32.v v23, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k + 2 * vl]) : "v23", "memory");
                                        asm volatile("vle32.v v24, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k + 2 * vl]) : "v24", "memory");
                                        asm volatile("vle32.v v25, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 2 * vl]) : "v25", "memory");
                                        asm volatile("vle32.v v26, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 2 * vl]) : "v26", "memory");
                                        asm volatile("vle32.v v27, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 2 * vl]) : "v27", "memory");
                                        asm volatile("vle32.v v28, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 3][k + 2 * vl]) : "v28", "memory");
                                        asm volatile("vle32.v v29, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 4][k + 2 * vl]) : "v29", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v9");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v19");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v20");
                                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v23");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v24");
                                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v25");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v26");
                                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v27");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v28");
                                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v29");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v20, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v20");
                                                        asm volatile("vfmacc.vf v21, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v23");
                                                        asm volatile("vfmacc.vf v24, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v24");
                                                        asm volatile("vfmacc.vf v25, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v25");
                                                        asm volatile("vfmacc.vf v26, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v26");
                                                        asm volatile("vfmacc.vf v27, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v27");
                                                        asm volatile("vfmacc.vf v28, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v28");
                                                        asm volatile("vfmacc.vf v29, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v29");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v9");
                                                        asm volatile("vle32.v v30, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v30", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v30"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v30"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v19");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s][c + 4][k]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[r][s][c + 3][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r][s][c + 4][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[r + 1][s][c + 3][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[r + 1][s][c + 4][k + 1 * vl]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dW[r][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v21, (%0)" :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v23, (%0)" :: "r"(&dW[r][s][c + 3][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v24, (%0)" :: "r"(&dW[r][s][c + 4][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v25, (%0)" :: "r"(&dW[r + 1][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v26, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v27, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v28, (%0)" :: "r"(&dW[r + 1][s][c + 3][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v29, (%0)" :: "r"(&dW[r + 1][s][c + 4][k + 2 * vl]) : "memory");
                                        avl -= 2 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 3][k]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 4][k]) : "v9", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v10, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v10", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v10"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v10"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v10"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v10"
                                                                 :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v10"
                                                                 :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v10"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v10"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v10"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v10"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 3]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v10"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 4]) : "v9");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s][c + 4][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 5;
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 2 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 2 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "v11", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 2 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 2 * vl]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 2 * vl]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 2 * vl]) : "v17", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v5");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v11");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v17");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v17");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v5");
                                                        asm volatile("vle32.v v18, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v18", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v18"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v18"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v11");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[r + 1][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 2 * vl]) : "memory");
                                        avl -= 2 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v5", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v5");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int r = 2;
                        for (int s = 0; s < 3; s += 1) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 5; c += 5) {
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 2 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 2 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k + 1 * vl]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k + 1 * vl]) : "v9", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 2 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k + 2 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k + 2 * vl]) : "v14", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v9");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v14");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v10, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v14");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                        asm volatile("vle32.v v15, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v15", "memory");
                                                        asm volatile("vfmacc.vf v5, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 3]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v15"
                                                                     :: "f"(I[n][h + r][w + s][c + 4]) : "v9");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 3][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r][s][c + 4][k + 1 * vl]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[r][s][c + 3][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r][s][c + 4][k + 2 * vl]) : "memory");
                                        avl -= 2 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c + 3][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 4][k]) : "v4", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v5, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v5", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v5"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v5"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v5"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v5"
                                                                 :: "f"(I[n][h + r][w + s][c + 3]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v5"
                                                                 :: "f"(I[n][h + r][w + s][c + 4]) : "v4");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c + 3][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 4][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 5;
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    if (avl > 2 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 2 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v5", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 2 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "v8", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v5");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 2 * vl]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                         t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                        const int h = t13 - 15 * n;
                                                        const int w = t14 - 15 * n - 15 * t13;
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vle32.v v9, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v9", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v9"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v5");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s][c + 1][k + 2 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k + 2 * vl]) : "memory");
                                        avl -= 2 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile("vle32.v v3, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v3", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v3"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v3"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v3"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                }
}
