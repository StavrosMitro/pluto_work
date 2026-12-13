#include <stddef.h>
void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"((size_t)32));
    for (size_t tile = 0; tile < 1048576; tile += 32) {
        const size_t end = tile + 32;
        size_t p = tile;
        while (p < end) {
            asm volatile("vle32.v v4, (%0)" :: "r"(&x[p + 0 * vl]) : "v4", "v5", "v6", "v7", "memory");
            asm volatile("vle32.v v8, (%0)" :: "r"(&dy[p + 0 * vl]) : "v8", "v9", "v10", "v11", "memory");
            asm volatile("vmfgt.vf v0, v4, %0" :: "f"(0.0f) : "v0");
            asm volatile("vmv.v.i v4, 0" ::: "v4", "v5", "v6", "v7");
            asm volatile("vmerge.vvm v4, v4, v8, v0" ::: "v4", "v5", "v6", "v7");
            asm volatile("vse32.v v4, (%0)" :: "r"(&y[p + 0 * vl]) : "memory");
            p += 1 * vl;
        }
    }
}
