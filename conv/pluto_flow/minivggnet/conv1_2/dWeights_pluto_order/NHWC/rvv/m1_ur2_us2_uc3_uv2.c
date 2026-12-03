/* Generated from simple.c by generate_backward_unrolls.py.
 * LMUL=1, factors=(2, 2, 3, 2), peak vector registers=25.
 */
/* Handwritten RVV lowering of tiled.c, with output lanes along k. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][34][34][32];
float dW[3][3][32][32];
float dO[32][32][32][32];

void dWeights_NHWC(void)
{
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            for (int c = 0; c < 32; ++c) {
                size_t avl = 32;
                while (avl > 0) {
                    const size_t k = 32 - avl;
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

    for (int c_tile = 0; c_tile < 4; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 31 * t6; t7 <= 31 * t6 + 31; ++t7)
                for (int t8 = max(31 * t6 + 31 * t7, 32 * t7 - 2); t8 <= min(min(992 * t6 + 992, 32 * t7 + 31), 31 * t6 + 31 * t7 + 60); ++t8) {
                    const int n_lo = max(max(max(ceild(16 * t7 - 31, 31), ceild(-496 * t7 + 16 * t8 - 496, 31)),
                                             ceild(t8 - 62, 62)), 16 * t6);
                    const int n_hi = min(min(floord(-496 * t7 + 16 * t8 + 15, 31), floord(t8, 62)), 16 * t6 + 15);
                    for (int r = 0; r < 2; r += 2) {
                        for (int s = 0; s < 2; s += 2) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 2][k]) : "v11", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "v15", "memory");
                                        asm volatile("vle32.v v16, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "v16", "memory");
                                        asm volatile("vle32.v v17, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k + 1 * vl]) : "v17", "memory");
                                        asm volatile("vle32.v v18, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v18", "memory");
                                        asm volatile("vle32.v v19, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v19", "memory");
                                        asm volatile("vle32.v v20, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "v20", "memory");
                                        asm volatile("vle32.v v21, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k + 1 * vl]) : "v21", "memory");
                                        asm volatile("vle32.v v22, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k + 1 * vl]) : "v22", "memory");
                                        asm volatile("vle32.v v23, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 2][k + 1 * vl]) : "v23", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v24", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 2]) : "v11");
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v24", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v20");
                                                        asm volatile("vfmacc.vf v21, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 2]) : "v23");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v24", "memory");
                                                        asm volatile("vfmacc.vf v12, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v15");
                                                        asm volatile("vfmacc.vf v16, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v16");
                                                        asm volatile("vfmacc.vf v17, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v17");
                                                        asm volatile("vfmacc.vf v18, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v18");
                                                        asm volatile("vfmacc.vf v19, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v19");
                                                        asm volatile("vfmacc.vf v20, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v20");
                                                        asm volatile("vfmacc.vf v21, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v21");
                                                        asm volatile("vfmacc.vf v22, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v22");
                                                        asm volatile("vfmacc.vf v23, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 2]) : "v23");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v24, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v24", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v24"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v24"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 2]) : "v11");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s + 1][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r + 1][s + 1][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v16, (%0)" :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v17, (%0)" :: "r"(&dW[r][s + 1][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v18, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v19, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v20, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v21, (%0)" :: "r"(&dW[r + 1][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v22, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v23, (%0)" :: "r"(&dW[r + 1][s + 1][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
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
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 2][k]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 2][k]) : "v11", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v12, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v12", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v12"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v7");
                                                    asm volatile("vfmacc.vf v8, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v8");
                                                    asm volatile("vfmacc.vf v9, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v9");
                                                    asm volatile("vfmacc.vf v10, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v10");
                                                    asm volatile("vfmacc.vf v11, %0, v12"
                                                                 :: "f"(I[n][h + r + 1][w + s + 1][c + 2]) : "v11");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s + 1][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r + 1][s + 1][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "v7", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "v11", "memory");
                                        asm volatile("vle32.v v12, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v12", "memory");
                                        asm volatile("vle32.v v13, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v13", "memory");
                                        asm volatile("vle32.v v14, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k + 1 * vl]) : "v14", "memory");
                                        asm volatile("vle32.v v15, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k + 1 * vl]) : "v15", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v16", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v7");
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v16", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v15");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v16", "memory");
                                                        asm volatile("vfmacc.vf v8, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v11");
                                                        asm volatile("vfmacc.vf v12, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v12");
                                                        asm volatile("vfmacc.vf v13, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v13");
                                                        asm volatile("vfmacc.vf v14, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v14");
                                                        asm volatile("vfmacc.vf v15, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v15");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v16, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v16", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v16"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v16"
                                                                     :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v7");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v12, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v13, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v14, (%0)" :: "r"(&dW[r + 1][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v15, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c][k]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "v7", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v8, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v8", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v8"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v5");
                                                    asm volatile("vfmacc.vf v6, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s + 1][c]) : "v6");
                                                    asm volatile("vfmacc.vf v7, %0, v8"
                                                                 :: "f"(I[n][h + r + 1][w + s + 1][c + 1]) : "v7");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s + 1][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                        {
                            const int s = 2;
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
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
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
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
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v5");
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v11");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v11");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 2]) : "v5");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r + 1][s][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r + 1][s][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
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
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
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
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v3", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "v7", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v3");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v7");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v7");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                                     :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v3");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r + 1][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r + 1][s][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r + 1][s][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r + 1][s][c + 1][k]) : "v3", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(I[n][h + r + 1][w + s][c]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(I[n][h + r + 1][w + s][c + 1]) : "v3");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r + 1][s][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r + 1][s][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                    {
                        const int r = 2;
                        for (int s = 0; s < 2; s += 2) {
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k]) : "v5", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v7", "memory");
                                        asm volatile("vle32.v v8, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v8", "memory");
                                        asm volatile("vle32.v v9, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "v9", "memory");
                                        asm volatile("vle32.v v10, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "v10", "memory");
                                        asm volatile("vle32.v v11, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k + 1 * vl]) : "v11", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v11");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v6, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v7");
                                                        asm volatile("vfmacc.vf v8, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v8");
                                                        asm volatile("vfmacc.vf v9, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v9");
                                                        asm volatile("vfmacc.vf v10, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v10");
                                                        asm volatile("vfmacc.vf v11, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v11");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v12, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v12", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v12"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s + 1][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v8, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v9, (%0)" :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v10, (%0)" :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v11, (%0)" :: "r"(&dW[r][s + 1][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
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
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 2][k]) : "v5", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v6, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v6", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s + 1][c]) : "v3");
                                                    asm volatile("vfmacc.vf v4, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v4");
                                                    asm volatile("vfmacc.vf v5, %0, v6"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 2]) : "v5");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s + 1][c + 2][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v3", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v5", "memory");
                                        asm volatile("vle32.v v6, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "v6", "memory");
                                        asm volatile("vle32.v v7, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "v7", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v7");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v4, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v5");
                                                        asm volatile("vfmacc.vf v6, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v6");
                                                        asm volatile("vfmacc.vf v7, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v7");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v8, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v8", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v8"
                                                                     :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v6, (%0)" :: "r"(&dW[r][s + 1][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v7, (%0)" :: "r"(&dW[r][s + 1][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s + 1][c][k]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s + 1][c + 1][k]) : "v3", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v4, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v4", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    asm volatile("vfmacc.vf v2, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s + 1][c]) : "v2");
                                                    asm volatile("vfmacc.vf v3, %0, v4"
                                                                 :: "f"(I[n][h + r][w + s + 1][c + 1]) : "v3");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s + 1][c][k]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s + 1][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                        {
                            const int s = 2;
                            for (int c = 8 * c_tile; c < 8 * c_tile + 6; c += 3) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k]) : "v2", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v3", "memory");
                                        asm volatile("vle32.v v4, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v4", "memory");
                                        asm volatile("vle32.v v5, (%0)"
                                                     :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "v5", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v6", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v6", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v5");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v6", "memory");
                                                        asm volatile("vfmacc.vf v3, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v3");
                                                        asm volatile("vfmacc.vf v4, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v4");
                                                        asm volatile("vfmacc.vf v5, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v5");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v6, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v6", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vfmacc.vf v2, %0, v6"
                                                                     :: "f"(I[n][h + r][w + s][c + 2]) : "v2");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c + 2][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v4, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v5, (%0)" :: "r"(&dW[r][s][c + 2][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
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
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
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
                            {
                                const int c = 8 * c_tile + 6;
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    if (avl > 1 * vlmax) {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(vlmax));
                                        const size_t tail_vl = min(vl, avl - 1 * vl);
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vle32.v v2, (%0)"
                                                     :: "r"(&dW[r][s][c][k + 1 * vl]) : "v2", "memory");
                                        asm volatile("vle32.v v3, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "v3", "memory");
                                        if (tail_vl == vl) {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v4", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v4", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v3");
                                                    }
                                        } else {
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][h][w][k + 1 * vl]) : "v4", "memory");
                                                        asm volatile("vfmacc.vf v2, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v2");
                                                        asm volatile("vfmacc.vf v3, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v3");
                                                    }
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(vl));
                                            for (int n = n_lo; n <= n_hi; ++n)
                                                for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                     t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                    for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                         t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                        const int h = t13 - 31 * n;
                                                        const int w = t14 - 31 * n - 31 * t13;
                                                        asm volatile("vle32.v v4, (%0)"
                                                                     :: "r"(&dO[n][h][w][k]) : "v4", "memory");
                                                        asm volatile("vfmacc.vf v0, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                        asm volatile("vfmacc.vf v1, %0, v4"
                                                                     :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                    }
                                        }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        if (tail_vl != vl) {
                                            asm volatile("vsetvli zero, %0, e32, m1, ta, ma" :: "r"(tail_vl));
                                        }
                                        asm volatile("vse32.v v2, (%0)" :: "r"(&dW[r][s][c][k + 1 * vl]) : "memory");
                                        asm volatile("vse32.v v3, (%0)" :: "r"(&dW[r][s][c + 1][k + 1 * vl]) : "memory");
                                        avl -= 1 * vl + tail_vl;
                                    } else {
                                        size_t vl;
                                        asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));
                                        asm volatile("vle32.v v0, (%0)"
                                                     :: "r"(&dW[r][s][c][k]) : "v0", "memory");
                                        asm volatile("vle32.v v1, (%0)"
                                                     :: "r"(&dW[r][s][c + 1][k]) : "v1", "memory");
                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                                 t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                                for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                     t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                    const int h = t13 - 31 * n;
                                                    const int w = t14 - 31 * n - 31 * t13;
                                                    asm volatile("vle32.v v2, (%0)"
                                                                 :: "r"(&dO[n][h][w][k]) : "v2", "memory");
                                                    asm volatile("vfmacc.vf v0, %0, v2"
                                                                 :: "f"(I[n][h + r][w + s][c]) : "v0");
                                                    asm volatile("vfmacc.vf v1, %0, v2"
                                                                 :: "f"(I[n][h + r][w + s][c + 1]) : "v1");
                                                }
                                        asm volatile("vse32.v v0, (%0)" :: "r"(&dW[r][s][c][k]) : "memory");
                                        asm volatile("vse32.v v1, (%0)" :: "r"(&dW[r][s][c + 1][k]) : "memory");
                                        avl -= vl;
                                    }
                                }
                            }
                        }
                    }
                }
}
