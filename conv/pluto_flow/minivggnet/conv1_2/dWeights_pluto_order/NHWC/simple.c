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
                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                        "vmv.v.i v0, 0\n\t"
                        "vse32.v v0, (%[output])"
                        : [vl] "=&r"(vl)
                        : [avl] "r"(avl), [output] "r"(&dW[r][s][c][k])
                        : "v0", "v1", "v2", "v3", "memory");
                    avl -= vl;
                }
            }

    for (int c_tile = 0; c_tile < 4; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 31 * t6; t7 <= 31 * t6 + 31; ++t7)
                for (int t8 = max(31 * t6 + 31 * t7, 32 * t7 - 2); t8 <= min(min(992 * t6 + 992, 32 * t7 + 31), 31 * t6 + 31 * t7 + 60); ++t8) {
                    const int n_lo = max(max(max(ceild(16 * t7 - 31, 31), ceild(-496 * t7 + 16 * t8 - 496, 31)),
                                             ceild(t8 - 62, 62)), 16 * t6);
                    const int n_hi = min(min(floord(-496 * t7 + 16 * t8 + 15, 31), floord(t8, 62)), 16 * t6 + 15);
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int c = 8 * c_tile; c < 8 * c_tile + 8; ++c) {
                                size_t avl = 32;
                                while (avl > 0) {
                                    const size_t k = 32 - avl;
                                    float *output = &dW[r][s][c][k];
                                    size_t vl;
                                    asm volatile(
                                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                        "vle32.v v0, (%[output])"
                                        : [vl] "=&r"(vl)
                                        : [avl] "r"(avl), [output] "r"(output)
                                        : "v0", "v1", "v2", "v3", "memory");

                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 31 * n - 31, 31), 31 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 31 * n + 15, 31), 31 * n + 31), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 31 * n + 31 * t13);
                                                 t14 <= min(16 * t8 + 15, 31 * n + 31 * t13 + 31); ++t14) {
                                                const int h = t13 - 31 * n;
                                                const int w = t14 - 31 * n - 31 * t13;
                                                asm volatile(
                                                    "vle32.v v4, (%[grad])\n\t"
                                                    "vfmacc.vf v0, %[input], v4"
                                                    :: [grad] "r"(&dO[n][h][w][k]),
                                                       [input] "f"(I[n][h + r][w + s][c])
                                                    : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                            }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                    avl -= vl;
                                }
                            }
                }
}
