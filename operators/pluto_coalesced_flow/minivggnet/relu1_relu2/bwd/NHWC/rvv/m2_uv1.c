#include <stddef.h>
void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma" : "=r"(vl) : "r"((size_t)32));
    for (size_t tile = 0; tile < 1048576; tile += 32) {
        const size_t end = tile + 32;
        size_t p = tile;
        while (p < end) {
            asm volatile("vle32.v v2, (%0)" :: "r"(&x[p + 0 * vl]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(&dy[p + 0 * vl]) : "v4", "v5", "memory");
            asm volatile("vmfgt.vf v0, v2, %0" :: "f"(0.0f) : "v0");
            asm volatile("vmv.v.i v2, 0" ::: "v2", "v3");
            asm volatile("vmerge.vvm v2, v2, v4, v0" ::: "v2", "v3");
            asm volatile("vse32.v v2, (%0)" :: "r"(&y[p + 0 * vl]) : "memory");
            p += 1 * vl;
        }
    }
}
