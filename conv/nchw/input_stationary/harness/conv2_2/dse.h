// Shared definitions for the classic NCHW convolution kernels and their test
// (main.c). Build with -DSEW=32 (float) or -DSEW=16 (_Float16).
//
// C, K, P, Q are single-letter macros: include this header AFTER any header
// that uses those letters as identifiers.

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

// Pilot layer: 3x3, stride 1, pad 1, NCHW.
#define C 64
#define K 64
#define P 16
#define Q 16

extern elem_t I[1][C][P + 2][Q + 2]; // pre-padded input
extern elem_t W[K][C][3][3];
extern elem_t bias[K];
extern elem_t O[1][K][P][Q];

// One kernel. The name starts with p_ when it was vectorized from a Pluto
// output (pluto2rvv.py) and with g_ when it was written by gen_kernels.py.
typedef struct {
    const char *name;
    void (*fn)(void);
    int lmul, uk, up, uc, ur, us;
    int slides; // 0 = every tap is a vector load, 1 = loads and slides
    int max_avl; // 0 = dynamic strips; else needs VLMAX >= min_vl at this LMUL
} dse_kernel_t;

extern const dse_kernel_t dse_pluto_kernels[]; // kernels_pluto.c
extern const int dse_num_pluto_kernels;
extern const dse_kernel_t dse_gen_kernels[]; // kernels.c
extern const int dse_num_gen_kernels;

#endif
