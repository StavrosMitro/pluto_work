// Cost of the stream -> NCHW compaction on Spike (fp32, pilot layer).
#include <stdint.h>
#include <stddef.h>
#include "printf.h"
#define K 32
#define P 32
#define Q 32
#define WP (Q + 2)
#define S (P * WP)
float F[1][K][S];
float O[1][K][P][Q];

// As in ~/ara/apps/pluto_conv_stream/kernel/conv_nchw_stream.c
__attribute__((noinline)) void compact_scalar(void)
{
    for (int k = 0; k < K; ++k)
        for (int oj = 0; oj < P; ++oj)
            for (int oi = 0; oi < Q; ++oi)
                O[0][k][oj][oi] = F[0][k][oj * WP + oi];
}

// One vle/vse per row piece, dynamic strips.
__attribute__((noinline)) void compact_vector(void)
{
    size_t vl;
    for (int k = 0; k < K; ++k)
        for (int oj = 0; oj < P; ++oj)
            for (long lbv = 0; lbv < Q; lbv += (long)vl) {
                asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"((size_t)(Q - lbv)));
                asm volatile("vle32.v v0, (%0)" :: "r"(&F[0][k][oj * WP + lbv]));
                asm volatile("vse32.v v0, (%0)" :: "r"(&O[0][k][oj][lbv]));
            }
}

static inline int64_t cyc(void) { int64_t c; asm volatile("fence; csrr %0, cycle" : "=r"(c)); return c; }

static int check(void)
{
    int bad = 0;
    for (int k = 0; k < K; ++k)
        for (int oj = 0; oj < P; ++oj)
            for (int oi = 0; oi < Q; ++oi)
                bad += O[0][k][oj][oi] != (float)(k * 7 + oj * 3 + oi);
    return bad;
}

int main(void)
{
    for (int k = 0; k < K; ++k)
        for (int t = 0; t < S; ++t)
            F[0][k][t] = (t % WP < Q) ? (float)(k * 7 + (t / WP) * 3 + t % WP) : 9999.0f;
    int64_t t0 = cyc(); compact_scalar(); int64_t c1 = cyc() - t0; int b1 = check();
    for (int k = 0; k < K; ++k) for (int y = 0; y < P; ++y) for (int x = 0; x < Q; ++x) O[0][k][y][x] = 0;
    t0 = cyc(); compact_vector(); int64_t c2 = cyc() - t0; int b2 = check();
    printf("compact scalar %d bad %d | vector m8 %d bad %d\n", (int)c1, b1, (int)c2, b2);
    return b1 + b2;
}
