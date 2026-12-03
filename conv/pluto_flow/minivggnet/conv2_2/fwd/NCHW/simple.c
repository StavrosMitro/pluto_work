/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][64][18][18];
float W[64][64][3][3];
float bias[64];
float O[32][64][16][16];

void fwd_NCHW(void)
{
    for (int k_tile = 0; k_tile < 8; ++k_tile)
        for (int n = 0; n < 32; ++n)
            for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k)
                for (int h = 0; h < 16; ++h) {
                    size_t avl = 16;
                    while (avl > 0) {
                        const size_t w = 16 - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [bias] "f"(bias[k]), [output] "r"(&O[n][k][h][w])
                            : "v0", "v1", "v2", "v3", "memory");
                        avl -= vl;
                    }
                }

    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int t6 = 0; t6 <= 1; ++t6)
            for (int t7 = 2 * t6; t7 <= 2 * t6 + 2; ++t7)
                for (int t8 = max(6 * t6, 3 * t7 - 1); t8 <= min(6 * t6 + 6, 3 * t7 + 2); ++t8) {
                    const int c_lo = max(max(ceild(16 * t8 - 3, 3), 32 * t6), 16 * t7 - 1);
                    const int c_hi = min(floord(16 * t8 + 15, 3), 32 * t6 + 31);
                    for (int n = 0; n < 32; ++n)
                        for (int k = 16 * k_tile; k < 16 * k_tile + 16; ++k)
                            for (int h = 0; h < 16; ++h) {
                                size_t avl = 16;
                                while (avl > 0) {
                                    const size_t w = 16 - avl;
                                    float *output = &O[n][k][h][w];
                                    size_t vl;
                                    asm volatile(
                                        "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                        "vle32.v v0, (%[output])"
                                        : [vl] "=&r"(vl)
                                        : [avl] "r"(avl), [output] "r"(output)
                                        : "v0", "v1", "v2", "v3", "memory");

                                    for (int c = c_lo; c <= c_hi; ++c)
                                        for (int t13 = max(max(2 * c, 32 * t7), 16 * t8 - c - 1);
                                             t13 <= min(min(2 * c + 2, 32 * t7 + 31), 16 * t8 - c + 15); ++t13)
                                            for (int t14 = max(32 * t8, 2 * c + 2 * t13);
                                                 t14 <= min(32 * t8 + 31, 2 * c + 2 * t13 + 2); ++t14) {
                                                const int r = t13 - 2 * c;
                                                const int s = t14 - 2 * c - 2 * t13;
                                                asm volatile(
                                                    "vle32.v v4, (%[input])\n\t"
                                                    "vfmacc.vf v0, %[weight], v4"
                                                    :: [input] "r"(&I[n][c][h + r][w + s]),
                                                       [weight] "f"(W[k][c][r][s])
                                                    : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                            }

                                    asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                    avl -= vl;
                                }
                            }
                }
}
