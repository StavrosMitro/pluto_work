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
                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                            "vmv.v.i v0, 0\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [output] "r"(&dW[r][s][c][k])
                            : "v0", "v1", "v2", "v3", "memory");
                        avl -= vl;
                    }
                }

    for (int c_tile = 0; c_tile < 8; ++c_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 15 * t6; t7 <= 15 * t6 + 15; ++t7)
                for (int t8 = max(240 * t6, 16 * t7 - 1); t8 <= min(240 * t6 + 240, 16 * t7 + 15); ++t8) {
                    const int n_lo = max(max(ceild(16 * t7 - 15, 15), ceild(t8 - 15, 15)), 16 * t6);
                    const int n_hi = min(floord(t8, 15), 16 * t6 + 15);
                    for (int r = 0; r < 3; ++r)
                        for (int s = 0; s < 3; ++s)
                            for (int c = 8 * c_tile; c < 8 * c_tile + 8; ++c) {
                                size_t avl = 64;
                                while (avl > 0) {
                                    const size_t k = 64 - avl;
                                    float *output = &dW[r][s][c][k];
                                    size_t vl;
                                    asm volatile(
                                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                        "vle32.v v0, (%[output])"
                                        : [vl] "=&r"(vl)
                                        : [avl] "r"(avl), [output] "r"(output)
                                        : "v0", "v1", "v2", "v3", "memory");

                                    for (int n = n_lo; n <= n_hi; ++n)
                                        for (int t13 = max(max(ceild(16 * t8 - 15 * n - 15, 15), 15 * n), 16 * t7);
                                             t13 <= min(min(floord(16 * t8 - 15 * n + 15, 15), 15 * n + 15), 16 * t7 + 15); ++t13)
                                            for (int t14 = max(16 * t8, 15 * n + 15 * t13);
                                                 t14 <= min(16 * t8 + 15, 15 * n + 15 * t13 + 15); ++t14) {
                                                const int h = t13 - 15 * n;
                                                const int w = t14 - 15 * n - 15 * t13;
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
