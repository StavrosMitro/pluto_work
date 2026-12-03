#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float input[restrict N][C][S], float output[restrict N][C][S], float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)1024) : "memory");
    const size_t channels = 1;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v1", "memory");
                    asm volatile("vfadd.vv v0, v0, v1" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v1, zero" ::  : "v1");
            asm volatile("vfredusum.vs v1, v0, v1" ::  : "v1");
            asm volatile("vfmv.f.s %0, v1" : "=f"(sum[c]));
            for (size_t k = c; k < c + channels; ++k) {
                mean[k] = sum[k] * (1.0f / M);
                running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];
            }

            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v1", "memory");
                    asm volatile("vfsub.vf v1, v1, %0" :: "f"(mean[c]) : "v1");
                    asm volatile("vfmacc.vv v0, v1, v1" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v1, zero" ::  : "v1");
            asm volatile("vfredusum.vs v1, v0, v1" ::  : "v1");
            asm volatile("vfmv.f.s %0, v1" : "=f"(sq[c]));
            for (size_t k = c; k < c + channels; ++k) {
                variance[k] = sq[k] * (1.0f / M);
                running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            for (size_t p = 0; p < M; p += vl) {
                asm volatile("vle32.v v0, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v0", "memory");
                asm volatile("vfsub.vf v0, v0, %0" :: "f"(mean[c]) : "v0");
                asm volatile("vfmul.vf v0, v0, %0" :: "f"(inv[c]) : "v0");
                asm volatile("vse32.v v0, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "memory");
                asm volatile("vfmv.v.f v1, %0" :: "f"(beta[c]) : "v1");
                asm volatile("vfmacc.vf v1, %0, v0" :: "f"(gamma[c]) : "v1");
                asm volatile("vse32.v v1, (%0)" :: "r"(&output[(p) / S][c][(p) % S]) : "memory");
            }
        }
    }
}
