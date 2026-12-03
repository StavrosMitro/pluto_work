/* Handwritten RVV reduction of Pluto's t12 (t) loop. */
#include <stddef.h>

#include "../memcpy_vec.h"
#include "../memset_vec.h"

#define ceild(n, d)  (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

float I_raw[32][64][16][16];
float dO_raw[32][64][16][16];
float I[32][64][326];
float dO[32][64][288];
float dW[64][64][3][3];

void pad_dWeights_FLAT(void)
{
    /* I has an 18 x 18 padded plane plus two trailing guard elements. */
    memset_vectorized_zero_f32(&I[0][0][0], sizeof(I) / sizeof(float));
    /* Positions 16 and 17 of each dO row stay zero. */
    memset_vectorized_zero_f32(&dO[0][0][0], sizeof(dO) / sizeof(float));
    for (int n = 0; n < 32; ++n) {
        for (int c = 0; c < 64; ++c)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&I[n][c][18 * (h + 1) + 1], I_raw[n][c][h],
                                      sizeof(I_raw[n][c][h]) / sizeof(float));
        for (int k = 0; k < 64; ++k)
            for (int h = 0; h < 16; ++h)
                memcpy_vectorized_f32(&dO[n][k][18 * h], dO_raw[n][k][h],
                                      sizeof(dO_raw[n][k][h]) / sizeof(float));
    }
}

void dWeights_FLAT(void)
{
    memset_vectorized_zero_f32(&dW[0][0][0][0], sizeof(dW) / sizeof(float));

    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m4, ta, ma" : "=r"(vlmax));
    const size_t reduce_vl = min(vlmax, 80u);

    for (int k_tile = 0; k_tile <= 1; ++k_tile)
        for (int c_tile = 0; c_tile <= 1; ++c_tile)
            for (int t6 = 0; t6 <= 114; ++t6) {
                const int n_lo = max(0, ceild(80 * t6 - 287, 287));
                const int n_hi = min(31, floord(80 * t6 + 79, 287));

                for (int k = 32 * k_tile; k <= 32 * k_tile + 31; ++k)
                    for (int c = 40 * c_tile; c <= min(63, 40 * c_tile + 39); ++c)
                        for (int r = 0; r <= 2; ++r)
                            for (int s = 0; s <= 2; ++s) {
                                /* v0-v3 accumulate all strips for this weight and tile. */
                                asm volatile(
                                    "vsetvli zero, %[span], e32, m4, ta, ma\n\t"
                                    "vmv.v.i v0, 0"
                                    :: [span] "r"(reduce_vl)
                                    : "v0", "v1", "v2", "v3");

                                for (int n = n_lo; n <= n_hi; ++n) {
                                    const int t_lo = max(287 * n, 80 * t6) - 287 * n;
                                    const int t_hi = min(287 * n + 287, 80 * t6 + 79) - 287 * n;
                                    size_t avl = (size_t)(t_hi - t_lo + 1);
                                    int t = t_lo;

                                    while (avl > 0) {
                                        size_t vl;
                                        asm volatile(
                                            "vsetvli %[vl], %[avl], e32, m4, tu, ma\n\t"
                                            "vle32.v v4, (%[input])\n\t"
                                            "vle32.v v8, (%[grad])\n\t"
                                            "vfmacc.vv v0, v4, v8"
                                            : [vl] "=&r"(vl)
                                            : [avl] "r"(avl), [input] "r"(&I[n][c][t + 18 * r + s]),
                                              [grad] "r"(&dO[n][k][t])
                                            : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7",
                                              "v8", "v9", "v10", "v11", "memory");
                                        t += (int)vl;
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
