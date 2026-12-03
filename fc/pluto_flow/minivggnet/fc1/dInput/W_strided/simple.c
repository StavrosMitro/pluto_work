#include <stddef.h>

float dI[32][4096], dO[32][512], W[4096][512];

void kernel(void)
{
    /* Group independent c values into lanes and retain Pluto's c tile
       boundaries and per-output k order. W is in its original CK layout. */
    for (int col_base = 0; col_base < 4096; col_base += 1024) {
        for (int row = 0; row < 32; ++row) {
            size_t avl = 1024;
            while (avl > 0) {
                const size_t col = col_base + 1024 - avl;
                float *out = &dI[row][col];
                size_t vl;
                asm volatile(
                    "vsetvli %[vl], %[avl], e32, m4, ta, ma\n\t"
                    "vmv.v.i v0, 0"
                    : [vl] "=&r"(vl)
                    : [avl] "r"(avl)
                    : "v0", "v1", "v2", "v3");

                for (int p = 0; p < 512; ++p) {
                    asm volatile(
                        "vlse32.v v4, (%[values]), %[stride]\n\t"
                        "vfmacc.vf v0, %[scalar], v4"
                        :: [values] "r"(&W[col][p]), [scalar] "f"(dO[row][p]), [stride] "r"((size_t)512 * sizeof(float))
                        : "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7", "memory");
                }

                asm volatile("vse32.v v0, (%0)" :: "r"(out) : "memory");
                avl -= vl;
            }
        }
    }
}
