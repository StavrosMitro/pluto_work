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
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 30 * 1 <= end; p += 30 * 1) {
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v0, v0, v30" ::  : "v0");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v1, v1, v30" ::  : "v1");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v2, v2, v30" ::  : "v2");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 3 * 1) / S][(p + 3 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v3, v3, v30" ::  : "v3");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 4 * 1) / S][(p + 4 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v4, v4, v30" ::  : "v4");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 5 * 1) / S][(p + 5 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v5, v5, v30" ::  : "v5");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 6 * 1) / S][(p + 6 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v6, v6, v30" ::  : "v6");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 7 * 1) / S][(p + 7 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v7, v7, v30" ::  : "v7");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 8 * 1) / S][(p + 8 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v8, v8, v30" ::  : "v8");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 9 * 1) / S][(p + 9 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v9, v9, v30" ::  : "v9");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 10 * 1) / S][(p + 10 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v10, v10, v30" ::  : "v10");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 11 * 1) / S][(p + 11 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v11, v11, v30" ::  : "v11");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 12 * 1) / S][(p + 12 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v12, v12, v30" ::  : "v12");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 13 * 1) / S][(p + 13 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v13, v13, v30" ::  : "v13");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 14 * 1) / S][(p + 14 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v14, v14, v30" ::  : "v14");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 15 * 1) / S][(p + 15 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v15, v15, v30" ::  : "v15");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 16 * 1) / S][(p + 16 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v16, v16, v30" ::  : "v16");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 17 * 1) / S][(p + 17 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v17, v17, v30" ::  : "v17");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 18 * 1) / S][(p + 18 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v18, v18, v30" ::  : "v18");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 19 * 1) / S][(p + 19 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v19, v19, v30" ::  : "v19");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 20 * 1) / S][(p + 20 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v20, v20, v30" ::  : "v20");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 21 * 1) / S][(p + 21 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v21, v21, v30" ::  : "v21");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 22 * 1) / S][(p + 22 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v22, v22, v30" ::  : "v22");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 23 * 1) / S][(p + 23 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v23, v23, v30" ::  : "v23");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 24 * 1) / S][(p + 24 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v24, v24, v30" ::  : "v24");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 25 * 1) / S][(p + 25 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v25, v25, v30" ::  : "v25");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 26 * 1) / S][(p + 26 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v26, v26, v30" ::  : "v26");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 27 * 1) / S][(p + 27 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v27, v27, v30" ::  : "v27");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 28 * 1) / S][(p + 28 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v28, v28, v30" ::  : "v28");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 29 * 1) / S][(p + 29 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v29, v29, v30" ::  : "v29");
                }
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v30", "memory");
                    asm volatile("vfadd.vv v0, v0, v30" ::  : "v0");
                }
            }
            asm volatile("vfadd.vv v0, v0, v1" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v2" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v3" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v4" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v5" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v6" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v7" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v8" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v9" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v10" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v11" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v12" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v13" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v14" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v15" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v16" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v17" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v18" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v19" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v20" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v21" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v22" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v23" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v24" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v25" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v26" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v27" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v28" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v29" ::  : "v0");
            asm volatile("vse32.v v0, (%0)" :: "r"(&sum[c]) : "memory");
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
            asm volatile("vle32.v v31, (%0)" :: "r"(&mean[c]) : "v31", "memory");
            for (size_t tile = 0; tile < M; tile += 8 * S) {
                const size_t end = tile + 8 * S;
                size_t p = tile;
                for (; p + 30 * 1 <= end; p += 30 * 1) {
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v0, v30, v30" ::  : "v0");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 1 * 1) / S][(p + 1 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v1, v30, v30" ::  : "v1");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 2 * 1) / S][(p + 2 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v2, v30, v30" ::  : "v2");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 3 * 1) / S][(p + 3 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v3, v30, v30" ::  : "v3");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 4 * 1) / S][(p + 4 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v4, v30, v30" ::  : "v4");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 5 * 1) / S][(p + 5 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v5, v30, v30" ::  : "v5");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 6 * 1) / S][(p + 6 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v6, v30, v30" ::  : "v6");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 7 * 1) / S][(p + 7 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v7, v30, v30" ::  : "v7");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 8 * 1) / S][(p + 8 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v8, v30, v30" ::  : "v8");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 9 * 1) / S][(p + 9 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v9, v30, v30" ::  : "v9");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 10 * 1) / S][(p + 10 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v10, v30, v30" ::  : "v10");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 11 * 1) / S][(p + 11 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v11, v30, v30" ::  : "v11");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 12 * 1) / S][(p + 12 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v12, v30, v30" ::  : "v12");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 13 * 1) / S][(p + 13 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v13, v30, v30" ::  : "v13");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 14 * 1) / S][(p + 14 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v14, v30, v30" ::  : "v14");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 15 * 1) / S][(p + 15 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v15, v30, v30" ::  : "v15");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 16 * 1) / S][(p + 16 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v16, v30, v30" ::  : "v16");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 17 * 1) / S][(p + 17 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v17, v30, v30" ::  : "v17");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 18 * 1) / S][(p + 18 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v18, v30, v30" ::  : "v18");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 19 * 1) / S][(p + 19 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v19, v30, v30" ::  : "v19");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 20 * 1) / S][(p + 20 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v20, v30, v30" ::  : "v20");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 21 * 1) / S][(p + 21 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v21, v30, v30" ::  : "v21");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 22 * 1) / S][(p + 22 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v22, v30, v30" ::  : "v22");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 23 * 1) / S][(p + 23 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v23, v30, v30" ::  : "v23");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 24 * 1) / S][(p + 24 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v24, v30, v30" ::  : "v24");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 25 * 1) / S][(p + 25 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v25, v30, v30" ::  : "v25");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 26 * 1) / S][(p + 26 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v26, v30, v30" ::  : "v26");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 27 * 1) / S][(p + 27 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v27, v30, v30" ::  : "v27");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 28 * 1) / S][(p + 28 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v28, v30, v30" ::  : "v28");
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p + 29 * 1) / S][(p + 29 * 1) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v29, v30, v30" ::  : "v29");
                }
                for (; p < end; p += 1) {
                    asm volatile("vle32.v v30, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v30", "memory");
                    asm volatile("vfsub.vv v30, v30, v31" ::  : "v30");
                    asm volatile("vfmacc.vv v0, v30, v30" ::  : "v0");
                }
            }
            asm volatile("vfadd.vv v0, v0, v1" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v2" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v3" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v4" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v5" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v6" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v7" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v8" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v9" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v10" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v11" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v12" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v13" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v14" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v15" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v16" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v17" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v18" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v19" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v20" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v21" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v22" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v23" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v24" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v25" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v26" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v27" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v28" ::  : "v0");
            asm volatile("vfadd.vv v0, v0, v29" ::  : "v0");
            asm volatile("vse32.v v0, (%0)" :: "r"(&sq[c]) : "memory");
            for (size_t k = c; k < c + channels; ++k) {
                variance[k] = sq[k] * (1.0f / M);
                running_var[k] = 0.9f * running_var[k] + 0.1f * (variance[k] * ((float)M / (M - 1)));
                float scale = variance[k] + 1.0e-5f;
                asm volatile("fsqrt.s %0, %0" : "+f"(scale));
                scale = 1.0f / scale;
                inv[k] = scale;
            }

            asm volatile("vle32.v v0, (%0)" :: "r"(&mean[c]) : "v0", "memory");
            asm volatile("vle32.v v1, (%0)" :: "r"(&inv[c]) : "v1", "memory");
            asm volatile("vle32.v v2, (%0)" :: "r"(&gamma[c]) : "v2", "memory");
            asm volatile("vle32.v v3, (%0)" :: "r"(&beta[c]) : "v3", "memory");
            for (size_t p = 0; p < M; p += 1) {
                asm volatile("vle32.v v4, (%0)" :: "r"(&input[(p) / S][(p) % S][c]) : "v4", "memory");
                asm volatile("vfsub.vv v4, v4, v0" ::  : "v4");
                asm volatile("vfmul.vv v4, v4, v1" ::  : "v4");
                asm volatile("vse32.v v4, (%0)" :: "r"(&x_norm[(p) / S][(p) % S][c]) : "memory");
                asm volatile("vfmadd.vv v4, v2, v3" ::  : "v4");
                asm volatile("vse32.v v4, (%0)" :: "r"(&output[(p) / S][(p) % S][c]) : "memory");
            }
        }
    }
}
