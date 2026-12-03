#include <stddef.h>
#include <math.h>

#define N 32
#define C 32
#define S 1024
#define M (N * S)

void kernel(const float d_output[restrict N][S][C], const float x_norm[restrict N][S][C],
            const float gamma[restrict C], const float variance[restrict C],
            float dxnorm[restrict N][S][C], float d_gamma[restrict C], float d_beta[restrict C],
            float S1[restrict C], float S2[restrict C], float d_input[restrict N][S][C],
            float inv[restrict C])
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
            asm volatile("vle32.v v28, (%0)" :: "r"(&gamma[c]) : "v28", "v29", "memory");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 3 * 1 <= end; p += 3 * 1) {
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p) / S][(p) % S][c]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v0, v24, v26" ::  : "v0", "v1");
                    asm volatile("vfadd.vv v2, v2, v24" ::  : "v2", "v3");
                    asm volatile("vfmul.vv v24, v24, v28" ::  : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p) / S][(p) % S][c]) : "memory");
                    asm volatile("vfadd.vv v4, v4, v24" ::  : "v4", "v5");
                    asm volatile("vfmacc.vv v6, v24, v26" ::  : "v6", "v7");
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v8, v24, v26" ::  : "v8", "v9");
                    asm volatile("vfadd.vv v10, v10, v24" ::  : "v10", "v11");
                    asm volatile("vfmul.vv v24, v24, v28" ::  : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "memory");
                    asm volatile("vfadd.vv v12, v12, v24" ::  : "v12", "v13");
                    asm volatile("vfmacc.vv v14, v24, v26" ::  : "v14", "v15");
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v16, v24, v26" ::  : "v16", "v17");
                    asm volatile("vfadd.vv v18, v18, v24" ::  : "v18", "v19");
                    asm volatile("vfmul.vv v24, v24, v28" ::  : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "memory");
                    asm volatile("vfadd.vv v20, v20, v24" ::  : "v20", "v21");
                    asm volatile("vfmacc.vv v22, v24, v26" ::  : "v22", "v23");
                }
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p) / S][(p) % S][c]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v0, v24, v26" ::  : "v0", "v1");
                    asm volatile("vfadd.vv v2, v2, v24" ::  : "v2", "v3");
                    asm volatile("vfmul.vv v24, v24, v28" ::  : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p) / S][(p) % S][c]) : "memory");
                    asm volatile("vfadd.vv v4, v4, v24" ::  : "v4", "v5");
                    asm volatile("vfmacc.vv v6, v24, v26" ::  : "v6", "v7");
                }
            }
            asm volatile("vfadd.vv v0, v0, v8" ::  : "v0", "v1");
            asm volatile("vfadd.vv v0, v0, v16" ::  : "v0", "v1");
            asm volatile("vse32.v v0, (%0)" :: "r"(&d_gamma[c]) : "memory");
            asm volatile("vfadd.vv v2, v2, v10" ::  : "v2", "v3");
            asm volatile("vfadd.vv v2, v2, v18" ::  : "v2", "v3");
            asm volatile("vse32.v v2, (%0)" :: "r"(&d_beta[c]) : "memory");
            asm volatile("vfadd.vv v4, v4, v12" ::  : "v4", "v5");
            asm volatile("vfadd.vv v4, v4, v20" ::  : "v4", "v5");
            asm volatile("vse32.v v4, (%0)" :: "r"(&S1[c]) : "memory");
            asm volatile("vfadd.vv v6, v6, v14" ::  : "v6", "v7");
            asm volatile("vfadd.vv v6, v6, v22" ::  : "v6", "v7");
            asm volatile("vse32.v v6, (%0)" :: "r"(&S2[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            asm volatile("vle32.v v0, (%0)" :: "r"(&S1[c]) : "v0", "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&S2[c]) : "v2", "v3", "memory");
            asm volatile("vle32.v v4, (%0)" :: "r"(&inv[c]) : "v4", "v5", "memory");
            for (size_t p = 0; p < M; p += 1) {
                asm volatile("vle32.v v6, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "v6", "v7", "memory");
                asm volatile("vle32.v v8, (%0)" :: "r"(&dxnorm[(p) / S][(p) % S][c]) : "v8", "v9", "memory");
                asm volatile("vfmadd.vv v6, v2, v0" ::  : "v6", "v7");
                asm volatile("vfnmsac.vf v8, %0, v6" :: "f"((1.0f / M)) : "v8", "v9");
                asm volatile("vfmul.vv v8, v8, v4" ::  : "v8", "v9");
                asm volatile("vse32.v v8, (%0)" :: "r"(&d_input[(p) / S][(p) % S][c]) : "memory");
            }
        }
    }
}
