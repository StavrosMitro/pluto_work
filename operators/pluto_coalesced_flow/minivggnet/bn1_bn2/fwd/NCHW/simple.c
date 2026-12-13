/* Hand-tuned BatchNorm baseline. Schedule SHA-256: 617d304fe6429e878bae6c8f6af620983f7ca6526205677b73215f1a65bf3c52 */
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
            float sum_c;
            asm volatile("vfmv.f.s %0, v1" : "=f"(sum_c));
            sum[c] = sum_c;
            const float mean_c = sum_c * (1.0f / M);
            mean[c] = mean_c;
            running_mean[c] = 0.9f * running_mean[c] + 0.1f * mean_c;

            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v1, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v1", "memory");
                    asm volatile("vfsub.vf v1, v1, %0" :: "f"(mean_c) : "v1");
                    asm volatile("vfmacc.vv v0, v1, v1" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v1, zero" ::  : "v1");
            asm volatile("vfredusum.vs v1, v0, v1" ::  : "v1");
            float sq_c;
            asm volatile("vfmv.f.s %0, v1" : "=f"(sq_c));
            sq[c] = sq_c;
            const float variance_c = sq_c * (1.0f / M);
            variance[c] = variance_c;
            running_var[c] = 0.9f * running_var[c] + 0.1f * (variance_c * ((float)M / (M - 1)));
            float scale = variance_c + 1.0e-5f;
            asm volatile("fsqrt.s %0, %0" : "+f"(scale));
            const float inv_c = 1.0f / scale;
            inv[c] = inv_c;

            const float gamma_c = gamma[c], beta_c = beta[c];
            asm volatile("vfmv.v.f v2, %0" :: "f"(beta_c) : "v2");
            for (size_t p = 0; p < M; p += vl) {
                asm volatile("vle32.v v0, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v0", "memory");
                asm volatile("vfsub.vf v0, v0, %0" :: "f"(mean_c) : "v0");
                asm volatile("vfmul.vf v0, v0, %0" :: "f"(inv_c) : "v0");
                asm volatile("vse32.v v0, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "memory");
                asm volatile("vmv.v.v v1, v2" ::: "v1");
                asm volatile("vfmacc.vf v1, %0, v0" :: "f"(gamma_c) : "v1");
                asm volatile("vse32.v v1, (%0)" :: "r"(&output[(p) / S][c][(p) % S]) : "memory");
            }
        }
    }
}
