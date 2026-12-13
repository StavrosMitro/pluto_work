/* Hand-tuned BatchNorm baseline. Schedule SHA-256: c5815e78db489109a37febd6b1ab368ccef74b8673066f3a59f179919797d99f */
#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float input[restrict M][C], float output[restrict M][C], float x_norm[restrict M][C],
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
            for (size_t tile = 0; tile < M; tile += 496) {
                const size_t end = tile + 496 < M ? tile + 496 : M;
                size_t p = tile;
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[p][c]) : "v1", "memory");
                    asm volatile("vfadd.vv v0, v0, v1" ::  : "v0");
                }
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&sum[c]) : "memory");
            asm volatile("vfmul.vf v2, v0, %0" :: "f"(1.0f / M) : "v2");
            asm volatile("vse32.v v2, (%0)" :: "r"(&mean[c]) : "memory");
            asm volatile("vle32.v v1, (%0)" :: "r"(&running_mean[c]) : "v1", "memory");
            asm volatile("vfmul.vf v1, v1, %0" :: "f"(0.9f) : "v1");
            asm volatile("vfmul.vf v0, v2, %0" :: "f"(0.1f) : "v0");
            asm volatile("vfadd.vv v1, v1, v0" ::: "v1");
            asm volatile("vse32.v v1, (%0)" :: "r"(&running_mean[c]) : "memory");

            asm volatile("vmv.v.i v0, 0" ::: "v0");
            for (size_t tile = 0; tile < M; tile += 496) {
                const size_t end = tile + 496 < M ? tile + 496 : M;
                size_t p = tile;
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[p][c]) : "v1", "memory");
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

            asm volatile("vle32.v v1, (%0)" :: "r"(&inv[c]) : "v1", "memory");
            asm volatile("vle32.v v0, (%0)" :: "r"(&gamma[c]) : "v0", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(&beta[c]) : "v3", "memory");
            for (size_t tile = 0; tile < M; tile += 496) {
                const size_t end = tile + 496 < M ? tile + 496 : M;
                for (size_t p = tile; p < end; ++p) {
                    asm volatile("vle32.v v4, (%0)" :: "r"(&input[p][c]) : "v4", "memory");
                    asm volatile("vfsub.vv v4, v4, v2" ::  : "v4");
                    asm volatile("vfmul.vv v4, v4, v1" ::  : "v4");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&x_norm[p][c]) : "memory");
                    asm volatile("vfmadd.vv v4, v0, v3" ::  : "v4");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&output[p][c]) : "memory");
                }
            }
        }
    }
}
