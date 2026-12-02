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
    int t1, t2, t3, t4, t5, t6, t7, t8, t9;
    register int lbv, ubv;
    for (t1 = 0; t1 <= 1; t1++) {
        for (t5 = 16 * t1; t5 <= 16 * t1 + 15; t5++) {
            for (t6 = 0; t6 <= 7; t6++) {
                for (t7 = 0; t7 <= 7; t7++) {
                    lbv = 0;
                    ubv = 63;
#pragma ivdep
#pragma vector always
                    for (t8 = lbv; t8 <= ubv; t8++) {
                        output[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8];
                        ;
                        indices[4096 * t5 + 512 * t6 + 64 * t7 + t8] = 0;
                        ;
                        indices[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 1] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? 1
                                 : indices[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                        output[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 1] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 1]
                                 : output[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                        indices[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 16] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? 2
                                 : indices[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                        output[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 16] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 16]
                                 : output[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                        indices[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 17] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? 3
                                 : indices[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                        output[4096 * t5 + 512 * t6 + 64 * t7 + t8] =
                            ((input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 17] >
                              output[4096 * t5 + 512 * t6 + 64 * t7 + t8])
                                 ? input[16384 * t5 + 32 * t6 + 2 * t7 + 256 * t8 + 17]
                                 : output[4096 * t5 + 512 * t6 + 64 * t7 + t8]);
                        ;
                    }
                }
            }
        }
    }
}
