/* Hand-tuned BatchNorm baseline. Schedule SHA-256: 0cb4cab7f4511390e5ff690206778d2edd0b9b36d77cc40a2b2cf62c3f9f9071 */
#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float d_output[restrict M][C], const float x_norm[restrict M][C],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict M][C], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict M][C],
            float inv[restrict C])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)32) : "memory");
    const size_t channels = vl;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            asm volatile("vmv.v.i v1, 0" ::  : "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2");
            asm volatile("vmv.v.i v3, 0" ::  : "v3");
            asm volatile("vle32.v v6, (%0)" :: "r"(&gamma[c]) : "v6", "memory");
            for (size_t tile = 0; tile < M; tile += 680) {
                const size_t end = tile + 680 < M ? tile + 680 : M;
                size_t p = tile;
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v4, (%0)" :: "r"(&d_output[p][c]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)" :: "r"(&x_norm[p][c]) : "v5", "memory");
                    asm volatile("vfmacc.vv v0, v4, v5" ::  : "v0");
                    asm volatile("vfadd.vv v1, v1, v4" ::  : "v1");
                    asm volatile("vfmul.vv v4, v4, v6" ::  : "v4");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&dxnorm[p][c]) : "memory");
                    asm volatile("vfadd.vv v2, v2, v4" ::  : "v2");
                    asm volatile("vfmacc.vv v3, v4, v5" ::  : "v3");
                }
            }
            asm volatile("vse32.v v0, (%0)" :: "r"(&d_gamma[c]) : "memory");
            asm volatile("vse32.v v1, (%0)" :: "r"(&d_beta[c]) : "memory");
            asm volatile("vse32.v v2, (%0)" :: "r"(&S1[c]) : "memory");
            asm volatile("vse32.v v3, (%0)" :: "r"(&S2[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            /* The stored S1 and S2 remain live in v2 and v3. */
            asm volatile("vle32.v v0, (%0)" :: "r"(&inv[c]) : "v0", "memory");
            for (size_t tile = 0; tile < M; tile += 680) {
                const size_t end = tile + 680 < M ? tile + 680 : M;
                for (size_t p = tile; p < end; ++p) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&x_norm[p][c]) : "v1", "memory");
                    asm volatile("vle32.v v4, (%0)" :: "r"(&dxnorm[p][c]) : "v4", "memory");
                    asm volatile("vfmadd.vv v1, v3, v2" ::: "v1");
                    asm volatile("vfnmsac.vf v4, %0, v1" :: "f"((1.0f / M)) : "v4");
                    asm volatile("vfmul.vv v4, v4, v0" ::  : "v4");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&d_input[p][c]) : "memory");
                }
            }
        }
    }
}
