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
float R[32][16][16][64];

void forward_relu(void)
{
    for (int h_tile = 0; h_tile <= 1; ++h_tile) {
        for (int w_tile = 0; w_tile <= 1; ++w_tile) {
            for (int t7 = 0; t7 <= 70; ++t7) {
                /* Pluto peels t7 == 0 as r = s = 0, c = 0..7. The
                 * lower bound r >= 0 folds that case into the same nest.
                 */
                const int t11_lo = max(0, ceild(8 * t7 - 189, 189));
                const int t11_hi = min(2, floord(8 * t7 + 7, 189));
                for (int n = 0; n <= 31; ++n)
                    for (int h = 8 * h_tile; h <= 8 * h_tile + 7; ++h)
                        for (int w = 8 * w_tile; w <= 8 * w_tile + 7; ++w) {
                            size_t avl = 64;
                            while (avl > 0) {
                                const size_t k = 64 - avl;
                                float *output = &O[n][h][w][k];
                                const float *seed = t7 == 0 ? &bias[k] : output;

                                size_t vl;
                                asm volatile(
                                    "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                                    "vle32.v v0, (%[seed])"
                                    : [vl] "=&r"(vl)
                                    : [avl] "r"(avl), [seed] "r"(seed)
                                    : "v0", "v1", "v2", "v3", "memory");

                                for (int t11 = t11_lo; t11 <= t11_hi; ++t11)
                                    for (int t12 = max(ceild(8 * t7 - 63 * t11 - 63, 63), 2 * t11);
                                         t12 <= min(floord(8 * t7 - 63 * t11 + 7, 63), 2 * t11 + 2); ++t12)
                                        for (int t13 = max(8 * t7, 63 * t11 + 63 * t12);
                                             t13 <= min(8 * t7 + 7, 63 * t11 + 63 * t12 + 63); ++t13) {
                                            const int r = t11;
                                            const int s = t12 - 2 * t11;
                                            const int c = t13 - 63 * t11 - 63 * t12;
                                            const float input = I[n][h + r][w + s][c];
                                            asm volatile(
                                                "vle32.v v4, (%[weight])\n\t"
                                                "vfmacc.vf v0, %[input], v4"
                                                :: [weight] "r"(&W[r][s][c][k]), [input] "f"(input)
                                                : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                                        }

                                asm volatile("vse32.v v0, (%0)" :: "r"(output) : "memory");
                                avl -= vl;
                            }
                        }
            }

            /* Each tile row consists of eight contiguous pixels of 64 channels. */
            for (int n = 0; n <= 31; ++n)
                for (int h = 8 * h_tile; h <= 8 * h_tile + 7; ++h) {
                    size_t avl = 8 * 64;
                    while (avl > 0) {
                        const size_t offset = 8 * 64 - avl;
                        const size_t w = 8 * w_tile + offset / 64;
                        const size_t k = offset % 64;
                        size_t vl;
                        asm volatile(
                            "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                            "vle32.v v0, (%[input])\n\t"
                            "vfmax.vf v0, v0, %[zero]\n\t"
                            "vse32.v v0, (%[output])"
                            : [vl] "=&r"(vl)
                            : [avl] "r"(avl), [input] "r"(&O[n][h][w][k]),
                              [zero] "f"(0.0f), [output] "r"(&R[n][h][w][k])
                            : "v0", "v1", "v2", "v3", "memory");
                        avl -= vl;
                    }
                }
        }
    }
}
