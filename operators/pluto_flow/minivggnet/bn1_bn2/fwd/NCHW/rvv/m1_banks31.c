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
            asm volatile("vmv.v.i v28, 0" ::  : "v28");
            asm volatile("vmv.v.i v29, 0" ::  : "v29");
            asm volatile("vmv.v.i v30, 0" ::  : "v30");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 31 * vl <= end; p += 31 * vl) {
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v0, v0, v31" ::  : "v0");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v1, v1, v31" ::  : "v1");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v2, v2, v31" ::  : "v2");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v3, v3, v31" ::  : "v3");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v4, v4, v31" ::  : "v4");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v5, v5, v31" ::  : "v5");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v6, v6, v31" ::  : "v6");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 7 * vl) / S][c][(p + 7 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v7, v7, v31" ::  : "v7");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 8 * vl) / S][c][(p + 8 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v8, v8, v31" ::  : "v8");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 9 * vl) / S][c][(p + 9 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v9, v9, v31" ::  : "v9");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 10 * vl) / S][c][(p + 10 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v10, v10, v31" ::  : "v10");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 11 * vl) / S][c][(p + 11 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v11, v11, v31" ::  : "v11");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 12 * vl) / S][c][(p + 12 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v12, v12, v31" ::  : "v12");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 13 * vl) / S][c][(p + 13 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v13, v13, v31" ::  : "v13");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 14 * vl) / S][c][(p + 14 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v14, v14, v31" ::  : "v14");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 15 * vl) / S][c][(p + 15 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v15, v15, v31" ::  : "v15");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 16 * vl) / S][c][(p + 16 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v16, v16, v31" ::  : "v16");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 17 * vl) / S][c][(p + 17 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v17, v17, v31" ::  : "v17");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 18 * vl) / S][c][(p + 18 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v18, v18, v31" ::  : "v18");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 19 * vl) / S][c][(p + 19 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v19, v19, v31" ::  : "v19");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 20 * vl) / S][c][(p + 20 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v20, v20, v31" ::  : "v20");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 21 * vl) / S][c][(p + 21 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v21, v21, v31" ::  : "v21");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 22 * vl) / S][c][(p + 22 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v22, v22, v31" ::  : "v22");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 23 * vl) / S][c][(p + 23 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v23, v23, v31" ::  : "v23");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 24 * vl) / S][c][(p + 24 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v24, v24, v31" ::  : "v24");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 25 * vl) / S][c][(p + 25 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v25, v25, v31" ::  : "v25");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 26 * vl) / S][c][(p + 26 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v26, v26, v31" ::  : "v26");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 27 * vl) / S][c][(p + 27 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v27, v27, v31" ::  : "v27");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 28 * vl) / S][c][(p + 28 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v28, v28, v31" ::  : "v28");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 29 * vl) / S][c][(p + 29 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v29, v29, v31" ::  : "v29");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 30 * vl) / S][c][(p + 30 * vl) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v30, v30, v31" ::  : "v30");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v31", "memory");
                    asm volatile("vfadd.vv v0, v0, v31" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v31, zero" ::  : "v31");
            asm volatile("vfredusum.vs v31, v0, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v1, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v2, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v3, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v4, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v5, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v6, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v7, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v8, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v9, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v10, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v11, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v12, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v13, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v14, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v15, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v16, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v17, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v18, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v19, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v20, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v21, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v22, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v23, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v24, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v25, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v26, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v27, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v28, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v29, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v30, v31" ::  : "v31");
            asm volatile("vfmv.f.s %0, v31" : "=f"(sum[c]));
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
            asm volatile("vmv.v.i v28, 0" ::  : "v28");
            asm volatile("vmv.v.i v29, 0" ::  : "v29");
            asm volatile("vmv.v.i v30, 0" ::  : "v30");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 31 * vl <= end; p += 31 * vl) {
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v0, v31, v31" ::  : "v0");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 1 * vl) / S][c][(p + 1 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v1, v31, v31" ::  : "v1");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 2 * vl) / S][c][(p + 2 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v2, v31, v31" ::  : "v2");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 3 * vl) / S][c][(p + 3 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v3, v31, v31" ::  : "v3");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 4 * vl) / S][c][(p + 4 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v4, v31, v31" ::  : "v4");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 5 * vl) / S][c][(p + 5 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v5, v31, v31" ::  : "v5");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 6 * vl) / S][c][(p + 6 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v6, v31, v31" ::  : "v6");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 7 * vl) / S][c][(p + 7 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v7, v31, v31" ::  : "v7");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 8 * vl) / S][c][(p + 8 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v8, v31, v31" ::  : "v8");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 9 * vl) / S][c][(p + 9 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v9, v31, v31" ::  : "v9");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 10 * vl) / S][c][(p + 10 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v10, v31, v31" ::  : "v10");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 11 * vl) / S][c][(p + 11 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v11, v31, v31" ::  : "v11");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 12 * vl) / S][c][(p + 12 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v12, v31, v31" ::  : "v12");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 13 * vl) / S][c][(p + 13 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v13, v31, v31" ::  : "v13");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 14 * vl) / S][c][(p + 14 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v14, v31, v31" ::  : "v14");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 15 * vl) / S][c][(p + 15 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v15, v31, v31" ::  : "v15");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 16 * vl) / S][c][(p + 16 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v16, v31, v31" ::  : "v16");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 17 * vl) / S][c][(p + 17 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v17, v31, v31" ::  : "v17");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 18 * vl) / S][c][(p + 18 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v18, v31, v31" ::  : "v18");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 19 * vl) / S][c][(p + 19 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v19, v31, v31" ::  : "v19");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 20 * vl) / S][c][(p + 20 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v20, v31, v31" ::  : "v20");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 21 * vl) / S][c][(p + 21 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v21, v31, v31" ::  : "v21");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 22 * vl) / S][c][(p + 22 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v22, v31, v31" ::  : "v22");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 23 * vl) / S][c][(p + 23 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v23, v31, v31" ::  : "v23");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 24 * vl) / S][c][(p + 24 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v24, v31, v31" ::  : "v24");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 25 * vl) / S][c][(p + 25 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v25, v31, v31" ::  : "v25");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 26 * vl) / S][c][(p + 26 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v26, v31, v31" ::  : "v26");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 27 * vl) / S][c][(p + 27 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v27, v31, v31" ::  : "v27");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 28 * vl) / S][c][(p + 28 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v28, v31, v31" ::  : "v28");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 29 * vl) / S][c][(p + 29 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v29, v31, v31" ::  : "v29");
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p + 30 * vl) / S][c][(p + 30 * vl) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v30, v31, v31" ::  : "v30");
                }
                for (; p < end; p += vl) {
                    asm volatile("vle32.v v31, (%0)" :: "r"(&input[(p) / S][c][(p) % S]) : "v31", "memory");
                    asm volatile("vfsub.vf v31, v31, %0" :: "f"(mean[c]) : "v31");
                    asm volatile("vfmacc.vv v0, v31, v31" ::  : "v0");
                }
            }
            asm volatile("vmv.s.x v31, zero" ::  : "v31");
            asm volatile("vfredusum.vs v31, v0, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v1, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v2, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v3, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v4, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v5, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v6, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v7, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v8, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v9, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v10, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v11, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v12, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v13, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v14, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v15, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v16, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v17, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v18, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v19, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v20, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v21, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v22, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v23, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v24, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v25, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v26, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v27, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v28, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v29, v31" ::  : "v31");
            asm volatile("vfredusum.vs v31, v30, v31" ::  : "v31");
            asm volatile("vfmv.f.s %0, v31" : "=f"(sq[c]));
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
