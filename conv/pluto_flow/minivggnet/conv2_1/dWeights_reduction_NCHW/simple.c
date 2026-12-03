/* Handwritten RVV reduction of Pluto's t14 (w) loop. */
#include <stddef.h>

#include "../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I[32][32][18][18];
float dO[32][64][16][16];
float dW[64][32][3][3];

void dWeights_NCHW(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m4, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 16u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t5 = 0; t5 <= 1; ++t5)
                for (int t6 = 15 * t5; t6 <= min(20, 15 * t5 + 15); ++t6)
                    for (int t7 = max(240 * t5, 16 * t6 - 1);
                         t7 <= min(min(320, 240 * t5 + 240), 16 * t6 + 15); ++t7) {
                        const int n_lo = max(ceild(t7 - 10, 10), 24 * t5);
                        const int n_hi = min(min(31, floord(t7, 10)), 24 * t5 + 23);

                        for (int k = 32 * k_tile; k <= 32 * k_tile + 31; ++k)
                            for (int c = 16 * c_tile; c <= 16 * c_tile + 15; ++c)
                                for (int r = 0; r <= 2; ++r)
                                    for (int s = 0; s <= 2; ++s) {
                                        /* v0-v3 accumulate all strips for this weight and tile. */
                                        asm volatile(
                                            "vsetvli zero, %[span], e32, m4, ta, ma\n\t"
                                            "vmv.v.i v0, 0"
                                            :: [span] "r"(reduce_vl)
                                            : "v0", "v1", "v2", "v3");

                                        for (int n = n_lo; n <= n_hi; ++n)
                                            for (int t13 = max(max(ceild(8 * t7 - 5 * n - 5, 5), 15 * n), 24 * t6);
                                                 t13 <= min(min(floord(8 * t7 - 5 * n + 7, 5), 15 * n + 15), 24 * t6 + 23);
                                                 ++t13) {
                                                const int h = t13 - 15 * n;
                                                const int w_base = 15 * n + 15 * t13;
                                                const int w_lo = max(24 * t7, w_base) - w_base;
                                                const int w_hi = min(24 * t7 + 23, w_base + 15) - w_base;
                                                size_t avl = (size_t)max(0, w_hi - w_lo + 1);
                                                int w = w_lo;

                                                while (avl > 0) {
                                                    size_t vl;
                                                    asm volatile(
                                                        "vsetvli %[vl], %[avl], e32, m4, tu, ma\n\t"
                                                        "vle32.v v4, (%[input])\n\t"
                                                        "vle32.v v8, (%[grad])\n\t"
                                                        "vfmacc.vv v0, v4, v8"
                                                        : [vl] "=&r"(vl)
                                                        : [avl] "r"(avl), [input] "r"(&I[n][c][h + r][w + s]),
                                                          [grad] "r"(&dO[n][k][h][w])
                                                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7",
                                                          "v8", "v9", "v10", "v11", "memory");
                                                    w += (int)vl;
                                                    avl -= vl;
                                                }
                                            }

                                        float partial;
                                        asm volatile(
                                            "vsetvli zero, %[span], e32, m4, ta, ma\n\t"
                                            "vmv.s.x v12, zero\n\t"
                                            "vfredusum.vs v16, v0, v12\n\t"
                                            "vfmv.f.s %[sum], v16"
                                            : [sum] "=f"(partial)
                                            : [span] "r"(reduce_vl)
                                            : "v12", "v16");
                                        dW[k][c][r][s] += partial;
                                    }
                    }
}
