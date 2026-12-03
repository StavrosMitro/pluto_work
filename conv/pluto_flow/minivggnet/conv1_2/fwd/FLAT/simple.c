/* Handwritten RVV lowering of tiled.c, output stationary within each reduction tile. */
#include <stddef.h>

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][1158];
float W[32][32][3][3];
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
        for (int t_tile = 0; t_tile < 3; ++t_tile)
            for (int t6 = 0; t6 <= 2; ++t6)
                for (int t7 = max(2 * t6, 3 * t6 - 1); t7 <= min(6, 3 * t6 + 2); ++t7) {
                    const int c_lo = max(max(0, ceild(16 * t7 - 3, 3)), 16 * t6 - 1);
                    const int c_hi = min(31, floord(16 * t7 + 15, 3));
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

                                for (int c = c_lo; c <= c_hi; ++c)
                                    for (int t11 = max(max(2 * c, 32 * t6), 16 * t7 - c - 1);
                                         t11 <= min(min(2 * c + 2, 32 * t6 + 31), 16 * t7 - c + 15); ++t11)
                                        for (int t12 = max(32 * t7, 2 * c + 2 * t11);
                                             t12 <= min(32 * t7 + 31, 2 * c + 2 * t11 + 2); ++t12) {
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
