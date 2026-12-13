#include <stddef.h>
void kernel(const float x[restrict 1048576], float y[restrict 1048576], const float dy[restrict 1048576])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"((size_t)32));
    for (size_t tile = 0; tile < 1048576; tile += 32) {
        const size_t end = tile + 32;
        size_t p = tile;
        while (end - p >= 2 * vl) {
            asm volatile("vle32.v v1, (%0)" :: "r"(&x[p + 0 * vl]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&dy[p + 0 * vl]) : "v2", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(&x[p + 1 * vl]) : "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(&dy[p + 1 * vl]) : "v4", "memory");
            asm volatile("vmfgt.vf v0, v1, %0" :: "f"(0.0f) : "v0");
            asm volatile("vmv.v.i v1, 0" ::: "v1");
            asm volatile("vmerge.vvm v1, v1, v2, v0" ::: "v1");
            asm volatile("vse32.v v1, (%0)" :: "r"(&y[p + 0 * vl]) : "memory");
            asm volatile("vmfgt.vf v0, v3, %0" :: "f"(0.0f) : "v0");
            asm volatile("vmv.v.i v3, 0" ::: "v3");
            asm volatile("vmerge.vvm v3, v3, v4, v0" ::: "v3");
            asm volatile("vse32.v v3, (%0)" :: "r"(&y[p + 1 * vl]) : "memory");
            p += 2 * vl;
        }
        while (p < end) {
            asm volatile("vle32.v v1, (%0)" :: "r"(&x[p + 0 * vl]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&dy[p + 0 * vl]) : "v2", "memory");
            asm volatile("vmfgt.vf v0, v1, %0" :: "f"(0.0f) : "v0");
            asm volatile("vmv.v.i v1, 0" ::: "v1");
            asm volatile("vmerge.vvm v1, v1, v2, v0" ::: "v1");
            asm volatile("vse32.v v1, (%0)" :: "r"(&y[p + 0 * vl]) : "memory");
            p += 1 * vl;
        }
    }
}
