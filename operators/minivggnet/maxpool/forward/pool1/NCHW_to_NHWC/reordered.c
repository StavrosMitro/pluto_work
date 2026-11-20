#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

void mp_pool1_nchw_to_nhwc_batch32(const float input[restrict 1048576],
                                   float output[restrict 262144], int indices[restrict 262144]) {
    int n;
    int c;
    int out_y;
    int out_x;
    int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
    register int lbv, ubv;
    for (t9 = 0; t9 <= 31; t9++) {
        for (t11 = 0; t11 <= 15; t11++) {
            for (t13 = 0; t13 <= 15; t13++) {
                lbv = 0;
                ubv = 31;
#pragma ivdep
#pragma vector always
                for (t15 = lbv; t15 <= ubv; t15++) {
                    output[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15];
                    ;
                    indices[8192 * t9 + 512 * t11 + 32 * t13 + t15] = 0;
                    ;
                    indices[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 1] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? 1
                             : indices[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                    output[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 1] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 1]
                             : output[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                    indices[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 32] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? 2
                             : indices[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                    output[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 32] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 32]
                             : output[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                    indices[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 33] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? 3
                             : indices[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                    output[8192 * t9 + 512 * t11 + 32 * t13 + t15] =
                        ((input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 33] >
                          output[8192 * t9 + 512 * t11 + 32 * t13 + t15])
                             ? input[32768 * t9 + 64 * t11 + 2 * t13 + 1024 * t15 + 33]
                             : output[8192 * t9 + 512 * t11 + 32 * t13 + t15]);
                    ;
                }
            }
        }
    }
}
