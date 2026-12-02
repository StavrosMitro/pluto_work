#include <math.h>
#define ceild(n, d) (((n) < 0) ? -((-(n)) / (d)) : ((n) + (d) - 1) / (d))
#define floord(n, d) (((n) < 0) ? -((-(n) + (d) - 1) / (d)) : (n) / (d))
#define max(x, y) ((x) > (y) ? (x) : (y))
#define min(x, y) ((x) < (y) ? (x) : (y))

void mp_pool2_nchw_to_nhwc_batch32(const float input[restrict 524288],
                                   float output[restrict 131072], int indices[restrict 131072]) {
    int n;
    int c;
    int out_y;
    int out_x;
    int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16;
    register int lbv, ubv;
    for (t9 = 0; t9 <= 31; t9++) {
        for (t11 = 0; t11 <= 7; t11++) {
            for (t13 = 0; t13 <= 7; t13++) {
                lbv = 0;
                ubv = 63;
#pragma ivdep
#pragma vector always
                for (t15 = lbv; t15 <= ubv; t15++) {
                    output[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15];
                    ;
                    indices[4096 * t9 + 512 * t11 + 64 * t13 + t15] = 0;
                    ;
                    indices[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 1] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? 1
                             : indices[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                    output[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 1] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 1]
                             : output[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                    indices[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 16] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? 2
                             : indices[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                    output[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 16] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 16]
                             : output[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                    indices[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 17] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? 3
                             : indices[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                    output[4096 * t9 + 512 * t11 + 64 * t13 + t15] =
                        ((input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 17] >
                          output[4096 * t9 + 512 * t11 + 64 * t13 + t15])
                             ? input[16384 * t9 + 32 * t11 + 2 * t13 + 256 * t15 + 17]
                             : output[4096 * t9 + 512 * t11 + 64 * t13 + t15]);
                    ;
                }
            }
        }
    }
}
