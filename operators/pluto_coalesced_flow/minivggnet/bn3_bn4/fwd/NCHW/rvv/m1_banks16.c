#include <stddef.h>
#include <math.h>

#define N 32
#define C 64
#define S 256
#define M (N * S)

void kernel(const float input[restrict N][C][S], float output[restrict N][C][S], float x_norm[restrict N][C][S],
            const float gamma[restrict C], const float beta[restrict C],
            float mean[restrict C], float variance[restrict C],
            float running_mean[restrict C], float running_var[restrict C],
            float sum[restrict C], float sq[restrict C], float inv[restrict C])
{
    size_t vl;
    asm volatile("vsetvli %0, %1, e32, m1, ta, ma"
                 : "=r"(vl) : "r"((size_t)256) : "memory");
    const size_t channels = 1;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            asm volatile("vmv.v.i v1, 0" ::  : "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2");
            asm volatile("vmv.v.i v3, 0" ::  : "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4");
            asm volatile("vmv.v.i v5, 0" ::  : "v5");
            asm volatile("vmv.v.i v6, 0" ::  : "v6");
            asm volatile("vmv.v.i v7, 0" ::  : "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8");
            asm volatile("vmv.v.i v9, 0" ::  : "v9");
            asm volatile("vmv.v.i v10, 0" ::  : "v10");
            asm volatile("vmv.v.i v11, 0" ::  : "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12");
            asm volatile("vmv.v.i v13, 0" ::  : "v13");
            asm volatile("vmv.v.i v14, 0" ::  : "v14");
            asm volatile("vmv.v.i v15, 0" ::  : "v15");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 16 * vl <= end; p += 16 * vl) {
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v0, v0, v16" ::  : "v0");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v1, v1, v16" ::  : "v1");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v2, v2, v16" ::  : "v2");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v3, v3, v16" ::  : "v3");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v4, v4, v16" ::  : "v4");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v5, v5, v16" ::  : "v5");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v6, v6, v16" ::  : "v6");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 7 * vl) / S][c][(p + 7 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v7, v7, v16" ::  : "v7");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 8 * vl) / S][c][(p + 8 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v8, v8, v16" ::  : "v8");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 9 * vl) / S][c][(p + 9 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v9, v9, v16" ::  : "v9");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 10 * vl) / S][c][(p + 10 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v10, v10, v16" ::  : "v10");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 11 * vl) / S][c][(p + 11 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v11, v11, v16" ::  : "v11");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 12 * vl) / S][c][(p + 12 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v12, v12, v16" ::  : "v12");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 13 * vl) / S][c][(p + 13 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v13, v13, v16" ::  : "v13");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 14 * vl) / S][c][(p + 14 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v14, v14, v16" ::  : "v14");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 15 * vl) / S][c][(p + 15 * vl) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v15, v15, v16" ::  : "v15");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v16", "memory");
                    asm volatile("vfadd.vv v0, v0, v16" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v16, zero" ::  : "v16");
            asm volatile("vfredusum.vs v16, v0, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v1, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v2, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v3, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v4, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v5, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v6, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v7, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v8, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v9, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v10, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v11, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v12, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v13, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v14, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v15, v16" ::  : "v16");
            asm volatile("vfmv.f.s %0, v16" : "=f"(sum[c]));
            for (size_t k = c; k < c + channels; ++k) {
                mean[k] = sum[k] * (1.0f / M);
                running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];
            }

            asm volatile("vmv.v.i v0, 0" ::  : "v0");
            asm volatile("vmv.v.i v1, 0" ::  : "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2");
            asm volatile("vmv.v.i v3, 0" ::  : "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4");
            asm volatile("vmv.v.i v5, 0" ::  : "v5");
            asm volatile("vmv.v.i v6, 0" ::  : "v6");
            asm volatile("vmv.v.i v7, 0" ::  : "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8");
            asm volatile("vmv.v.i v9, 0" ::  : "v9");
            asm volatile("vmv.v.i v10, 0" ::  : "v10");
            asm volatile("vmv.v.i v11, 0" ::  : "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12");
            asm volatile("vmv.v.i v13, 0" ::  : "v13");
            asm volatile("vmv.v.i v14, 0" ::  : "v14");
            asm volatile("vmv.v.i v15, 0" ::  : "v15");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 16 * vl <= end; p += 16 * vl) {
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v0, v16, v16" ::  : "v0");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v1, v16, v16" ::  : "v1");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v2, v16, v16" ::  : "v2");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v3, v16, v16" ::  : "v3");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v4, v16, v16" ::  : "v4");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v5, v16, v16" ::  : "v5");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v6, v16, v16" ::  : "v6");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 7 * vl) / S][c][(p + 7 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v7, v16, v16" ::  : "v7");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 8 * vl) / S][c][(p + 8 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v8, v16, v16" ::  : "v8");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 9 * vl) / S][c][(p + 9 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v9, v16, v16" ::  : "v9");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 10 * vl) / S][c][(p + 10 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v10, v16, v16" ::  : "v10");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 11 * vl) / S][c][(p + 11 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v11, v16, v16" ::  : "v11");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 12 * vl) / S][c][(p + 12 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v12, v16, v16" ::  : "v12");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 13 * vl) / S][c][(p + 13 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v13, v16, v16" ::  : "v13");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 14 * vl) / S][c][(p + 14 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v14, v16, v16" ::  : "v14");
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p + 15 * vl) / S][c][(p + 15 * vl) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v15, v16, v16" ::  : "v15");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v16, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v16", "memory");
                    asm volatile("vfsub.vf v16, v16, %0" :: "f"(mean[c]) : "v16");
                    asm volatile("vfmacc.vv v0, v16, v16" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v16, zero" ::  : "v16");
            asm volatile("vfredusum.vs v16, v0, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v1, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v2, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v3, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v4, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v5, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v6, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v7, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v8, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v9, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v10, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v11, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v12, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v13, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v14, v16" ::  : "v16");
            asm volatile("vfredusum.vs v16, v15, v16" ::  : "v16");
            asm volatile("vfmv.f.s %0, v16" : "=f"(sq[c]));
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
