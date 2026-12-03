#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float d_output[restrict N][C][S], const float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict N][C][S], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict N][C][S],
            float inv[restrict C])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)1024) : "memory");
    const size_t channels = 1;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            asm volatile("vmv.v.i v1, 0" ::  : "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2");
            asm volatile("vmv.v.i v3, 0" ::  : "v3");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v4, (%0)" :: "r"(&d_output[(p) / S][c][(p) % S]) : "v4", "memory");
                    asm volatile("vle32.v v5, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v5", "memory");
                    asm volatile("vfmacc.vv v0, v4, v5" ::  : "v0");
                    asm volatile("vfadd.vv v1, v1, v4" ::  : "v1");
                    asm volatile("vfmul.vf v4, v4, %0" :: "f"(gamma[c]) : "v4");
                    asm volatile("vse32.v v4, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "memory");
                    asm volatile("vfadd.vv v2, v2, v4" ::  : "v2");
                    asm volatile("vfmacc.vv v3, v4, v5" ::  : "v3");
                }
            }
            asm volatile("vmv.s.x v4, zero" ::  : "v4");
            asm volatile("vfredusum.vs v4, v0, v4" ::  : "v4");
            asm volatile("vfmv.f.s %0, v4" : "=f"(d_gamma[c]));
            asm volatile("vmv.s.x v4, zero" ::  : "v4");
            asm volatile("vfredusum.vs v4, v1, v4" ::  : "v4");
            asm volatile("vfmv.f.s %0, v4" : "=f"(d_beta[c]));
            asm volatile("vmv.s.x v4, zero" ::  : "v4");
            asm volatile("vfredusum.vs v4, v2, v4" ::  : "v4");
            asm volatile("vfmv.f.s %0, v4" : "=f"(S1[c]));
            asm volatile("vmv.s.x v4, zero" ::  : "v4");
            asm volatile("vfredusum.vs v4, v3, v4" ::  : "v4");
            asm volatile("vfmv.f.s %0, v4" : "=f"(S2[c]));
            for (size_t k = c; k < c + channels; ++k) {
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            for (size_t p = 0; p < M; p += vl) {
                asm volatile("vle32.v v0, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v0", "memory");
                asm volatile("vle32.v v1, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "v1", "memory");
                asm volatile("vfmv.v.f v2, %0" :: "f"(S1[c]) : "v2");
                asm volatile("vfmacc.vf v2, %0, v0" :: "f"(S2[c]) : "v2");
                asm volatile("vfnmsac.vf v1, %0, v2" :: "f"((1.0f / M)) : "v1");
                asm volatile("vfmul.vf v1, v1, %0" :: "f"(inv[c]) : "v1");
                asm volatile("vse32.v v1, (%0)" :: "r"(&d_input[(p) / S][c][(p) % S]) : "memory");
            }
        }
    }
}
