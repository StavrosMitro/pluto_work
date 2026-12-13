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
    asm volatile("vsetvli %0, %1, e32, m2, ta, ma"
                 : "=r"(vl) : "r"((size_t)1024) : "memory");
    const size_t channels = 1;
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
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 3 * vl <= end; p += 3 * vl) {
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p) / S][c][(p) % S]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v0, v24, v26" ::  : "v0", "v1");
                    asm volatile("vfadd.vv v2, v2, v24" ::  : "v2", "v3");
                    asm volatile("vfmul.vf v24, v24, %0" :: "f"(gamma[c]) : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "memory");
                    asm volatile("vfadd.vv v4, v4, v24" ::  : "v4", "v5");
                    asm volatile("vfmacc.vv v6, v24, v26" ::  : "v6", "v7");
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v8, v24, v26" ::  : "v8", "v9");
                    asm volatile("vfadd.vv v10, v10, v24" ::  : "v10", "v11");
                    asm volatile("vfmul.vf v24, v24, %0" :: "f"(gamma[c]) : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v12, v12, v24" ::  : "v12", "v13");
                    asm volatile("vfmacc.vv v14, v24, v26" ::  : "v14", "v15");
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v16, v24, v26" ::  : "v16", "v17");
                    asm volatile("vfadd.vv v18, v18, v24" ::  : "v18", "v19");
                    asm volatile("vfmul.vf v24, v24, %0" :: "f"(gamma[c]) : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v20, v20, v24" ::  : "v20", "v21");
                    asm volatile("vfmacc.vv v22, v24, v26" ::  : "v22", "v23");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v24, (%0)" :: "r"(&d_output[(p) / S][c][(p) % S]) : "v24", "v25", "memory");
                    asm volatile("vle32.v v26, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v26", "v27", "memory");
                    asm volatile("vfmacc.vv v0, v24, v26" ::  : "v0", "v1");
                    asm volatile("vfadd.vv v2, v2, v24" ::  : "v2", "v3");
                    asm volatile("vfmul.vf v24, v24, %0" :: "f"(gamma[c]) : "v24", "v25");
                    asm volatile("vse32.v v24, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "memory");
                    asm volatile("vfadd.vv v4, v4, v24" ::  : "v4", "v5");
                    asm volatile("vfmacc.vv v6, v24, v26" ::  : "v6", "v7");
                }
            }
            asm volatile("vmv.s.x v24, zero" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v0, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v8, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v16, v24" ::  : "v24", "v25");
            asm volatile("vfmv.f.s %0, v24" : "=f"(d_gamma[c]));
            asm volatile("vmv.s.x v24, zero" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v2, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v10, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v18, v24" ::  : "v24", "v25");
            asm volatile("vfmv.f.s %0, v24" : "=f"(d_beta[c]));
            asm volatile("vmv.s.x v24, zero" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v4, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v12, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v20, v24" ::  : "v24", "v25");
            asm volatile("vfmv.f.s %0, v24" : "=f"(S1[c]));
            asm volatile("vmv.s.x v24, zero" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v6, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v14, v24" ::  : "v24", "v25");
            asm volatile("vfredusum.vs v24, v22, v24" ::  : "v24", "v25");
            asm volatile("vfmv.f.s %0, v24" : "=f"(S2[c]));
            for (size_t k = c; k < c + channels; ++k) {
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            for (size_t p = 0; p < M; p += vl) {
                asm volatile("vle32.v v0, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v0", "v1", "memory");
                asm volatile("vle32.v v2, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "v2", "v3", "memory");
                asm volatile("vfmv.v.f v4, %0" :: "f"(S1[c]) : "v4", "v5");
                asm volatile("vfmacc.vf v4, %0, v0" :: "f"(S2[c]) : "v4", "v5");
                asm volatile("vfnmsac.vf v2, %0, v4" :: "f"((1.0f / M)) : "v2", "v3");
                asm volatile("vfmul.vf v2, v2, %0" :: "f"(inv[c]) : "v2", "v3");
                asm volatile("vse32.v v2, (%0)" :: "r"(&d_input[(p) / S][c][(p) % S]) : "memory");
            }
        }
    }
}
