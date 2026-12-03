#include <stddef.h>

float dI_T[4096][32], dO_T[512][32], W[4096][512];

void kernel(void)
{
    for (int row_base = 0; row_base < 4096; row_base += 32) {
        for (int row = row_base; row < row_base + 32; ++row) {
            size_t avl = 32;
            while (avl > 0) {
                const size_t col = 32 - avl;
                float *out = &dI_T[row][col];
                size_t vl;
                asm volatile(
                    "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                    "vmv.v.i v0, 0"
                    : [vl] "=&r"(vl)
                    : [avl] "r"(avl)
                    : "v0", "v1", "v2", "v3");

                for (int p = 0; p < 512; ++p) {
                    asm volatile(
                        "vle32.v v4, (%[values])\n\t"
                        "vfmacc.vf v0, %[scalar], v4"
                        :: [values] "r"(&dO_T[p][col]), [scalar] "f"(W[row][p])
                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                }

                asm volatile("vse32.v v0, (%0)" :: "r"(out) : "memory");
                avl -= vl;
            }
        }
    }
}
