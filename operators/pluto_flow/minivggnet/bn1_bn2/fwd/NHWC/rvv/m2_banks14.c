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
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl) : "r"((size_t)32) : "memory");
    const size_t channels = vl;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::  : "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::  : "v16", "v17");
            asm volatile("vmv.v.i v18, 0" ::  : "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::  : "v20", "v21");
            asm volatile("vmv.v.i v22, 0" ::  : "v22", "v23");
            asm volatile("vmv.v.i v24, 0" ::  : "v24", "v25");
            asm volatile("vmv.v.i v26, 0" ::  : "v26", "v27");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 14 * 1 <= end; p += 14 * 1) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v0, v0, v28" ::  : "v0", "v1");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v2, v2, v28" ::  : "v2", "v3");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v4, v4, v28" ::  : "v4", "v5");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 3 * 1) / S][(p + 3 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v6, v6, v28" ::  : "v6", "v7");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 4 * 1) / S][(p + 4 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v8, v8, v28" ::  : "v8", "v9");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 5 * 1) / S][(p + 5 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v10, v10, v28" ::  : "v10", "v11");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 6 * 1) / S][(p + 6 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v12, v12, v28" ::  : "v12", "v13");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 7 * 1) / S][(p + 7 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v14, v14, v28" ::  : "v14", "v15");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 8 * 1) / S][(p + 8 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v16, v16, v28" ::  : "v16", "v17");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 9 * 1) / S][(p + 9 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v18, v18, v28" ::  : "v18", "v19");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 10 * 1) / S][(p + 10 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v20, v20, v28" ::  : "v20", "v21");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 11 * 1) / S][(p + 11 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v22, v22, v28" ::  : "v22", "v23");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 12 * 1) / S][(p + 12 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v24, v24, v28" ::  : "v24", "v25");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 13 * 1) / S][(p + 13 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v26, v26, v28" ::  : "v26", "v27");
                }
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfadd.vv v0, v0, v28" ::  : "v0", "v1");
                }
            }
            asm volatile("vfadd.vv v0, v0, v2" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v4" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v6" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v8" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v10" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v12" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v14" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v16" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v18" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v20" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v22" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v24" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v26" ::  : "v0", "v1");
            asm volatile("vse32.v v0, (%0)" :: "r"(&sum[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                mean[k] = sum[k] * (1.0f / M);
                running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];
            }

            asm volatile("vmv.v.i v0, 0" ::  : "v0", "v1");
            asm volatile("vmv.v.i v2, 0" ::  : "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4", "v5");
            asm volatile("vmv.v.i v6, 0" ::  : "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8", "v9");
            asm volatile("vmv.v.i v10, 0" ::  : "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12", "v13");
            asm volatile("vmv.v.i v14, 0" ::  : "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::  : "v16", "v17");
            asm volatile("vmv.v.i v18, 0" ::  : "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::  : "v20", "v21");
            asm volatile("vmv.v.i v22, 0" ::  : "v22", "v23");
            asm volatile("vmv.v.i v24, 0" ::  : "v24", "v25");
            asm volatile("vmv.v.i v26, 0" ::  : "v26", "v27");
            asm volatile("vle32.v v30, (%0)" :: "r"(&mean[c]) : "v30", "v31", "memory");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 14 * 1 <= end; p += 14 * 1) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v0, v28, v28" ::  : "v0", "v1");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v2, v28, v28" ::  : "v2", "v3");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v4, v28, v28" ::  : "v4", "v5");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 3 * 1) / S][(p + 3 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v6, v28, v28" ::  : "v6", "v7");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 4 * 1) / S][(p + 4 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v8, v28, v28" ::  : "v8", "v9");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 5 * 1) / S][(p + 5 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v10, v28, v28" ::  : "v10", "v11");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 6 * 1) / S][(p + 6 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v12, v28, v28" ::  : "v12", "v13");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 7 * 1) / S][(p + 7 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v14, v28, v28" ::  : "v14", "v15");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 8 * 1) / S][(p + 8 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v16, v28, v28" ::  : "v16", "v17");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 9 * 1) / S][(p + 9 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v18, v28, v28" ::  : "v18", "v19");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 10 * 1) / S][(p + 10 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v20, v28, v28" ::  : "v20", "v21");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 11 * 1) / S][(p + 11 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v22, v28, v28" ::  : "v22", "v23");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 12 * 1) / S][(p + 12 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v24, v28, v28" ::  : "v24", "v25");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 13 * 1) / S][(p + 13 * 1) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v26, v28, v28" ::  : "v26", "v27");
                }
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v28", "v29", "memory");
                    asm volatile("vfsub.vv v28, v28, v30" ::  : "v28", "v29");
                    asm volatile("vfmacc.vv v0, v28, v28" ::  : "v0", "v1");
                }
            }
            asm volatile("vfadd.vv v0, v0, v2" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v4" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v6" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v8" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v10" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v12" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v14" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v16" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v18" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v20" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v22" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v24" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v26" ::  : "v0", "v1");
            asm volatile("vse32.v v0, (%0)" :: "r"(&sq[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                variance[k] = sq[k] * (1.0f / M);
                running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            asm volatile("vle32.v v0, (%0)" :: "r"(&mean[c]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&inv[c]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(&gamma[c]) : "v4", "v5", "memory");
            asm volatile("vle32.v v6, (%0)" :: "r"(&beta[c]) : "v6", "v7", "memory");
            for (size_t p = 0; p < M; p += 1) {
                asm volatile("vle32.v v8, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v8", "v9", "memory");
                asm volatile("vfsub.vv v8, v8, v0" ::  : "v8", "v9");
                asm volatile("vfmul.vv v8, v8, v2" ::  : "v8", "v9");
                asm volatile("vse32.v v8, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "memory");
                asm volatile("vfmadd.vv v8, v4, v6" ::  : "v8", "v9");
                asm volatile("vse32.v v8, (%0)" :: "r"(&output[(p) / S][(p) % S][c]) : "memory");
            }
        }
    }
}
