#include <stddef.h>
void kernel(const float x[restrict 1048576], float y[restrict 1048576])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma" : "=r"(vl) : "r"((size_t)32));
    for (size_t tile = 0; tile < 1048576; tile += 32) {
        const size_t end = tile + 32;
        size_t p = tile;
        while (p < end) {
            asm volatile("vle32.v v0, (%0)" :: "r"(&x[p + 0 * vl]) : "v0", "v1", "v2", "v3", "memory");
            asm volatile("vfmax.vf v0, v0, %0" :: "f"(0.0f) : "v0", "v1", "v2", "v3");
            asm volatile("vse32.v v0, (%0)" :: "r"(&y[p + 0 * vl]) : "memory");
            p += 1 * vl;
        }
    }
}
