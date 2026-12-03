#include <stddef.h>

float I[32][512], W[512][100], O[32][100], bias[100];

void kernel(void)
{
    for (int row = 0; row < 32; ++row) {
        size_t avl = 100;
        while (avl > 0) {
            const size_t col = 100 - avl;
            float *out = &O[row][col];
            size_t vl;
            asm volatile(
                "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                "vle32.v v0, (%[seed])"
                : [vl] "=&r"(vl)
                : [avl] "r"(avl), [seed] "r"(&bias[col])
                : "v0", "v1", "v2", "v3", "memory");

            for (int p = 0; p < 512; ++p) {
                asm volatile(
                    "vle32.v v4, (%[values])\n\t"
                    "vfmacc.vf v0, %[scalar], v4"
                    :: [values] "r"(&W[p][col]), [scalar] "f"(I[row][p])
                    : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
            }

            asm volatile("vse32.v v0, (%0)" :: "r"(out) : "memory");
            avl -= vl;
        }
    }
}
