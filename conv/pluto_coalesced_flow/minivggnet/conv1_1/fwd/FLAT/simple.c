/* Handwritten RVV lowering of tiled.c, output stationary across all 27 products. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][3][1158];
float W[32][3][3][3];
float bias[32];
float O[32][32][1088];

void fwd_FLAT(void)
{
    for (int k_tile = 0; k_tile < 4; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int n = 0; n < 32; ++n)
                for (int k = 8 * k_tile; k < 8 * k_tile + 8; ++k) {
                    size_t avl = min(512, 1088 - 512 * t_tile);
                    while (avl > 0) {
                        const size_t t = (size_t)min(1088, 512 * t_tile + 512) - avl;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                            "vfmv.v.f v0, %[bias]\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [bias] "f"(bias[k]), [output] "r"(&O[n][k][t])
                            : "v0", "v1", "v2", "v3", "memory");
                        avl -= vl;
                    }
                }

    for (int k_tile = 0; k_tile < 2; ++k_tile)
        for (int t_tile = 0; t_tile < 3; ++t_tile) {
            const size_t tile_span = min(512, 1088 - 512 * t_tile);
            for (int n = 0; n < 32; ++n)
                for (int k = 16 * k_tile; k < 16 * k_tile + 16; ++k) {
                    size_t avl = tile_span;
                    while (avl > 0) {
                        const size_t t = 512 * (size_t)t_tile + tile_span - avl;
                        float *output = &O[n][k][t];
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                            "vle32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [output] "r"(output)
                            : "v0", "v1", "v2", "v3", "memory");

                        for (int c = 0; c < 3; ++c)
                            for (int t11 = 2 * c; t11 <= 2 * c + 2; ++t11)
                                for (int t12 = 2 * c + 2 * t11;
                                     t12 <= 2 * c + 2 * t11 + 2; ++t12) {
                                    const int r = t11 - 2 * c;
                                    const int s = t12 - 2 * c - 2 * t11;
                                    asm volatile(
                                        "vle32.v v4, (%[input])\n\t"
                                        "vfmacc.vf v0, %[weight], v4"
                                        :: [input] "r"(&I[n][c][t + 34 * r + s]),
                                           [weight] "f"(W[k][c][r][s])
                                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                }

                        asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                        avl -= vl;
                    }
                }
        }
}
