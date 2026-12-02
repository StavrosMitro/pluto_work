// Shared definitions for the NCHWc kernels and their test (main.c).
// Build with -DSEW=32 (float) or -DSEW=16 (_Float16) and the layer shape:
//   -DLC=32 -DLK=32 -DLP=32 -DLQ=32 -DBLK=16     (conv1_2, B = 16)
// One binary per (layer, B): the array shapes depend on both.

#ifndef DSE_H
#define DSE_H

#include <stddef.h>

#if !defined(SEW)
#error "build with -DSEW=32 or -DSEW=16"
#elif SEW == 32
typedef float elem_t;
#define SEWS "32" // pasted into the asm mnemonics: e32, vle32.v, vse32.v
#elif SEW == 16
typedef _Float16 elem_t;
#define SEWS "16"
#else
#error "SEW must be 32 or 16"
#endif

#if !defined(LC) || !defined(LK) || !defined(LP) || !defined(LQ) || !defined(BLK)
#error "build with -DLC -DLK -DLP -DLQ (layer shape) and -DBLK (channel block B)"
#endif
#if LC % BLK != 0 || LK % BLK != 0
#error "the channel block must divide C and K"
#endif
#define LCB (LC / BLK)
#define LKB (LK / BLK)

extern elem_t I[1][LCB][LP + 2][LQ + 2][BLK]; // pre-padded input, NCHWc
extern elem_t W[LKB][LCB][3][3][BLK][BLK];    // [.][.][r][s][c][k]
extern elem_t bias[LKB][BLK];
extern elem_t O[1][LKB][LP][LQ][BLK];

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
