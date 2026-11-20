// Shared definitions for the stride-2 NHWC kernels and their test (main.c).
// Build with -DSEW=32 and the layer, tile and weight layout:
//   -DLC=256 -DLK=512 -DLP=7 -DLQ=7 -DTK=128 -DWPACK=1
// One binary per group (TK, WPACK): the array shapes depend on both.
// fp32 only: with C = 256 the sums of the test data reach 13825, not exact in fp16.

#ifndef DSE_H
#define DSE_H

#include <stddef.h>

#if !defined(SEW)
#error "build with -DSEW=32"
#elif SEW == 32
typedef float elem_t;
#define SEWS "32" // pasted into the asm mnemonics: e32, vle32.v, vse32.v
#else
#error "SEW must be 32"
#endif

#if !defined(LC) || !defined(LK) || !defined(LP) || !defined(LQ) || !defined(TK) || !defined(WPACK)
#error "build with -DLC -DLK -DLP -DLQ (layer shape), -DTK (k tile) and -DWPACK (weight layout)"
#endif
#if LK % TK != 0
#error "the k tile must divide K"
#endif
#define STRIDE 2
#define LKT (LK / TK)
#define LIH (STRIDE * LP + 2) // 14 x 14 input, padded by 1
#define LIW (STRIDE * LQ + 2)

extern elem_t I[1][LIH][LIW][LC]; // NHWC, pre-padded
#if WPACK
extern elem_t W[LKT][3][3][LC][TK]; // one k tile contiguous
#define WAT(k, c, r, s) W[(k) / TK][r][s][c][(k) % TK]
#else
extern elem_t W[3][3][LC][LKT][TK]; // RSCK
#define WAT(k, c, r, s) W[r][s][c][(k) / TK][(k) % TK]
#endif
extern elem_t bias[LKT][TK];
extern elem_t O[1][LP][LQ][LKT][TK]; // NHWC

// One kernel, vectorized from a Pluto output by pluto2rvv.py.
typedef struct {
    const char *name;
    void (*fn)(void);
    int lmul, rbp, rbq;
    int db; // 0 = one weight register (ld), 1 = two in turn (db)
} dse_kernel_t;

extern const dse_kernel_t dse_kernels[];
extern const int dse_num_kernels;

#endif
