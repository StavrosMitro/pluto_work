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
    asm volatile("vsetvli %0, %1, e32, m4, ta, ma"
                 : "=r"(vl) : "r"((size_t)256) : "memory");
    const size_t channels = 1;
    for (size_t ct = 0; ct < C; ct += 32) {
        for (size_t c = ct; c < ct + 32; c += channels) {
            /* Keep the producer and consumer phases in the same Pluto channel tile. */
            asm volatile("vmv.v.i v0, 0" ::  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4", "v5", "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8", "v9", "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12", "v13", "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::  : "v16", "v17", "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::  : "v20", "v21", "v22", "v23");
            asm volatile("vmv.v.i v24, 0" ::  : "v24", "v25", "v26", "v27");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 7 * vl <= end; p += 7 * vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v0, v0, v28" ::  : "v0", "v1", "v2", "v3");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v4, v4, v28" ::  : "v4", "v5", "v6", "v7");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v8, v8, v28" ::  : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v12, v12, v28" ::  : "v12", "v13", "v14", "v15");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v16, v16, v28" ::  : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v20, v20, v28" ::  : "v20", "v21", "v22", "v23");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v24, v24, v28" ::  : "v24", "v25", "v26", "v27");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfadd.vv v0, v0, v28" ::  : "v0", "v1", "v2", "v3");
                }
            }
            asm volatile("vmv.s.x v28, zero" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile("vfmv.f.s %0, v28" : "=f"(sum[c]));
            for (size_t k = c; k < c + channels; ++k) {
                mean[k] = sum[k] * (1.0f / M);
                running_mean[k] = 0.9f * running_mean[k] + 0.1f * mean[k];
            }

            asm volatile("vmv.v.i v0, 0" ::  : "v0", "v1", "v2", "v3");
            asm volatile("vmv.v.i v4, 0" ::  : "v4", "v5", "v6", "v7");
            asm volatile("vmv.v.i v8, 0" ::  : "v8", "v9", "v10", "v11");
            asm volatile("vmv.v.i v12, 0" ::  : "v12", "v13", "v14", "v15");
            asm volatile("vmv.v.i v16, 0" ::  : "v16", "v17", "v18", "v19");
            asm volatile("vmv.v.i v20, 0" ::  : "v20", "v21", "v22", "v23");
            asm volatile("vmv.v.i v24, 0" ::  : "v24", "v25", "v26", "v27");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 7 * vl <= end; p += 7 * vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v0, v28, v28" ::  : "v0", "v1", "v2", "v3");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v4, v28, v28" ::  : "v4", "v5", "v6", "v7");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v8, v28, v28" ::  : "v8", "v9", "v10", "v11");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v12, v28, v28" ::  : "v12", "v13", "v14", "v15");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v16, v28, v28" ::  : "v16", "v17", "v18", "v19");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v20, v28, v28" ::  : "v20", "v21", "v22", "v23");
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v24, v28, v28" ::  : "v24", "v25", "v26", "v27");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v28, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v28", "v29", "v30", "v31", "memory");
                    asm volatile("vfsub.vf v28, v28, %0" :: "f"(mean[c]) : "v28", "v29", "v30", "v31");
                    asm volatile("vfmacc.vv v0, v28, v28" ::  : "v0", "v1", "v2", "v3");
                }
            }
            asm volatile("vmv.s.x v28, zero" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile(".insn i 0x13, 0, x0, x0, 0" ::  : "v28", "v29", "v30", "v31");
            asm volatile("vfmv.f.s %0, v28" : "=f"(sq[c]));
            for (size_t k = c; k < c + channels; ++k) {
                variance[k] = sq[k] * (1.0f / M);
                running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            for (size_t p = 0; p < M; p += vl) {
                asm volatile("vle32.v v0, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v0", "v1", "v2", "v3", "memory");
                asm volatile("vfsub.vf v0, v0, %0" :: "f"(mean[c]) : "v0", "v1", "v2", "v3");
                asm volatile("vfmul.vf v0, v0, %0" :: "f"(inv[c]) : "v0", "v1", "v2", "v3");
                asm volatile("vse32.v v0, (%0)" :: "r"(&x_norm[(p) / S][c][(p) % S]) : "memory");
                asm volatile("vfmv.v.f v4, %0" :: "f"(beta[c]) : "v4", "v5", "v6", "v7");
                asm volatile("vfmacc.vf v4, %0, v0" :: "f"(gamma[c]) : "v4", "v5", "v6", "v7");
                asm volatile("vse32.v v4, (%0)" :: "r"(&output[(p) / S][c][(p) % S]) : "memory");
            }
        }
    }
}
