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
            asm volatile("vmv.v.i v16, 0" ::  : "v16");
            asm volatile("vmv.v.i v17, 0" ::  : "v17");
            asm volatile("vmv.v.i v18, 0" ::  : "v18");
            asm volatile("vmv.v.i v19, 0" ::  : "v19");
            asm volatile("vmv.v.i v20, 0" ::  : "v20");
            asm volatile("vmv.v.i v21, 0" ::  : "v21");
            asm volatile("vmv.v.i v22, 0" ::  : "v22");
            asm volatile("vmv.v.i v23, 0" ::  : "v23");
            asm volatile("vmv.v.i v24, 0" ::  : "v24");
            asm volatile("vmv.v.i v25, 0" ::  : "v25");
            asm volatile("vmv.v.i v26, 0" ::  : "v26");
            asm volatile("vmv.v.i v27, 0" ::  : "v27");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 7 * vl <= end; p += 7 * vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p) / S][c][(p) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v0, v28, v29" ::  : "v0");
                    asm volatile("vfadd.vv v1, v1, v28" ::  : "v1");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "memory");
                    asm volatile("vfadd.vv v2, v2, v28" ::  : "v2");
                    asm volatile("vfmacc.vv v3, v28, v29" ::  : "v3");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v4, v28, v29" ::  : "v4");
                    asm volatile("vfadd.vv v5, v5, v28" ::  : "v5");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v6, v6, v28" ::  : "v6");
                    asm volatile("vfmacc.vv v7, v28, v29" ::  : "v7");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v8, v28, v29" ::  : "v8");
                    asm volatile("vfadd.vv v9, v9, v28" ::  : "v9");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v10, v10, v28" ::  : "v10");
                    asm volatile("vfmacc.vv v11, v28, v29" ::  : "v11");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v12, v28, v29" ::  : "v12");
                    asm volatile("vfadd.vv v13, v13, v28" ::  : "v13");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v14, v14, v28" ::  : "v14");
                    asm volatile("vfmacc.vv v15, v28, v29" ::  : "v15");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v16, v28, v29" ::  : "v16");
                    asm volatile("vfadd.vv v17, v17, v28" ::  : "v17");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v18, v18, v28" ::  : "v18");
                    asm volatile("vfmacc.vv v19, v28, v29" ::  : "v19");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v20, v28, v29" ::  : "v20");
                    asm volatile("vfadd.vv v21, v21, v28" ::  : "v21");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v22, v22, v28" ::  : "v22");
                    asm volatile("vfmacc.vv v23, v28, v29" ::  : "v23");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v24, v28, v29" ::  : "v24");
                    asm volatile("vfadd.vv v25, v25, v28" ::  : "v25");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "memory");
                    asm volatile("vfadd.vv v26, v26, v28" ::  : "v26");
                    asm volatile("vfmacc.vv v27, v28, v29" ::  : "v27");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&d_output[(p) / S][c][(p) % S]) : "v28", "memory");
                    asm volatile("vle32.v v29, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "v29", "memory");
                    asm volatile("vfmacc.vv v0, v28, v29" ::  : "v0");
                    asm volatile("vfadd.vv v1, v1, v28" ::  : "v1");
                    asm volatile("vfmul.vf v28, v28, %0" :: "f"(gamma[c]) : "v28");
                    asm volatile("vse32.v v28, (%0)" :: "r"(&dxnorm[(p) / S][c][(p) % S]) : "memory");
                    asm volatile("vfadd.vv v2, v2, v28" ::  : "v2");
                    asm volatile("vfmacc.vv v3, v28, v29" ::  : "v3");
                }
            }
            asm volatile("vmv.s.x v28, zero" ::  : "v28");
            asm volatile("vfredusum.vs v28, v0, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v4, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v8, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v12, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v16, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v20, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v24, v28" ::  : "v28");
            asm volatile("vfmv.f.s %0, v28" : "=f"(d_gamma[c]));
            asm volatile("vmv.s.x v28, zero" ::  : "v28");
            asm volatile("vfredusum.vs v28, v1, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v5, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v9, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v13, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v17, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v21, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v25, v28" ::  : "v28");
            asm volatile("vfmv.f.s %0, v28" : "=f"(d_beta[c]));
            asm volatile("vmv.s.x v28, zero" ::  : "v28");
            asm volatile("vfredusum.vs v28, v2, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v6, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v10, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v14, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v18, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v22, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v26, v28" ::  : "v28");
            asm volatile("vfmv.f.s %0, v28" : "=f"(S1[c]));
            asm volatile("vmv.s.x v28, zero" ::  : "v28");
            asm volatile("vfredusum.vs v28, v3, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v7, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v11, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v15, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v19, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v23, v28" ::  : "v28");
            asm volatile("vfredusum.vs v28, v27, v28" ::  : "v28");
            asm volatile("vfmv.f.s %0, v28" : "=f"(S2[c]));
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
