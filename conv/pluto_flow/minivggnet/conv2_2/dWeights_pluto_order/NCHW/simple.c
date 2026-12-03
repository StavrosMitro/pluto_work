/* Handwritten RVV lowering of tiled.c, with output lanes along s. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][18][18];
float dW[64][64][3][3];
float dO[32][64][16][16];

void dWeights_NCHW(void)
{
    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int c_tile = 0; c_tile < 2; ++c_tile)
            for (int k = 32 * k_tile; k < 32 * k_tile + 32; ++k)
                for (int c = 32 * c_tile; c < 32 * c_tile + 32; ++c)
                    for (int r = 0; r < 3; ++r) {
                        size_t avl = 3;
                        while (avl > 0) {
                            const size_t s = 3 - avl;
                            size_t vl;
                            asm volatile(
                                "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                "vmv.v.i v0, 0\n\t"
                                "vse32.v v0, (%[output])"
                                : [vl] "=&r"(vl)
                                : [avl] "r"(avl), [output] "r"(&dW[k][c][r][s])
                                : "v0", "v1", "v2", "v3", "memory");
                            avl -= vl;
                        }
                    }

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int c_tile = 0; c_tile < 8; ++c_tile)
            for (int t6 = 0; t6 < 4; ++t6)
                for (int t7 = 15 * t6; t7 <= 15 * t6 + 15; ++t7)
                    for (int t8 = max(15 * t6 + 15 * t7, 16 * t7 - 2);
                         t8 <= min(min(240 * t6 + 240, 16 * t7 + 15), 15 * t6 + 15 * t7 + 28); ++t8) {
                        const int n_lo = max(max(max(ceild(8 * t7 - 15, 15), ceild(-120 * t7 + 8 * t8 - 120, 15)),
                                                 ceild(t8 - 30, 30)), 8 * t6);
                        const int n_hi = min(min(floord(-120 * t7 + 8 * t8 + 7, 15), floord(t8, 30)), 8 * t6 + 7);
                        /* Skip empty batch intervals before loading the accumulator. */
                        if (n_lo > n_hi)
                            continue;
                        for (int k = 32 * k_tile; k < 32 * k_tile + 32; ++k)
                            for (int c = 8 * c_tile; c < 8 * c_tile + 8; ++c)
                                for (int r = 0; r < 3; ++r) {
                                    size_t avl = 3;
                                    while (avl > 0) {
                                        const size_t s = 3 - avl;
                                        float *output = &dW[k][c][r][s];
                                        size_t vl;
                                        asm volatile(
                                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                            "vle32.v v0, (%[output])"
                                            : [vl] "=&r"(vl)
                                            : [avl] "r"(avl), [output] "r"(output)
                                            : "v0", "v1", "v2", "v3", "memory");

                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t8 - 15 * n - 15, 15), 15 * n), 8 * t7);
                                                 t13 <= min(min(floord(8 * t8 - 15 * n + 7, 15), 15 * n + 15), 8 * t7 + 7); ++t13)
                                                for (int t14 = max(8 * t8, 15 * n + 15 * t13);
                                                     t14 <= min(8 * t8 + 7, 15 * n + 15 * t13 + 15); ++t14) {
                                                    const int h = t13 - 15 * n;
                                                    const int w = t14 - 15 * n - 15 * t13;
                                                    asm volatile(
                                                        "vle32.v v4, (%[input])\n\t"
                                                        "vfmacc.vf v0, %[grad], v4"
                                                        :: [input] "r"(&I[n][c][h + r][w + s]),
                                                           [grad] "f"(dO[n][k][h][w])
                                                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                                }

                                        asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                        avl -= vl;
                                    }
                                }
                    }
}
