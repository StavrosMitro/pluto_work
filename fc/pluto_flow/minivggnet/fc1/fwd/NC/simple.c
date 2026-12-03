#include <stddef.h>

#define min(a, b) ((a) < (b) ? (a) : (b))

float I[32][4096], W[4096][512], O[32][512], bias[512];

void kernel(void)
{
    for (int red_base = 0; red_base < 4096; red_base += 1024) {
        for (int row = 0; row < 32; ++row) {
            size_t avl = 512;
            while (avl > 0) {
                const size_t col = 512 - avl;
                float *out = &O[row][col];
                size_t vl;
                asm volatile(
                    "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                    "vle32.v v0, (%[seed])"
                    : [vl] "=&r"(vl)
                    : [avl] "r"(avl), [seed] "r"(red_base == 0 ? &bias[col] : out)
                    : "v0", "v1", "v2", "v3", "memory");

                for (int p = red_base; p < min(red_base + 1024, 4096); ++p) {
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
}
