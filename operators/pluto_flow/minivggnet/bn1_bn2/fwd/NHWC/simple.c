#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float input[restrict N][S][C], float output[restrict N][S][C], float x_norm[restrict N][S][C],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)32) : "memory");
    const size_t channels = vl;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v1", "memory");
                    asm volatile("vfadd.vv v0, v0, v1" ::  : "v0");
                }
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&sum[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                mean[k] = sum[k] * (1.0f / M);
                running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];
            }

            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            asm volatile("vle32.v v2, (%0)" :: "r"(&mean[c]) : "v2", "memory");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v1", "memory");
                    asm volatile("vfsub.vv v1, v1, v2" ::  : "v1");
                    asm volatile("vfmacc.vv v0, v1, v1" ::  : "v0");
                }
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&sq[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                variance[k] = sq[k] * (1.0f / M);
                running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            asm volatile("vle32.v v0, (%0)" :: "r"(&mean[c]) : "v0", "memory");
            asm volatile("vle32.v v1, (%0)" :: "r"(&inv[c]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&gamma[c]) : "v2", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(&beta[c]) : "v3", "memory");
            for (size_t p = 0; p < M; p += 1) {
                asm volatile("vle32.v v4, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v4", "memory");
                asm volatile("vfsub.vv v4, v4, v0" ::  : "v4");
                asm volatile("vfmul.vv v4, v4, v1" ::  : "v4");
                asm volatile("vse32.v v4, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "memory");
                asm volatile("vfmadd.vv v4, v2, v3" ::  : "v4");
                asm volatile("vse32.v v4, (%0)" :: "r"(&output[(p) / S][(p) % S][c]) : "memory");
            }
        }
    }
}
